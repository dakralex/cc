%require "3.8.2"
%define parse.assert
/* make syntax error messages contain unexpected and possibly expected tokens */
%define parse.error detailed
/* enable lookahead correction (LAC) to improve syntax error handling */
%define parse.lac full

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "ast_printer.h"
#include "ir_generator.h"
#include "ir_printer.h"
#include "targets/riscv/insn_selector.h"
#include "targets/riscv/asm_printer.h"
#include "targets/riscv/regalloc.h"
#include "targets/riscv/stack.h"

struct symtab global_table;
struct symtab *curr_table = &global_table;
struct ast_declaration *ast_tree;

extern int yylex();
void yyerror(const char *);
%}

%union value {
	long long			intval;
	long double			floatval;
	char				charval;
	char				*strval;
	struct ast_expression		*expr;
	enum ast_unary_op_type		unary_op;
	enum ast_assignment_type	asgmt_op;
	struct ast_declaration		*decl;
	struct ast_declaration_specs	*decl_specs;
	struct ast_declarator		*decltor;
	struct ast_type			*type;
	enum ast_storage_class		storclass;
	enum ast_type_specifier		typespec;
	enum ast_type_qualifier		typequal;
	enum ast_function_specifier	funcspec;
	struct ast_statement		*stmt;
};

/* primary expression tokens */
%token <strval>		IDENTIFIER
%token <intval>		INT_CONSTANT
%token <floatval>	FLOAT_CONSTANT
%token <charval>	CHAR_CONSTANT
%token <strval>		STRING_LITERAL

/* specifier and qualifier tokens */
%token TYPEDEF EXTERN STATIC AUTO REGISTER	/* storage class specifiers */
%token VOID CHAR SHORT INT LONG FLOAT DOUBLE	/* type specifiers */
%token BOOL COMPLEX IMAGINARY
%token SIGNED UNSIGNED
%token STRUCT UNION ENUM TYPE_NAME		/* other type specifiers */
%token CONST RESTRICT VOLATILE			/* type qualifiers */
%token INLINE					/* function specifiers */

/* statement tokens */
%token CASE DEFAULT				/* label */
%token IF ELSE SWITCH				/* selection */
%token DO WHILE FOR				/* iteration */
%token GOTO CONTINUE BREAK RETURN		/* jump */

/* operator tokens */
%token PTR_OP INC_OP DEC_OP SIZEOF		/* unary */
%token SHL_OP SHR_OP				/* bitwise shift */
%token LE_OP GE_OP				/* relational */
%token EQ_OP NE_OP				/* equality */
%token AND_OP OR_OP				/* logical */

/* ellipsis token */
%token ELLIPSIS

/* assignment operator tokens */
%token MUL_ASSIGN DIV_ASSIGN			/* multiplicative */
%token MOD_ASSIGN				/* modulo */
%token ADD_ASSIGN SUB_ASSIGN			/* additive */
%token SHL_ASSIGN SHR_ASSIGN			/* bitwise shift */
%token AND_ASSIGN XOR_ASSIGN OR_ASSIGN		/* bitwise */

%start translation_unit

/* explicitly resolve the dangling else ambiguity */
%precedence THEN
%precedence ELSE

