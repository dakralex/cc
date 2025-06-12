#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "list.h"

struct ast_expression *append_expr(struct ast_expression *expr,
				   struct ast_expression *head)
{
	list_add(&expr->expr_list, &head->expr_list);

	return expr;
}

struct ast_expression *__create_expr(enum ast_expression_type kind)
{
	struct ast_expression *result;

	result = (struct ast_expression *) calloc(1, sizeof(struct ast_expression));

	result->kind = kind;

	INIT_LIST_HEAD(&result->expr_list);

	return result;
}

struct ast_identifier *__create_identifier(struct symtab *table,
					   char *identifier)
{
	struct ast_identifier *result;

	result = (struct ast_identifier *) calloc(1, sizeof(struct ast_identifier));

	result->name = identifier;
	result->symbol = symtab_get(table, identifier);

	/* TODO Improve interface whether declarations are used */
	if (result->symbol != NULL && result->symbol->decl != NULL)
		result->symbol->decl->f_used = 1;

	return result;
}

struct ast_identifier *__declare_identifier(struct symtab *table,
					   char *identifier,
					   struct ast_declaration *decl)
{
	struct ast_identifier *result;

	result = (struct ast_identifier *) calloc(1, sizeof(struct ast_identifier));

	symtab_tput(table, identifier, decl);

	result->name = identifier;
	result->symbol = symtab_get(table, identifier);

	return result;
}

struct ast_expression *create_identifier_expr(struct symtab *table,
					      char *identifier)
{
	struct ast_expression *result;

	assert(table != NULL);
	assert(identifier != NULL);

	result = __create_expr(AST_EXPR_IDENTIFIER);

	result->id = __create_identifier(table, identifier);

	return result;
}

struct ast_expression *create_int_expr(long long value)
{
	struct ast_expression *result;

	result = __create_expr(AST_EXPR_INT_CONST);
	result->int_cst = (struct ast_integer_constant *) calloc(1, sizeof(struct ast_integer_constant));

	result->int_cst->value = value;

	return result;
}

struct ast_expression *create_float_expr(long double value)
{
	struct ast_expression *result;

	result = __create_expr(AST_EXPR_FLOAT_CONST);
	result->float_cst = (struct ast_float_constant *) calloc(1, sizeof(struct ast_float_constant));

	result->float_cst->value = value;

	return result;
}

struct ast_expression *create_char_expr(char value)
{
	struct ast_expression *result;

	result = __create_expr(AST_EXPR_CHAR_CONST);
	result->char_cst = (struct ast_char_constant *) calloc(1, sizeof(struct ast_char_constant));

	result->char_cst->value = value;

	return result;
}

struct ast_expression *create_str_expr(char *value)
{
	struct ast_expression *result;

	assert(value != NULL);

	result = __create_expr(AST_EXPR_STR_LITERAL);
	result->str_lit = (struct ast_string_literal *) calloc(1, sizeof(struct ast_string_literal));

	/* TODO length could probably be a parameter */
	result->str_lit->length = strlen(value);
	result->str_lit->value = value;

	return result;
}

struct ast_expression *create_unary_expr(enum ast_unary_op_type kind,
					 struct ast_expression *expr)
{
	struct ast_expression *result;

	assert(expr != NULL);

	result = __create_expr(AST_EXPR_UNARY_OP);
	result->unary_op = (struct ast_unary_operation *) calloc(1, sizeof(struct ast_unary_operation));

	result->unary_op->kind = kind;
	result->unary_op->expr = expr;

	return result;
}

struct ast_expression *create_binary_expr(enum ast_binary_op_type kind,
					  struct ast_expression *lexpr,
					  struct ast_expression *rexpr)
{
	struct ast_expression *result;

	assert(lexpr != NULL);
	assert(rexpr != NULL);

	result = __create_expr(AST_EXPR_BINARY_OP);
	result->binary_op = (struct ast_binary_operation *) calloc(1, sizeof(struct ast_binary_operation));

	result->binary_op->kind = kind;
	result->binary_op->lexpr = lexpr;
	result->binary_op->rexpr = rexpr;

	return result;
}

struct ast_expression *create_call_expr(struct ast_expression *callable,
					struct ast_expression *arg_head)
{
	struct ast_expression *result;

