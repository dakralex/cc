#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "ir_generator.h"

struct ccir_value *__get_primitive_expr_value(struct ast_expression *expr)
{
	struct ccir_value *value;

	assert(expr != NULL);

	/* TODO get the correct type for integers, chars, and floats */
	switch (expr->kind) {
		case AST_EXPR_IDENTIFIER:
			value = create_ir_symbol(expr->id->name);
			break;
		case AST_EXPR_INT_CONST:
			value = create_ir_int_value(CCIR_TYPE_INT_WORD, 1,
						    expr->int_cst->value);
			break;
		case AST_EXPR_CHAR_CONST:
			value = create_ir_int_value(CCIR_TYPE_INT_BYTE, 1,
						    expr->char_cst->value);
			break;
		case AST_EXPR_FLOAT_CONST:
			value = create_ir_float_value(CCIR_TYPE_FLOAT_BIN32,
						      expr->float_cst->value);
			break;
		case AST_EXPR_STR_LITERAL:
		default:
			/* TODO allocate string literals in data section */
			assert(false);
			break;
	}

	return value;
}

struct ccir_value *emit_primitive_expr(struct ast_expression *expr,
				       struct ccir_tuple *head)
{
	struct ccir_tuple *tuple;
	struct ccir_value *dest;
	struct ccir_value *value;

	assert(head != NULL);

	value = __get_primitive_expr_value(expr);
	dest = create_ir_temp();
	tuple = create_ir_assign(CCIR_OP_NOP, dest, value, NULL);

	append_ir_tuple(tuple, head);

	return dest;
}

struct ccir_value *emit_expression(struct ast_expression *expr,
				   struct ccir_tuple *head)
{
	assert(expr != NULL);
	assert(head != NULL);

	switch (expr->kind) {
		case AST_EXPR_IDENTIFIER:
		case AST_EXPR_INT_CONST:
		case AST_EXPR_CHAR_CONST:
		case AST_EXPR_FLOAT_CONST:
		case AST_EXPR_STR_LITERAL:
			return emit_primitive_expr(expr, head);
		case AST_EXPR_UNARY_OP:
		case AST_EXPR_BINARY_OP:
		case AST_EXPR_ASSIGNMENT:
		case AST_EXPR_CALL:
		case AST_EXPR_CAST:
		case AST_EXPR_CONDITIONAL:
		default:
			/* TODO Unimplemented expressions */
			assert(false);
			return NULL;
	}
}

void emit_statement(struct ast_statement *stmt, struct ccir_tuple *head)
{
	struct ast_statement *curr_stmt;

	switch (stmt->kind) {
		case AST_STMT_EXPR:
			emit_expression(stmt->expr, head);
			break;
		case AST_STMT_DECLARATION:
			/* TODO Handle declaration statements */
			break;
		case AST_STMT_LABEL:
			/* TODO Handle label statements */
			break;
		case AST_STMT_CASE:
		case AST_STMT_DEFAULT:
			/* TODO Handle switch statements */
			assert(false);
			break;
		case AST_STMT_COMPOUND:
			list_for_each_entry(curr_stmt, &stmt->stmt_list, stmt_list) {
				if (curr_stmt->kind != AST_STMT_DECLARATION) {
					emit_statement(curr_stmt, head);
				}
			}
			break;
		case AST_STMT_IF:
			/* TODO Handle if statements */
			break;
		case AST_STMT_SWITCH:
			/* TODO Unimplemented switch statement */
			break;
		case AST_STMT_WHILE:
		case AST_STMT_DO_WHILE:
			/* TODO Handle while statements */
			break;
		case AST_STMT_FOR:
			/* TODO Handle for statements */
			break;
		case AST_STMT_GOTO:
			/* TODO Handle goto statements */
			break;
		case AST_STMT_CONTINUE:
			/* TODO Handle continue statements */
			break;
		case AST_STMT_BREAK:
			/* TODO Handle break statements */
			break;
		case AST_STMT_RETURN:
			/* TODO Handle return statements */
			break;
	}
}

struct ccir_tuple *emit_ir_from_ast(struct ast_declaration *ast_tree)
{
	struct ccir_tuple *head;
	struct ast_declaration *curr_decl;

	if (list_empty(&ast_tree->decl_list)) {
		printf("No function defined, therefore there's no CCIR to generate.\n");
		return NULL;
	}

	head = create_ir_label("main");

	list_for_each_entry(curr_decl, &ast_tree->decl_list, decl_list) {
		if (curr_decl->kind == AST_DECL_FUNCTION
			&& strcmp(curr_decl->id->name, "main") == 0) {
			emit_statement(curr_decl->func->body, head);
		}
	}

	return head;
}