%nterm <expr>		primary_expression
%nterm <expr>		postfix_expression
%nterm <expr>		argument_expression_list
%nterm <expr>		unary_expression
%nterm <unary_op>	unary_operator
%nterm <expr>		cast_expression
%nterm <expr>		multiplicative_expression
%nterm <expr>		additive_expression
%nterm <expr>		shift_expression
%nterm <expr>		relational_expression
%nterm <expr>		equality_expression
%nterm <expr>		and_expression
%nterm <expr>		exclusive_or_expression
%nterm <expr>		inclusive_or_expression
%nterm <expr>		logical_and_expression
%nterm <expr>		logical_or_expression
%nterm <expr>		conditional_expression
%nterm <expr>		assignment_expression
%nterm <asgmt_op>	assignment_operator
%nterm <expr>		expression
%nterm <expr>		constant_expression
%nterm <decl>		declaration
%nterm <decl_specs>	declaration_specifiers
%nterm <decltor>	init_declarator_list
%nterm <decltor>	init_declarator
%nterm <storclass>	storage_class_specifier
%nterm <typespec>	type_specifier
%nterm <decl_specs>	specifier_qualifier_list
%nterm <typequal>	type_qualifier
%nterm <funcspec>	function_specifier
%nterm <decltor>	declarator
%nterm <decltor>	direct_declarator
%nterm <type>		type_name
%nterm <stmt>		statement
%nterm <stmt>		labeled_statement
%nterm <stmt>		compound_statement
%nterm <stmt>		block_item_list
%nterm <stmt>		block_item
%nterm <stmt>		expression_statement
%nterm <stmt>		selection_statement
%nterm <stmt>		iteration_statement
%nterm <stmt>		jump_statement
%nterm <decl>		translation_unit
%nterm <decl>		external_declaration
%nterm <decl>		function_definition

%%

primary_expression
	: IDENTIFIER { $$ = create_identifier_expr(curr_table, $1); }
	| INT_CONSTANT { $$ = create_int_expr($1); }
	| CHAR_CONSTANT { $$ = create_char_expr($1); }
	| FLOAT_CONSTANT { $$ = create_float_expr($1); }
	| STRING_LITERAL { $$ = create_str_expr($1); }
	| '(' expression ')' { $$ = create_unary_expr(AST_UNARY_PARENTHESIS, $2); }
	;

postfix_expression
	: primary_expression { $$ = $1; }
	| postfix_expression '[' expression ']'
	{ /* TODO array subscript operation */ }
	| postfix_expression '(' ')'
	{ $$ = create_call_expr($1, NULL); }
	| postfix_expression '(' argument_expression_list ')'
	{ $$ = create_call_expr($1, $3); }
	| postfix_expression '.' IDENTIFIER
	{ /* TODO member access operation */ }
	| postfix_expression PTR_OP IDENTIFIER
	{ /* TODO member access through pointer operation */ }
	| postfix_expression INC_OP
	{ $$ = create_unary_expr(AST_UNARY_POST_INCREMENT, $1); }
	| postfix_expression DEC_OP
	{ $$ = create_unary_expr(AST_UNARY_POST_DECREMENT, $1); }
	| '(' type_name ')' '{' initializer_list '}'
	{ /* TODO array/struct initializer expression */ }
	| '(' type_name ')' '{' initializer_list ',' '}'
	{ /* TODO array/struct initializer expression */ }
	;

argument_expression_list
	: assignment_expression { $$ = $1; }
	| argument_expression_list ',' assignment_expression { $$ = append_expr($3, $1); }
	;

unary_expression
	: postfix_expression { $$ = $1; }
	| INC_OP unary_expression
	{ $$ = create_unary_expr(AST_UNARY_PRE_INCREMENT, $2); }
	| DEC_OP unary_expression
	{ $$ = create_unary_expr(AST_UNARY_PRE_DECREMENT, $2); }
	| unary_operator cast_expression
	{ $$ = create_unary_expr($1, $2); }
	| SIZEOF unary_expression
	{ $$ = create_unary_expr(AST_UNARY_SIZEOF_EXPR, $2); }
	| SIZEOF '(' type_name ')'
	{ /* TODO sizeof type expression */ }
	;

unary_operator
	: '&' { $$ = AST_UNARY_ADDRESS; }
	| '*' { $$ = AST_UNARY_INDIRECTION; }
	| '+' { $$ = AST_UNARY_NUM_PLUS; }
	| '-' { $$ = AST_UNARY_NUM_NEGATION; }
	| '~' { $$ = AST_UNARY_BIT_NEGATION; }
	| '!' { $$ = AST_UNARY_LOGICAL_NEGATION; }
	;

cast_expression
	: unary_expression { $$ = $1; }
	| '(' type_name ')' cast_expression
	{ $$ = create_cast_expr($2, $4); }
	;

