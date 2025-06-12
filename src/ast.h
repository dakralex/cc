#ifndef _AST_H
#define _AST_H

#include "symtab.h"
#include "list_types.h"

/* Expressions */

struct ast_identifier {
	char			*name;
	struct symbol		*symbol;
};

struct ast_integer_constant {
	long long		value;
};

struct ast_float_constant {
	long double		value;
};

struct ast_char_constant {
	char			value;
};

struct ast_string_literal {
	long			length;
	char			*value;
};

struct ast_expression;

enum ast_unary_op_type {
	/* Unary barrier operators */
	AST_UNARY_PARENTHESIS,

	/* Unary arithmetic operators */
	AST_UNARY_POST_DECREMENT,
	AST_UNARY_POST_INCREMENT,
	AST_UNARY_PRE_DECREMENT,
	AST_UNARY_PRE_INCREMENT,
	AST_UNARY_NUM_PLUS,
	AST_UNARY_NUM_NEGATION,

	/* Unary pointer operators */
	AST_UNARY_ADDRESS,
	AST_UNARY_INDIRECTION,

	/* Unary bitwise operators */
	AST_UNARY_BIT_NEGATION,

	/* Unary logical operators */
	AST_UNARY_LOGICAL_NEGATION,

	/* Other unary operators */
	AST_UNARY_SIZEOF_EXPR,
};

struct ast_unary_operation {
	enum ast_unary_op_type		kind;
	struct ast_expression		*expr;
};

enum ast_binary_op_type {
	/* Binary arithmetic operators */
	AST_BINARY_MUL,
	AST_BINARY_DIV,
	AST_BINARY_MOD,
	AST_BINARY_ADD,
	AST_BINARY_SUB,

	/* Binary bitwise operators */
	AST_BINARY_BIT_SHL,
	AST_BINARY_BIT_SHR,
	AST_BINARY_BIT_AND,
	AST_BINARY_BIT_XOR,
	AST_BINARY_BIT_OR,

	/* Binary relation operators */
	AST_BINARY_LESS,
	AST_BINARY_LESS_EQUAL,
	AST_BINARY_GREATER,
	AST_BINARY_GREATER_EQUAL,
	AST_BINARY_EQUAL,
	AST_BINARY_NOT_EQUAL,

	/* Binary logical operators */
	AST_BINARY_LOGICAL_AND,
	AST_BINARY_LOGICAL_OR,
};

struct ast_binary_operation {
	enum ast_binary_op_type		kind;
	struct ast_expression		*lexpr;
	struct ast_expression		*rexpr;
};

struct ast_call_expression {
	struct ast_expression		*callable;
	struct ast_expression		*arg_head;
};

struct ast_cast_expression {
	struct ast_type			*type;
	struct ast_expression		*expr;
};

struct ast_conditional_expression {
	struct ast_expression		*cond;
	struct ast_expression		*texpr;
	struct ast_expression		*fexpr;
};

enum ast_assignment_type {
	/* Simple assignment operator */
	AST_ASSIGN,

	/* Arithmetic assignment operators */
	AST_ASSIGN_ADD,
	AST_ASSIGN_SUB,
	AST_ASSIGN_MUL,
	AST_ASSIGN_DIV,
	AST_ASSIGN_MOD,

	/* Bitwise assignment operators */
	AST_ASSIGN_BIT_AND,
	AST_ASSIGN_BIT_OR,
	AST_ASSIGN_BIT_XOR,
	AST_ASSIGN_BIT_SHL,
	AST_ASSIGN_BIT_SHR,
};

struct ast_assignment {
	enum ast_assignment_type	kind;
	struct ast_expression		*lhs;
	struct ast_expression		*rhs;
};

enum ast_expression_type {
	/* Identifier expression */
	AST_EXPR_IDENTIFIER,

