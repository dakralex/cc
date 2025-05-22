#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "ir_generator.h"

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