multiplicative_expression
	: cast_expression { $$ = $1; }
	| multiplicative_expression '*' cast_expression
	{ $$ = create_binary_expr(AST_BINARY_MUL, $1, $3); }
	| multiplicative_expression '/' cast_expression
	{ $$ = create_binary_expr(AST_BINARY_DIV, $1, $3); }
	| multiplicative_expression '%' cast_expression
	{ $$ = create_binary_expr(AST_BINARY_MOD, $1, $3); }
	;

additive_expression
	: multiplicative_expression { $$ = $1; }
	| additive_expression '+' multiplicative_expression
	{ $$ = create_binary_expr(AST_BINARY_ADD, $1, $3); }
	| additive_expression '-' multiplicative_expression
	{ $$ = create_binary_expr(AST_BINARY_SUB, $1, $3); }
	;

shift_expression
	: additive_expression { $$ = $1; }
	| shift_expression SHL_OP additive_expression
	{ $$ = create_binary_expr(AST_BINARY_BIT_SHL, $1, $3); }
	| shift_expression SHR_OP additive_expression
	{ $$ = create_binary_expr(AST_BINARY_BIT_SHR, $1, $3); }
	;

relational_expression
	: shift_expression { $$ = $1; }
	| relational_expression '<' shift_expression
	{ $$ = create_binary_expr(AST_BINARY_LESS, $1, $3); }
	| relational_expression '>' shift_expression
	{ $$ = create_binary_expr(AST_BINARY_GREATER, $1, $3); }
	| relational_expression LE_OP shift_expression
	{ $$ = create_binary_expr(AST_BINARY_LESS_EQUAL, $1, $3); }
	| relational_expression GE_OP shift_expression
	{ $$ = create_binary_expr(AST_BINARY_GREATER_EQUAL, $1, $3); }
	;

equality_expression
	: relational_expression { $$ = $1; }
	| equality_expression EQ_OP relational_expression
	{ $$ = create_binary_expr(AST_BINARY_EQUAL, $1, $3); }
	| equality_expression NE_OP relational_expression
	{ $$ = create_binary_expr(AST_BINARY_NOT_EQUAL, $1, $3); }
	;

and_expression
	: equality_expression { $$ = $1; }
	| and_expression '&' equality_expression
	{ $$ = create_binary_expr(AST_BINARY_BIT_AND, $1, $3); }
	;

exclusive_or_expression
	: and_expression { $$ = $1; }
	| exclusive_or_expression '^' and_expression
	{ $$ = create_binary_expr(AST_BINARY_BIT_XOR, $1, $3); }
	;

inclusive_or_expression
	: exclusive_or_expression { $$ = $1; }
	| inclusive_or_expression '|' exclusive_or_expression
	{ $$ = create_binary_expr(AST_BINARY_BIT_OR, $1, $3); }
	;

logical_and_expression
	: inclusive_or_expression { $$ = $1; }
	| logical_and_expression AND_OP inclusive_or_expression
	{ $$ = create_binary_expr(AST_BINARY_LOGICAL_AND, $1, $3); }
	;

logical_or_expression
	: logical_and_expression { $$ = $1; }
	| logical_or_expression OR_OP logical_and_expression
	{ $$ = create_binary_expr(AST_BINARY_LOGICAL_OR, $1, $3); }
	;

conditional_expression
	: logical_or_expression { $$ = $1; }
	| logical_or_expression '?' expression ':' conditional_expression
	{ $$ = create_cond_expr($1, $3, $5); }
	;

assignment_expression
	: conditional_expression { $$ = $1; }
	| unary_expression assignment_operator assignment_expression
	{ $$ = create_assign_expr($2, $1, $3); }
	;

assignment_operator
	: '=' { $$ = AST_ASSIGN; }
	| MUL_ASSIGN { $$ = AST_ASSIGN_MUL; }
	| DIV_ASSIGN { $$ = AST_ASSIGN_DIV; }
	| MOD_ASSIGN { $$ = AST_ASSIGN_MOD; }
	| ADD_ASSIGN { $$ = AST_ASSIGN_ADD; }
	| SUB_ASSIGN { $$ = AST_ASSIGN_SUB; }
	| SHL_ASSIGN { $$ = AST_ASSIGN_BIT_SHL; }
	| SHR_ASSIGN { $$ = AST_ASSIGN_BIT_SHR; }
	| AND_ASSIGN { $$ = AST_ASSIGN_BIT_AND; }
	| XOR_ASSIGN { $$ = AST_ASSIGN_BIT_XOR; }
	| OR_ASSIGN { $$ = AST_ASSIGN_BIT_OR; }
	;