	assert(callable != NULL);
	/* arg_head may be NULL, if there are no arguments specified */

	result = __create_expr(AST_EXPR_CALL);
	result->call->callable = callable;
	result->call->arg_head = arg_head;

	return result;
}

struct ast_expression *create_cast_expr(struct ast_type *type,
					struct ast_expression *expr)
{
	struct ast_expression *result;

	assert(type != NULL);
	assert(expr != NULL);

	result = __create_expr(AST_EXPR_CAST);
	result->cast = (struct ast_cast_expression *) calloc(1, sizeof(struct ast_cast_expression));

	result->cast->type = type;
	result->cast->expr = expr;

	return result;
}

struct ast_expression *create_cond_expr(struct ast_expression *cond,
					struct ast_expression *texpr,
					struct ast_expression *fexpr)
{
	struct ast_expression *result;

	assert(cond != NULL);
	assert(texpr != NULL);
	assert(fexpr != NULL);

	result = __create_expr(AST_EXPR_CONDITIONAL);
	result->cond = (struct ast_conditional_expression *) calloc(1, sizeof(struct ast_conditional_expression));

	result->cond->cond = cond;
	result->cond->texpr = texpr;
	result->cond->fexpr = fexpr;

	return result;
}

struct ast_expression *create_assign_expr(enum ast_assignment_type kind,
					  struct ast_expression *lhs,
					  struct ast_expression *rhs)
{
	struct ast_expression *result;

	assert(lhs != NULL);
	assert(rhs != NULL);

	result = __create_expr(AST_EXPR_ASSIGNMENT);
	result->asgmt = (struct ast_assignment *) calloc(1, sizeof(struct ast_assignment));

	result->asgmt->kind = kind;
	result->asgmt->lhs = lhs;
	result->asgmt->rhs = rhs;

	return result;
}

struct ast_statement *__create_stmt(enum ast_statement_type kind)
{
	struct ast_statement *result;

	result = (struct ast_statement *) calloc(1, sizeof(struct ast_statement));

	result->kind = kind;

	INIT_LIST_HEAD(&result->stmt_list);

	return result;
}

struct ast_statement *append_stmt(struct ast_statement *stmt,
				  struct ast_statement *head)
{
	list_add(&stmt->stmt_list, &head->stmt_list);

	return stmt;
}

struct ast_statement *create_expr_stmt(struct ast_expression *expr)
{
	struct ast_statement *result;

	assert(expr != NULL);

	result = __create_stmt(AST_STMT_EXPR);

	result->expr = expr;

	return result;
}

struct ast_statement *create_decl_stmt(struct ast_declaration *decl)
{
	struct ast_statement *result;

	assert(decl != NULL);

	result = __create_stmt(AST_STMT_DECLARATION);

	result->decl = decl;

	return result;
}

struct ast_statement *create_label_stmt(struct symtab *table,
					char *identifier,
					struct ast_statement *stmt)
{
	struct ast_statement *result;

	assert(table != NULL);
	assert(identifier != NULL);
	assert(stmt != NULL);

	result = __create_stmt(AST_STMT_LABEL);
	result->label_stmt = (struct ast_label_statement *) calloc(1, sizeof(struct ast_label_statement));

	result->label_stmt->id = __declare_identifier(table, identifier, NULL);
	result->label_stmt->stmt = stmt;

	return result;
}

struct ast_statement *create_case_stmt(struct ast_expression *expr,
				       struct ast_statement *stmt)
{
	struct ast_statement *result;
	enum ast_statement_type kind;

	/* expr is NULL if it is a default case statement */
	assert(stmt != NULL);

	kind = expr == NULL ? AST_STMT_DEFAULT : AST_STMT_CASE;
	result = __create_stmt(kind);
	result->case_stmt = (struct ast_case_statement *) calloc(1, sizeof(struct ast_case_statement));

	result->case_stmt->expr = expr;
	result->case_stmt->stmt = stmt;

	return result;
}

struct ast_statement *create_compound_stmt(struct ast_statement *head_stmt)
{
	struct ast_statement *result;

	assert(head_stmt != NULL);

	result = __create_stmt(AST_STMT_COMPOUND);