	/* Constant value expressions */
	AST_EXPR_INT_CONST,
	AST_EXPR_FLOAT_CONST,
	AST_EXPR_CHAR_CONST,
	AST_EXPR_STR_LITERAL,

	/* General unary and binary expressions */
	AST_EXPR_UNARY_OP,
	AST_EXPR_BINARY_OP,

	/* Other expressions */
	AST_EXPR_CALL,
	AST_EXPR_CAST,
	AST_EXPR_CONDITIONAL,
	AST_EXPR_ASSIGNMENT,
};

struct ast_expression {
	enum ast_expression_type			kind;
	union {
		struct ast_identifier			*id;
		struct ast_integer_constant		*int_cst;
		struct ast_float_constant		*float_cst;
		struct ast_char_constant		*char_cst;
		struct ast_string_literal		*str_lit;
		struct ast_unary_operation		*unary_op;
		struct ast_binary_operation		*binary_op;
		struct ast_call_expression		*call;
		struct ast_cast_expression		*cast;
		struct ast_conditional_expression	*cond;
		struct ast_assignment			*asgmt;
	};
	struct list_head				expr_list;
};

struct ast_expression *append_expr(struct ast_expression *expr,
				   struct ast_expression *head);

struct ast_expression *create_identifier_expr(struct symtab *table,
					      char *identifier);

struct ast_expression *create_int_expr(long long value);
struct ast_expression *create_float_expr(long double value);
struct ast_expression *create_char_expr(char value);
struct ast_expression *create_str_expr(char *value);

struct ast_expression *create_unary_expr(enum ast_unary_op_type kind,
					 struct ast_expression *expr);
struct ast_expression *create_binary_expr(enum ast_binary_op_type kind,
					  struct ast_expression *lexpr,
					  struct ast_expression *rexpr);

struct ast_expression *create_call_expr(struct ast_expression *callable,
					struct ast_expression *arg_head);
struct ast_expression *create_cast_expr(struct ast_type *type,
					struct ast_expression *expr);
struct ast_expression *create_cond_expr(struct ast_expression *cond,
					struct ast_expression *texpr,
					struct ast_expression *fexpr);
struct ast_expression *create_assign_expr(enum ast_assignment_type kind,
					  struct ast_expression *lhs,
					  struct ast_expression *rhs);


/* Statements */

struct ast_statement;

struct ast_label_statement {
	struct ast_identifier		*id;
	struct ast_statement		*stmt;
};

struct ast_case_statement {
	struct ast_expression		*expr;
	struct ast_statement		*stmt;
};

struct ast_if_statement {
	struct ast_expression		*cond;
	struct ast_statement		*lbody;
	struct ast_statement		*rbody;
};

struct ast_switch_statement {
	struct ast_expression		*expr;
	struct ast_statement		*body;
};

struct ast_while_statement {
	struct ast_expression		*cond;
	struct ast_statement		*body;
};

enum ast_for_init_type {
	AST_FOR_INIT_STMT,
	AST_FOR_INIT_DECL,
};

struct ast_for_statement {
	struct ast_statement		*init;
	struct ast_expression		*cond;
	struct ast_expression		*advance;
	struct ast_statement		*body;
};

struct ast_goto_statement {
	struct ast_identifier		*id;
};

struct ast_return_statement {
	struct ast_expression		*expr;
};

enum ast_statement_type {
	/* Expression statements */
	AST_STMT_EXPR,

	/* Declaration statements */
	AST_STMT_DECLARATION,

	/* Labeled statements */
	AST_STMT_LABEL,
	AST_STMT_CASE,
	AST_STMT_DEFAULT,

	/* Compound statements */
	AST_STMT_COMPOUND,

	/* Selection statements */
	AST_STMT_IF,
	AST_STMT_SWITCH,

	/* Iteration statements */
	AST_STMT_WHILE,
	AST_STMT_DO_WHILE,
	AST_STMT_FOR,