expression
	: assignment_expression { $$ = $1; }
	| expression ',' assignment_expression { $$ = append_expr($1, $3); }
	;

constant_expression
	: conditional_expression { $$ = $1; }
	;

declaration
	: declaration_specifiers ';'
	{ $$ = create_decls(curr_table, $1, NULL); /* TODO AFAICS only typedefs can land here */ }
	| declaration_specifiers init_declarator_list ';'
	{ $$ = create_decls(curr_table, $1, $2); }
	;

declaration_specifiers
	: storage_class_specifier
	{ $$ = set_storage_class(create_decl_specs(), $1); }
	| storage_class_specifier declaration_specifiers
	{ $$ = set_storage_class($2, $1); }
	| type_specifier
	{ $$ = add_type_specifier(create_decl_specs(), $1); }
	| type_specifier declaration_specifiers
	{ $$ = add_type_specifier($2, $1); }
	| type_qualifier
	{ $$ = add_type_qualifier(create_decl_specs(), $1); }
	| type_qualifier declaration_specifiers
	{ $$ = add_type_qualifier($2, $1); }
	| function_specifier
	{ $$ = add_func_specifier(create_decl_specs(), $1); }
	| function_specifier declaration_specifiers
	{ $$ = add_func_specifier($2, $1); }
	;

init_declarator_list
	: init_declarator { $$ = $1; }
	| init_declarator_list ',' init_declarator { $$ = append_decltor($3, $1); }
	;

init_declarator
	: declarator { $$ = $1; }
	| declarator '=' initializer
	{ $$ = $1; /* TODO declarations with initializers */ }
	;

storage_class_specifier
	: TYPEDEF { $$ = AST_STORCLASS_TYPEDEF; }
	| EXTERN { $$ = AST_STORCLASS_EXTERN; }
	| STATIC { $$ = AST_STORCLASS_STATIC; }
	| AUTO { $$ = AST_STORCLASS_AUTO; }
	| REGISTER { $$ = AST_STORCLASS_REGISTER; }
	;

type_specifier
	: VOID { $$ = AST_TYPESPEC_VOID; }
	| CHAR { $$ = AST_TYPESPEC_CHAR; }
	| SHORT { $$ = AST_TYPESPEC_SHORT; }
	| INT { $$ = AST_TYPESPEC_INT; }
	| LONG { $$ = AST_TYPESPEC_LONG; }
	| FLOAT { $$ = AST_TYPESPEC_FLOAT; }
	| DOUBLE { $$ = AST_TYPESPEC_DOUBLE; }
	| SIGNED { $$ = AST_TYPESPEC_SIGNED; }
	| UNSIGNED { $$ = AST_TYPESPEC_UNSIGNED; }
	| BOOL { $$ = AST_TYPESPEC_BOOL; }
	| COMPLEX { $$ = AST_TYPESPEC_COMPLEX; }
	| struct_or_union_specifier { /* TODO struct/union type */ }
	| enum_specifier { /* TODO enum type */ }
	| TYPE_NAME { /* TODO type definitions */ }
	;

struct_or_union_specifier
	: struct_or_union IDENTIFIER '{' struct_declaration_list '}'
	| struct_or_union '{' struct_declaration_list '}'
	| struct_or_union IDENTIFIER
	;

struct_or_union
	: STRUCT
	| UNION
	;

struct_declaration_list
	: struct_declaration
	| struct_declaration_list struct_declaration
	;

struct_declaration
	: specifier_qualifier_list struct_declarator_list ';'
	;

