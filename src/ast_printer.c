#include "list.h"
#include "ast_printer.h"

char *get_unary_op_str(struct ast_unary_operation *op)
{
	switch (op->kind) {
		case AST_UNARY_PARENTHESIS:
			return "'()'";
		case AST_UNARY_ADDRESS:
			return "'&'";
		case AST_UNARY_INDIRECTION:
			return "'*'";
		case AST_UNARY_NUM_PLUS:
			return "'+'";
		case AST_UNARY_NUM_NEGATION:
			return "'-'";
		case AST_UNARY_PRE_DECREMENT:
			return "prefix '--'";
		case AST_UNARY_PRE_INCREMENT:
			return "prefix '++'";
		case AST_UNARY_POST_DECREMENT:
			return "postfix '--'";
		case AST_UNARY_POST_INCREMENT:
			return "postfix '++'";
		case AST_UNARY_BIT_NEGATION:
			return "'~'";
		case AST_UNARY_LOGICAL_NEGATION:
			return "'!'";
		case AST_UNARY_SIZEOF_EXPR:
			return "sizeof";
		default:
			return "(?)";
	}
}

char *get_binary_op_str(struct ast_binary_operation *op)
{
	switch (op->kind) {
		case AST_BINARY_ADD:
			return "'+'";
		case AST_BINARY_SUB:
			return "'-'";
		case AST_BINARY_MUL:
			return "'*'";
		case AST_BINARY_DIV:
			return "'/";
		case AST_BINARY_MOD:
			return "'%'";
		case AST_BINARY_BIT_AND:
			return "'&'";
		case AST_BINARY_BIT_OR:
			return "'|'";
		case AST_BINARY_BIT_XOR:
			return "'^'";
		case AST_BINARY_BIT_SHL:
			return "'<<'";
		case AST_BINARY_BIT_SHR:
			return "'>>'";
		case AST_BINARY_LOGICAL_AND:
			return "'&&'";
		case AST_BINARY_LOGICAL_OR:
			return "'||'";
		case AST_BINARY_EQUAL:
			return "'=='";
		case AST_BINARY_NOT_EQUAL:
			return "'!='";
		case AST_BINARY_LESS:
			return "'<'";
		case AST_BINARY_LESS_EQUAL:
			return "'<='";
		case AST_BINARY_GREATER:
			return "'>'";
		case AST_BINARY_GREATER_EQUAL:
			return "'>='";
		default:
			return "(?)";
	}
}

char *get_assign_op_str(struct ast_assignment *asgmt)
{
	switch (asgmt->kind) {
		case AST_ASSIGN:
			return "'='";
		case AST_ASSIGN_ADD:
			return "'+='";
		case AST_ASSIGN_SUB:
			return "'-='";
		case AST_ASSIGN_MUL:
			return "'*='";
		case AST_ASSIGN_DIV:
			return "'/='";
		case AST_ASSIGN_MOD:
			return "'%='";
		case AST_ASSIGN_BIT_AND:
			return "'&='";
		case AST_ASSIGN_BIT_OR:
			return "'|='";
		case AST_ASSIGN_BIT_XOR:
			return "'^='";
		case AST_ASSIGN_BIT_SHL:
			return "'<<='";
		case AST_ASSIGN_BIT_SHR:
			return "'>>='";
		default:
			return "(?)";
	}
}

void print_expression(FILE *file, struct ast_expression *expr)
{
	char label[256];

	switch (expr->kind) {
		case AST_EXPR_IDENTIFIER:
			sprintf(label, "ast_identifier '%s'", expr->id->name);
			break;
		case AST_EXPR_INT_CONST:
			sprintf(label, "ast_integer_constant %lld", expr->int_cst->value);
			break;
		case AST_EXPR_CHAR_CONST:
			sprintf(label, "ast_char_constant '%c'", expr->char_cst->value);
			break;
		case AST_EXPR_FLOAT_CONST:
			sprintf(label, "ast_float_constant '%Lf'", expr->float_cst->value);
			break;
		case AST_EXPR_STR_LITERAL:
			sprintf(label, "ast_string_literal '%s'", expr->str_lit->value);
			break;
		case AST_EXPR_UNARY_OP:
			sprintf(label, "ast_unary_operation %s", get_unary_op_str(expr->unary_op));
			break;
		case AST_EXPR_BINARY_OP:
			sprintf(label, "ast_binary_operation %s", get_binary_op_str(expr->binary_op));
			break;
		case AST_EXPR_ASSIGNMENT:
			sprintf(label, "ast_assignment %s", get_assign_op_str(expr->asgmt));
			break;
		case AST_EXPR_CAST:
			sprintf(label, "ast_cast_expression");
			break;
		case AST_EXPR_CONDITIONAL:
			sprintf(label, "ast_conditional_expression");
			break;
	}

	fprintf(file, "\"%p\" [label=\"%s\"]\n", (void *) expr, label);

	switch (expr->kind) {
		case AST_EXPR_UNARY_OP:
			print_expression(file, expr->unary_op->expr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->unary_op->expr);
			break;
		case AST_EXPR_BINARY_OP:
			print_expression(file, expr->binary_op->lexpr);
			print_expression(file, expr->binary_op->rexpr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->binary_op->lexpr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->binary_op->rexpr);
			break;
		case AST_EXPR_ASSIGNMENT:
			print_expression(file, expr->asgmt->lhs);
			print_expression(file, expr->asgmt->rhs);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->asgmt->lhs);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->asgmt->rhs);
			break;
		case AST_EXPR_CAST:
			print_expression(file, expr->cast->expr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->cast->expr);
			/* TODO print type */
			break;
		case AST_EXPR_CONDITIONAL:
			print_expression(file, expr->cond->texpr);
			print_expression(file, expr->cond->fexpr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->cond->texpr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) expr, (void *) expr->cond->fexpr);
			break;
	}
}