	/* Jump statements */
	AST_STMT_GOTO,
	AST_STMT_CONTINUE,
	AST_STMT_BREAK,
	AST_STMT_RETURN,
};

struct ast_declaration;

struct ast_statement {
	enum ast_statement_type			kind;
	union {
		struct ast_expression		*expr;
		struct ast_declaration		*decl;
		struct ast_label_statement	*label_stmt;
		struct ast_case_statement	*case_stmt;
		struct ast_if_statement		*if_stmt;
		struct ast_switch_statement	*switch_stmt;
		struct ast_while_statement	*while_stmt;
		struct ast_for_statement	*for_stmt;
		struct ast_goto_statement	*goto_stmt;
		struct ast_return_statement	*return_stmt;
	};
	struct list_head			stmt_list;
};

struct ast_statement *append_stmt(struct ast_statement *stmt, struct ast_statement *head);
struct ast_statement *create_expr_stmt(struct ast_expression *expr);
struct ast_statement *create_decl_stmt(struct ast_declaration *decl);
struct ast_statement *create_label_stmt(struct symtab *table,
					char *identifier,
					struct ast_statement *stmt);
struct ast_statement *create_case_stmt(struct ast_expression *expr,
				       struct ast_statement *stmt);
struct ast_statement *create_compound_stmt(struct ast_statement *head_stmt);
struct ast_statement *create_if_stmt(struct ast_expression *cond,
				     struct ast_statement *lbody,
				     struct ast_statement *rbody);
struct ast_statement *create_switch_stmt(struct ast_expression *expr, struct ast_statement *body);
struct ast_statement *create_while_stmt(enum ast_statement_type kind,
					struct ast_expression *cond,
					struct ast_statement *body);
struct ast_statement *create_for_stmt(enum ast_for_init_type kind,
				      void *init,
				      struct ast_statement *cond,
				      struct ast_expression *advance,
				      struct ast_statement *body);
struct ast_statement *create_goto_stmt(struct symtab *table, char *identifier);
struct ast_statement *create_continue_stmt(void);
struct ast_statement *create_break_stmt(void);
struct ast_statement *create_return_stmt(struct ast_expression *expr);


/* Declarations, definitions & types */

enum ast_storage_class {
	AST_STORCLASS_NONE,
	AST_STORCLASS_TYPEDEF,
	AST_STORCLASS_EXTERN,
	AST_STORCLASS_STATIC,
	AST_STORCLASS_AUTO,
	AST_STORCLASS_REGISTER,
};

enum ast_type_specifier {
	AST_TYPESPEC_VOID,
	AST_TYPESPEC_CHAR,
	AST_TYPESPEC_SHORT,
	AST_TYPESPEC_INT,
	AST_TYPESPEC_LONG,
	AST_TYPESPEC_FLOAT,
	AST_TYPESPEC_DOUBLE,
	AST_TYPESPEC_SIGNED,
	AST_TYPESPEC_UNSIGNED,
	AST_TYPESPEC_BOOL,
	AST_TYPESPEC_COMPLEX,
	/* TODO struct, union, enum */
	/* TODO type names */
};

enum ast_type_qualifier {
	AST_TYPEQUAL_CONST,
	AST_TYPEQUAL_RESTRICT,
	AST_TYPEQUAL_VOLATILE,
};

enum ast_function_specifier {
	AST_FUNCSPEC_INLINE,
};

struct ast_declaration_specs {
	enum ast_storage_class		storage_class;

	union {
		struct {
			/* Type signedness */
			unsigned int	f_signed : 1;
			unsigned int	f_unsigned : 1;

			/* Type specifiers */
			unsigned int	f_void : 1;
			unsigned int	f_char : 1;
			unsigned int	f_short : 1;
			unsigned int	f_int : 1;
			unsigned int	f_long : 1;
			unsigned int	f_long_long : 1;
			unsigned int	f_float : 1;
			unsigned int	f_double : 1;
			unsigned int	f_bool : 1;
			unsigned int	f_complex : 1;