specifier_qualifier_list
	: type_specifier specifier_qualifier_list
	{ $$ = add_type_specifier($2, $1); }
	| type_specifier
	{ $$ = add_type_specifier(create_decl_specs(), $1); }
	| type_qualifier specifier_qualifier_list
	{ $$ = add_type_qualifier($2, $1); }
	| type_qualifier
	{ $$ = add_type_qualifier(create_decl_specs(), $1); }
	;

struct_declarator_list
	: struct_declarator
	| struct_declarator_list ',' struct_declarator
	;

struct_declarator
	: declarator
	| ':' constant_expression
	| declarator ':' constant_expression
	;

enum_specifier
	: ENUM '{' enumerator_list '}'
	| ENUM IDENTIFIER '{' enumerator_list '}'
	| ENUM '{' enumerator_list ',' '}'
	| ENUM IDENTIFIER '{' enumerator_list ',' '}'
	| ENUM IDENTIFIER
	;

enumerator_list
	: enumerator
	| enumerator_list ',' enumerator
	;

enumerator
	: IDENTIFIER
	| IDENTIFIER '=' constant_expression
	;

type_qualifier
	: CONST { $$ = AST_TYPEQUAL_CONST; }
	| RESTRICT { $$ = AST_TYPEQUAL_RESTRICT; }
	| VOLATILE { $$ = AST_TYPEQUAL_VOLATILE; }
	;

function_specifier
	: INLINE { $$ = AST_FUNCSPEC_INLINE; }
	;

declarator
	: pointer direct_declarator { /* TODO declaration of pointers */ }
	| direct_declarator { $$ = $1; }
	;

direct_declarator
	: IDENTIFIER
	{ $$ = create_decltor($1); }
	| '(' declarator ')' { $$ = $2; }
	| direct_declarator '[' type_qualifier_list assignment_expression ']'
	{ /* TODO declaration of qualified array of known size */ }
	| direct_declarator '[' type_qualifier_list ']'
	{ /* TODO declaration of qualified array */ }
	| direct_declarator '[' assignment_expression ']'
	{ /* TODO declaration of array of known size */ }
	| direct_declarator '[' STATIC type_qualifier_list assignment_expression ']'
	{ /* TODO declaration of qualified array pointed to first element (v1) */ }
	| direct_declarator '[' type_qualifier_list STATIC assignment_expression ']'
	{ /* TODO declaration of qualified array pointed to first element (v2) */ }
	| direct_declarator '[' type_qualifier_list '*' ']'
	{ /* TODO declaration of qualified variable-length array */ }
	| direct_declarator '[' '*' ']'
	{ /* TODO declaration of variable-length array */ }
	| direct_declarator '[' ']'
	{ /* TODO declaration of array of unknown size */ }
	| direct_declarator '(' parameter_type_list ')'
	{ /* TODO declaration of function with identifiers */ }
	| direct_declarator '(' identifier_list ')'
	{ /* TODO declaration of function with identifiers */ }
	| direct_declarator '(' ')'
	{ /* TODO declaration of function without parameters */ }
	;

pointer
	: '*'
	| '*' type_qualifier_list
	| '*' pointer
	| '*' type_qualifier_list pointer
	;

type_qualifier_list
	: type_qualifier
	| type_qualifier_list type_qualifier
	;

parameter_type_list
	: parameter_list
	| parameter_list ',' ELLIPSIS
	;

parameter_list
	: parameter_declaration
	| parameter_list ',' parameter_declaration
	;

parameter_declaration
	: declaration_specifiers declarator
	| declaration_specifiers abstract_declarator
	| declaration_specifiers
	;

identifier_list
	: IDENTIFIER
	| identifier_list ',' IDENTIFIER
	;

type_name
	: specifier_qualifier_list
	{ $$ = create_type_from_declspecs($1); }
	| specifier_qualifier_list abstract_declarator
	{ $$ = create_type_from_declspecs($1 /* TODO abstract_declarator */); }
	;

abstract_declarator
	: pointer
	| direct_abstract_declarator
	| pointer direct_abstract_declarator
	;