	/* TODO if needed? */
	if (head_stmt)
		append_stmt(result, head_stmt);

	return result;
}

struct ast_statement *create_if_stmt(struct ast_expression *cond,
				     struct ast_statement *lbody,
				     struct ast_statement *rbody)
{
	struct ast_statement *result;

	assert(cond != NULL);
	/* lbody may be NULL if there's no then body */
	/* rbody may be NULL if there's no else body */

	result = __create_stmt(AST_STMT_IF);
	result->if_stmt = (struct ast_if_statement *) calloc(1, sizeof(struct ast_if_statement));

	result->if_stmt->cond = cond;
	result->if_stmt->lbody = lbody;
	result->if_stmt->rbody = rbody;

	return result;
}

struct ast_statement *create_switch_stmt(struct ast_expression *expr,
					 struct ast_statement *body)
{
	struct ast_statement *result;

	assert(expr != NULL);
	/* body may be NULL if there's no body */

	result = __create_stmt(AST_STMT_SWITCH);
	result->switch_stmt = (struct ast_switch_statement *) calloc(1, sizeof(struct ast_switch_statement));

	result->switch_stmt->expr = expr;
	result->switch_stmt->body = body;

	return result;
}

struct ast_statement *create_while_stmt(enum ast_statement_type kind,
					struct ast_expression *cond,
					struct ast_statement *body)
{
	struct ast_statement *result;

	assert(AST_STMT_WHILE == kind || AST_STMT_DO_WHILE == kind);
	assert(cond != NULL);
	/* body may be NULL if there's no body */

	result = __create_stmt(kind);
	result->while_stmt = (struct ast_while_statement *) calloc(1, sizeof(struct ast_while_statement));

	result->while_stmt->cond = cond;
	result->while_stmt->body = body;

	return result;
}

struct ast_statement *create_for_stmt(enum ast_for_init_type kind,
				      void *init,
				      struct ast_statement *cond,
				      struct ast_expression *advance,
				      struct ast_statement *body)
{
	struct ast_statement *result;

	/* FIXME non-existant condition should be replaced by non-zero value */
	assert(cond != NULL);
	assert(cond->kind == AST_STMT_EXPR);
	/* init, advance, and body may be NULL if they're omitted */

	result = __create_stmt(AST_STMT_FOR);
	result->for_stmt = (struct ast_for_statement *) calloc(1, sizeof(struct ast_for_statement));

	/* FIXME Improve this by a properly typed init variable or helper */
	if (kind == AST_FOR_INIT_DECL)
		init = create_decl_stmt((struct ast_declaration *) init);

	result->for_stmt->init = (struct ast_statement *) init;
	result->for_stmt->cond = cond->expr;
	result->for_stmt->advance = advance;
	result->for_stmt->body = body;

	return result;
}

struct ast_statement *create_goto_stmt(struct symtab *table,
				       char *identifier)
{
	struct ast_statement *result;

	assert(table != NULL);
	assert(identifier != NULL);

	result = __create_stmt(AST_STMT_GOTO);
	result->goto_stmt = (struct ast_goto_statement *) calloc(1, sizeof(struct ast_goto_statement));

	result->goto_stmt->id = __create_identifier(table, identifier);

	return result;
}

struct ast_statement *create_continue_stmt(void)
{
	return __create_stmt(AST_STMT_CONTINUE);
}

struct ast_statement *create_break_stmt(void)
{
	return __create_stmt(AST_STMT_BREAK);
}

struct ast_statement *create_return_stmt(struct ast_expression *expr)
{
	struct ast_statement *result;

	result = __create_stmt(AST_STMT_RETURN);
	result->return_stmt = (struct ast_return_statement *) calloc(1, sizeof(struct ast_return_statement));

	result->return_stmt->expr = expr;

	return result;
}

struct ast_declaration_specs *create_decl_specs()
{
	struct ast_declaration_specs *result;

	result = (struct ast_declaration_specs *) calloc(1, sizeof(struct ast_declaration_specs));

	return result;
}

struct ast_declaration_specs *set_storage_class(struct ast_declaration_specs *decl_specs,
						enum ast_storage_class storage_class)
{
	assert(decl_specs != NULL);

	/* TODO Check whether the storage class is allowed */