			/* Type qualifiers */
			unsigned int	f_const : 1;
			unsigned int	f_restrict : 1;
			unsigned int	f_volatile : 1;

			/* Function specifier */
			unsigned int	f_inline : 1;
		};
		unsigned short int	flags;
	};
};

enum ast_type_kind {
	AST_TYPE_PRIMITIVE,
	AST_TYPE_FUNCTION,
};

enum ast_ctype {
	AST_CTYPE_UNKNOWN,

	AST_CTYPE_VOID,
	AST_CTYPE_CHAR,
	AST_CTYPE_SHORT_INT,
	AST_CTYPE_INT,
	AST_CTYPE_LONG_INT,
	AST_CTYPE_LONG_LONG_INT,
	AST_CTYPE_FLOAT,
	AST_CTYPE_DOUBLE,
	AST_CTYPE_LONG_DOUBLE,
	AST_CTYPE_BOOL,
	AST_CTYPE_FLOAT_COMPLEX,
	AST_CTYPE_DOUBLE_COMPLEX,
	AST_CTYPE_LONG_DOUBLE_COMPLEX,
};

struct ast_function_type {
	struct ast_type		*ret_type;
	/* TODO Parameter Type List */
};

struct ast_type {
	enum ast_type_kind			kind;
	unsigned int				f_const : 1;
	unsigned int				f_restrict : 1;
	unsigned int				f_volatile : 1;
	unsigned int				f_unsigned : 1;

	union {
		enum ast_ctype			ctype;
		struct ast_function_type	*func_type;
	};
};

struct ast_function {
	struct symtab			*table;
	struct ast_statement		*body;
};

enum ast_declaration_type {
	AST_DECL_IDENTIFIER,
	AST_DECL_FUNCTION,

	AST_DECL_TRANSLATION_UNIT,
};

struct ast_declarator {
	enum ast_declaration_type	kind;
	char				*id;
	struct list_head		decltor_list;
};

struct ast_declaration {
	enum ast_declaration_type	kind;
	enum ast_storage_class		storage_class;
	struct ast_type			*type;
	struct ast_identifier		*id;
	unsigned int			f_used : 1;
	union {
		struct ast_function	*func;
	};
	struct list_head		decl_list;
};

struct ast_declaration_specs *create_decl_specs();
struct ast_declaration_specs *set_storage_class(struct ast_declaration_specs *decl_specs,
						enum ast_storage_class storage_class);
struct ast_declaration_specs *add_type_specifier(struct ast_declaration_specs *decl_specs,
						 enum ast_type_specifier type_specifier);
struct ast_declaration_specs *add_type_qualifier(struct ast_declaration_specs *decl_specs,
						 enum ast_type_qualifier type_qualifier);
struct ast_declaration_specs *add_func_specifier(struct ast_declaration_specs *decl_specs,
						 enum ast_function_specifier func_specifier);

struct ast_type *create_type_from_declspecs(struct ast_declaration_specs *decl_specs);

struct ast_declarator *append_decltor(struct ast_declarator *decltor,
				      struct ast_declarator *head);
struct ast_declarator *create_decltor(char *id);

struct ast_declaration *append_decl(struct ast_declaration *decl, struct ast_declaration *head);
struct ast_declaration *create_decl(struct symtab *table,
				    struct ast_type *type,
				    enum ast_storage_class storage_class,
				    struct ast_declarator *decltor);
struct ast_declaration *create_decls(struct symtab *table,
				     struct ast_declaration_specs *decl_specs,
				     struct ast_declarator *decltor);
struct ast_declaration *create_tunit_decl();
struct ast_declaration *create_func_decl(struct symtab *table,
					 struct ast_declaration_specs *decl_specs,
					struct ast_declarator *decltor,
					 struct ast_statement *body);

#endif /* _AST_H */