direct_abstract_declarator
	: '(' abstract_declarator ')'
	| '[' ']'
	| '[' assignment_expression ']'
	| direct_abstract_declarator '[' ']'
	| direct_abstract_declarator '[' assignment_expression ']'
	| '[' '*' ']'
	| direct_abstract_declarator '[' '*' ']'
	| '(' ')'
	| '(' parameter_type_list ')'
	| direct_abstract_declarator '(' ')'
	| direct_abstract_declarator '(' parameter_type_list ')'
	;

initializer
	: assignment_expression
	| '{' initializer_list '}'
	| '{' initializer_list ',' '}'
	;

initializer_list
	: initializer
	| designation initializer
	| initializer_list ',' initializer
	| initializer_list ',' designation initializer
	;

designation
	: designator_list '='
	;

designator_list
	: designator
	| designator_list designator
	;

designator
	: '[' constant_expression ']'
	| '.' IDENTIFIER
	;

statement
	: labeled_statement { $$ = $1; }
	| compound_statement { $$ = $1; }
	| expression_statement { $$ = $1; }
	| selection_statement { $$ = $1; }
	| iteration_statement { $$ = $1; }
	| jump_statement { $$ = $1; }
	;

labeled_statement
	: IDENTIFIER ':' statement
	{ $$ = create_label_stmt(curr_table, $1, $3); }
	| CASE constant_expression ':' statement
	{ $$ = create_case_stmt($2, $4); }
	| DEFAULT ':' statement
	{ $$ = create_case_stmt(NULL, $3); }
	;

compound_statement
	: '{' '}' { $$ = NULL; }
	| '{' block_item_list '}' { $$ = create_compound_stmt($2); }
	;

block_item_list
	: block_item { $$ = $1; }
	| block_item_list block_item { $$ = append_stmt($2, $1); }
	;

block_item
	: declaration { $$ = create_decl_stmt($1); }
	| statement { $$ = $1; }
	;

expression_statement
	: ';' { $$ = NULL; }
	| expression ';' { $$ = create_expr_stmt($1); }
	;

selection_statement
	: IF '(' expression ')' statement %prec THEN
	{ $$ = create_if_stmt($3, $5, NULL); }
	| IF '(' expression ')' statement ELSE statement
	{ $$ = create_if_stmt($3, $5, $7); }
	| SWITCH '(' expression ')' statement
	{ $$ = create_switch_stmt($3, $5); }
	;

iteration_statement
	: WHILE '(' expression ')' statement
	{ $$ = create_while_stmt(AST_STMT_WHILE, $3, $5); }
	| DO statement WHILE '(' expression ')' ';'
	{ $$ = create_while_stmt(AST_STMT_DO_WHILE, $5, $2); }
	| FOR '(' expression_statement expression_statement ')' statement
	{ $$ = create_for_stmt(AST_FOR_INIT_STMT, $3, $4, NULL, $6); }
	| FOR '(' expression_statement expression_statement expression ')' statement
	{ $$ = create_for_stmt(AST_FOR_INIT_STMT, $3, $4, $5, $7); }
	| FOR '(' declaration expression_statement ')' statement
	{ $$ = create_for_stmt(AST_FOR_INIT_DECL, $3, $4, NULL, $6); }
	| FOR '(' declaration expression_statement expression ')' statement
	{ $$ = create_for_stmt(AST_FOR_INIT_DECL, $3, $4, $5, $7); }
	;

jump_statement
	: GOTO IDENTIFIER ';' { $$ = create_goto_stmt(curr_table, $2); }
	| CONTINUE ';' { $$ = create_continue_stmt(); }
	| BREAK ';' { $$ = create_break_stmt(); }
	| RETURN ';' { $$ = create_return_stmt(NULL); }
	| RETURN expression ';' { $$ = create_return_stmt($2); }
	;

translation_unit
	: external_declaration { $$ = append_decl($1, ast_tree); }
	| translation_unit external_declaration { $$ = append_decl($2, $1); }
	;

external_declaration
	: function_definition { $$ = $1; }
	| declaration { $$ = $1; }
	;

function_definition
	: declaration_specifiers declarator declaration_list compound_statement
	{
		/* TODO Old-style function parameter declaration */
		$$ = create_func_decl(curr_table, $1, $2, $4);
	}
	| declaration_specifiers declarator compound_statement
	{
		$$ = create_func_decl(curr_table, $1, $2, $3);
	}
	;