	if (decl_specs->storage_class == AST_STORCLASS_NONE)
		decl_specs->storage_class = storage_class;
	else { /* TODO Error handling */ };

	return decl_specs;
}

struct ast_declaration_specs *add_type_specifier(struct ast_declaration_specs *decl_specs,
						 enum ast_type_specifier type_specifier)
{
	assert(decl_specs != NULL);

	/* TODO Check whether the type specifiers are allowed */
	/* TODO enum, struct, union and type names will need more than an enum */

	switch (type_specifier) {
		case AST_TYPESPEC_VOID:
			decl_specs->f_void = 1;
			break;
		case AST_TYPESPEC_CHAR:
			decl_specs->f_char = 1;
			break;
		case AST_TYPESPEC_SHORT:
			decl_specs->f_short = 1;
			break;
		case AST_TYPESPEC_INT:
			decl_specs->f_int = 1;
			break;
		case AST_TYPESPEC_LONG:
			if (decl_specs->f_long)
				decl_specs->f_long_long = 1;
			else
				decl_specs->f_long = 1;

			break;
		case AST_TYPESPEC_FLOAT:
			decl_specs->f_float = 1;
			break;
		case AST_TYPESPEC_DOUBLE:
			decl_specs->f_double = 1;
			break;
		case AST_TYPESPEC_SIGNED:
			decl_specs->f_signed = 1;
			break;
		case AST_TYPESPEC_UNSIGNED:
			decl_specs->f_unsigned = 1;
			break;
		case AST_TYPESPEC_BOOL:
			decl_specs->f_bool = 1;
			break;
		case AST_TYPESPEC_COMPLEX:
			decl_specs->f_complex = 1;
			break;
		default: { /* TODO Error handling */ }
	}

	return decl_specs;
}

struct ast_declaration_specs *add_type_qualifier(struct ast_declaration_specs *decl_specs,
						 enum ast_type_qualifier type_qualifier)
{
	assert(decl_specs != NULL);

	/* TODO Check whether the type qualifiers are allowed */

	switch (type_qualifier) {
		case AST_TYPEQUAL_CONST:
			decl_specs->f_const = 1;
			break;
		case AST_TYPEQUAL_RESTRICT:
			decl_specs->f_restrict = 1;
			break;
		case AST_TYPEQUAL_VOLATILE:
			decl_specs->f_volatile = 1;
			break;
		default: { /* TODO Error handling */ }
	}

	return decl_specs;
}

struct ast_declaration_specs *add_func_specifier(struct ast_declaration_specs *decl_specs,
						 enum ast_function_specifier func_specifier)
{
	assert(decl_specs != NULL);

	/* TODO Check whether the function specifiers are allowed */

	switch (func_specifier) {
		case AST_FUNCSPEC_INLINE:
			decl_specs->f_inline = 1;
			break;
		default: { /* TODO Error handling */ }
	}

	return decl_specs;
}

struct ast_type *create_type_from_declspecs(struct ast_declaration_specs *decl_specs)
{
	struct ast_type *result;

	result = (struct ast_type *) calloc(1, sizeof(struct ast_type));

	result->kind = AST_TYPE_PRIMITIVE;
	result->f_const = decl_specs->f_const;
	result->f_restrict = decl_specs->f_restrict;
	result->f_volatile = decl_specs->f_volatile;

	/* TODO restrict only allowed for pointers */
	/* TODO void is not allowed for primitive */
	/* TODO check whether the combinations are valid */

	/* assumes that 'char' = 'signed char' */
	result->f_unsigned = decl_specs->f_unsigned;