void print_statement(FILE *file, struct ast_statement *stmt)
{
	char label[256];
	struct ast_statement *curr_stmt;

	switch (stmt->kind) {
		case AST_STMT_EXPR:
			sprintf(label, "ast_expression");
			print_expression(file, stmt->expr);
			break;
		case AST_STMT_DECLARATION:
			/* NOTE Ignore declarations for the AST */
			return;
		case AST_STMT_LABEL:
			sprintf(label, "ast_label_statement '%s'", stmt->label_stmt->id->name);
			break;
		case AST_STMT_CASE:
			sprintf(label, "ast_case_statement");
			break;
		case AST_STMT_DEFAULT:
			sprintf(label, "ast_default_statement");
			break;
		case AST_STMT_COMPOUND:
			sprintf(label, "ast_compound_statement");
			break;
		case AST_STMT_IF:
			sprintf(label, "ast_if_statement");
			break;
		case AST_STMT_SWITCH:
			sprintf(label, "ast_switch_statement");
			break;
		case AST_STMT_WHILE:
			sprintf(label, "ast_while_statement");
			break;
		case AST_STMT_DO_WHILE:
			sprintf(label, "ast_do_statement");
			break;
		case AST_STMT_FOR:
			sprintf(label, "ast_for_statement");
			break;
		case AST_STMT_GOTO:
			sprintf(label, "ast_goto_statement '%s'", stmt->goto_stmt->id->name);
			break;
		case AST_STMT_CONTINUE:
			sprintf(label, "ast_continue_statement");
			break;
		case AST_STMT_BREAK:
			sprintf(label, "ast_break_statement");
			break;
		case AST_STMT_RETURN:
			sprintf(label, "ast_return_statement");
			break;
		default:
			/* Consider other statements as null statements */
			return;
	}

	fprintf(file, "\"%p\" [label=\"%s\"]\n", (void *) stmt, label);

	switch (stmt->kind) {
		case AST_STMT_EXPR:
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->expr);
			break;
		case AST_STMT_LABEL:
			print_statement(file, stmt->label_stmt->stmt);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->label_stmt->stmt);
			break;
		case AST_STMT_CASE:
		case AST_STMT_DEFAULT:
			print_statement(file, stmt->case_stmt->stmt);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->case_stmt->stmt);
			break;
		case AST_STMT_COMPOUND:
			list_for_each_entry(curr_stmt, &stmt->stmt_list, stmt_list) {
				if (curr_stmt->kind != AST_STMT_DECLARATION) {
					print_statement(file, curr_stmt);
					fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) curr_stmt);
				}
			}
			break;
		case AST_STMT_IF:
			print_statement(file, stmt->if_stmt->lbody);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->if_stmt->lbody);
			
			if (stmt->if_stmt->rbody != NULL) {
				print_statement(file, stmt->if_stmt->rbody);
				fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->if_stmt->rbody);
			}

			break;
		case AST_STMT_SWITCH:
			print_expression(file, stmt->switch_stmt->expr);
			print_statement(file, stmt->switch_stmt->body);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->switch_stmt->expr);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->switch_stmt->body);
			break;
		case AST_STMT_WHILE:
		case AST_STMT_DO_WHILE:
			print_expression(file, stmt->while_stmt->cond);
			print_statement(file, stmt->while_stmt->body);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->while_stmt->cond);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->while_stmt->body);
			break;
		case AST_STMT_FOR:
			print_statement(file, stmt->for_stmt->init);
			print_expression(file, stmt->for_stmt->cond);
			print_expression(file, stmt->for_stmt->advance);
			print_statement(file, stmt->for_stmt->body);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->for_stmt->init);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->for_stmt->cond);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->for_stmt->advance);
			fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->for_stmt->body);
			break;
		case AST_STMT_RETURN:
			if (stmt->return_stmt->expr != NULL) {
				print_expression(file, stmt->return_stmt->expr);
				fprintf(file, "\"%p\" -> \"%p\"\n", (void *) stmt, (void *) stmt->return_stmt->expr);
			}
			break;
	}
}

void print_ast(FILE *file, struct ast_declaration *head)
{
	struct ast_declaration *curr_decl;

	if (list_empty(&head->decl_list))
		printf("No function defined, therefore there's no AST to be stored.\n");

	list_for_each_entry(curr_decl, &head->decl_list, decl_list) {
		if (curr_decl->kind == AST_DECL_FUNCTION) {
			fprintf(file, "digraph \"%p\" {\n", (void *) curr_decl);
			fprintf(file, "ratio = fill;\n");

			print_statement(file, curr_decl->func->body);

			fprintf(file, "}");
		}
	}
}