declaration_list
	: declaration
	| declaration_list declaration
	;

%%

extern int column;

void yyerror(const char *s)
{
	fflush(stdout);
	printf("\n%*s\n%*s\n", column, "^", column, s);
}

char *rewrite_outfilename(char *infilename, char *extension)
{
	int i;
	char *outfilename;
	int outfilename_length;
	int extension_length;
	int infilename_length;

	infilename_length = strlen(infilename);
	extension_length = strlen(extension);

	/* Assume infilename ends with .c */
	outfilename_length = infilename_length + extension_length;

	outfilename = (char *) calloc(outfilename_length + 1, sizeof(char));
	strcpy(outfilename, infilename);
	for (i = 0; i < extension_length; ++i) {
		outfilename[outfilename_length - extension_length + i - 1] = extension[i];
	}
	outfilename[outfilename_length] = '\0';

	return outfilename;
}

int main(int argc, char **argv)
{
	struct asm_stack *asm_stack;
	struct asm_statement *asm_head;
	struct ccir_tuple *ir_head;
	int i;
	int ret;
	FILE *file;
	char *infilename = NULL;
	char *outfilename = NULL;

	ast_tree = create_tunit_decl();
	symtab_init(&global_table, 4);

	for (i = 1; i < argc; i++) {
		if (*argv[i] == '-') {
			switch (*(argv[i] + 1)) {
			/* output option */
			case 'o':
				outfilename = argv[i] + 2;
				break;

				/********************************/
				/* specify your own option here */
				/********************************/

			default:
				fprintf(stderr, "%s: unknown argument option\n",
					argv[0]);
				exit(1);
			}
		} else {
			if (infilename != NULL) {
				fprintf(stderr,
					"%s: only one input file allowed\n",
					argv[0]);
				exit(1);
			}
			infilename = argv[i];
		}
	}

	if (infilename != NULL) {
		if ((freopen(infilename, "r", stdin)) == NULL) {
			fprintf(stderr, "%s: cannot open input file %s\n", argv[0], infilename);

			exit(1);
		}
	}

	ret = yyparse();

	if (ret == 0)
		fprintf(stderr, "\nNo errors detected.\n");
	else
		fprintf(stderr, "\nErrors detected.\n");

	if (ret != 0)
		exit(ret);

	/* Output graphviz dot file */
	outfilename = rewrite_outfilename(infilename, "dot");
	file = fopen(outfilename, "w");
	print_ast(file, ast_tree);
	ret = fclose(file);
	if (!ret)
		printf("Saved AST tree output to %s.\n", outfilename);

	/* Output CCIR internal representation listing as file */
	outfilename = rewrite_outfilename(infilename, "ccir");
	file = fopen(outfilename, "w");
	ir_head = emit_ir_from_ast(ast_tree);
	print_ir_listing(file, ir_head);
	ret = fclose(file);
	if (!ret)
		printf("Saved IR representation to %s.\n", outfilename);

	/* Output unallocated RV32IM assembly listing as file */
	outfilename = rewrite_outfilename(infilename, "unallocated.s");
	file = fopen(outfilename, "w");
	asm_head = emit_asm_from_ir(ir_head);
	print_asm_listing(file, asm_head);
	ret = fclose(file);
	if (!ret)
		printf("Saved unallocated RV32IM assembly to %s.\n", outfilename);

	/* Output allocated RV32IM assembly listing as file */
	outfilename = rewrite_outfilename(infilename, "s");
	file = fopen(outfilename, "w");
	asm_stack = create_asm_stack(curr_table);
	prepend_prologue(asm_stack, asm_head);
	place_stack_refs_in_asm_stmts(curr_table, asm_stack, asm_head);
	append_epilogue(asm_stack, asm_head);
	allocate_registers(asm_head);
	print_asm_listing(file, asm_head);
	ret = fclose(file);
	if (!ret)
		printf("Saved allocated RV32IM assembly to %s.\n", outfilename);

	exit(ret);
}