	if (decl_specs->f_char) {
		result->ctype = AST_CTYPE_CHAR;
	} else if (decl_specs->f_short) {
		result->ctype = AST_CTYPE_SHORT_INT;
	} else if (decl_specs->f_long_long) {
		result->ctype = AST_CTYPE_LONG_LONG_INT;
	} else if (decl_specs->f_long) {
		result->ctype = AST_CTYPE_LONG_INT;
	} else if (decl_specs->f_int | decl_specs->f_unsigned) {
		result->ctype = AST_CTYPE_INT;
	} else if (decl_specs->f_bool) {
		result->ctype = AST_CTYPE_BOOL;
	} else if (decl_specs->f_float) {
		if (decl_specs->f_complex) {
			result->ctype = AST_CTYPE_FLOAT_COMPLEX;
		} else {
			result->ctype = AST_CTYPE_FLOAT;
		}
	} else if (decl_specs->f_double) {
		if (decl_specs->f_long) {
			if (decl_specs->f_complex) {
				result->ctype = AST_CTYPE_LONG_DOUBLE_COMPLEX;
			} else {
				result->ctype = AST_CTYPE_LONG_DOUBLE;
			}
		} else {
			if (decl_specs->f_complex) {
				result->ctype = AST_CTYPE_DOUBLE_COMPLEX;
			} else {
				result->ctype = AST_CTYPE_DOUBLE;
			}
		}
	} else {
		/* TODO Error handling */
		result->ctype = AST_CTYPE_UNKNOWN;
	}

	return result;
}

struct ast_declarator *append_decltor(struct ast_declarator *decltor,
				      struct ast_declarator *head)
{
	list_add(&decltor->decltor_list, &head->decltor_list);

	return decltor;
}

struct ast_declarator *create_decltor(char *id)
{
	struct ast_declarator *result;

	result = (struct ast_declarator *) calloc(1, sizeof(struct ast_declarator));

	result->kind = AST_DECL_IDENTIFIER;
	result->id = id;

	INIT_LIST_HEAD(&result->decltor_list);

	return result;
}

struct ast_declaration *__create_decl(enum ast_declaration_type kind)
{
	struct ast_declaration *result;

	result = (struct ast_declaration *) calloc(1, sizeof(struct ast_declaration));

	result->kind = kind;

	INIT_LIST_HEAD(&result->decl_list);

	return result;
}

struct ast_declaration *append_decl(struct ast_declaration *decl,
				    struct ast_declaration *head)
{
	list_add(&decl->decl_list, &head->decl_list);

	return decl;
}

struct ast_declaration *create_decl(struct symtab *table,
				    struct ast_type *type,
				    enum ast_storage_class storage_class,
				    struct ast_declarator *decltor)
{
	struct ast_declaration *result;

	assert(table != NULL);
	assert(type != NULL);
	assert(decltor != NULL);

	result = __create_decl(decltor->kind);

	result->storage_class = storage_class;
	result->type = type;
	result->id = __declare_identifier(table, decltor->id, result);

	return result;
}

struct ast_declaration *create_decls(struct symtab *table,
				     struct ast_declaration_specs *decl_specs,
				     struct ast_declarator *decltor)
{
	struct ast_declarator *curr_decltor;
	struct ast_declaration *last_decl = NULL;
	struct ast_declaration *curr_decl = NULL;
	enum ast_storage_class storage_class;
	struct ast_type *type;

	assert(table != NULL);
	assert(decl_specs != NULL);
	assert(decltor != NULL);

	type = create_type_from_declspecs(decl_specs);
	storage_class = decl_specs->storage_class;

	curr_decl = create_decl(table, type, storage_class, decltor);

	list_for_each_entry(curr_decltor, &decltor->decltor_list, decltor_list) {
		curr_decl = create_decl(table, type, storage_class, curr_decltor);

		if (last_decl != NULL)
			append_decl(curr_decl, last_decl);

		last_decl = curr_decl;
	}

	return curr_decl;
}

struct ast_declaration *create_tunit_decl()
{
	return __create_decl(AST_DECL_TRANSLATION_UNIT);
}

struct ast_declaration *create_func_decl(struct symtab *table,
					 struct ast_declaration_specs *decl_specs,
					struct ast_declarator *decltor,
					 struct ast_statement *body)
{
	struct ast_declaration *result;
	enum ast_storage_class storage_class;
	struct ast_type *type;

	assert(table != NULL);
	assert(decltor != NULL);
	assert(decl_specs != NULL);

	type = create_type_from_declspecs(decl_specs);
	storage_class = decl_specs->storage_class;

	result = __create_decl(AST_DECL_FUNCTION);

	result->storage_class = storage_class;
	result->type = type;
	result->id = __declare_identifier(table, decltor->id, result);

	result->func = (struct ast_function *) calloc(1, sizeof(struct ast_function));

	result->func->table = table;
	result->func->body = body;

	return result;
}
