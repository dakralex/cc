#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "ast_helpers.h"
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

struct ccir_value *__emit_inc_dec_expr(struct ast_expression *expr,
				       int value, bool treat_as_post,
				       struct ccir_tuple *head)
{
	struct ccir_value *summand;
	struct ccir_value *temp2;
	struct ccir_value *temp1;
	struct ccir_value *source;

	assert(expr != NULL);
	assert(head != NULL);

	/* FIXME This should already be done in a semantic checker */
	assert(expr->kind == AST_EXPR_IDENTIFIER);

	/* FIXME Could be emit_primitive_expression, no? */
	temp1 = emit_expression(expr, head);

	/* FIXME Maybe a little hacky to get it from the stack... */
	/* FIXME Does result in a segfault in __print_ir_assign(...) */
	source = get_ir_source(list_next_entry(head, tuple_list));
	source = create_ir_symbol(source->strval);

	/* We need an extra copy for post-inc/decrement expressions */
	if (treat_as_post)
		temp2 = create_ir_temp();
	else
		temp2 = temp1;

	summand = create_ir_int_value(source->type, source->f_unsigned, value);

	append_ir_tuple(create_ir_assign(CCIR_OP_ADD, temp2, temp1, summand), head);
	append_ir_tuple(create_ir_assign(CCIR_OP_NOP, source, temp2, NULL), head);

	/* Pre returns the new value, Post returns the old value */
	return temp1;
}

struct ccir_value *emit_unary_op(struct ast_unary_operation *unary_op,
				 struct ccir_tuple *head)
{
	struct ccir_value *temp;
	struct ccir_value *dest;
	enum ccir_assign_op assign_op;

	assert(unary_op != NULL);
	assert(head != NULL);

	switch (unary_op->kind) {
		case AST_UNARY_PARENTHESIS:
		case AST_UNARY_NUM_PLUS:	assign_op = CCIR_OP_NOP; break;
		case AST_UNARY_NUM_NEGATION:	assign_op = CCIR_OP_NEG; break;
		case AST_UNARY_PRE_DECREMENT:
			return __emit_inc_dec_expr(unary_op->expr, -1, false, head);
		case AST_UNARY_PRE_INCREMENT:
			return __emit_inc_dec_expr(unary_op->expr, 1, false, head);
		case AST_UNARY_POST_DECREMENT:
			return __emit_inc_dec_expr(unary_op->expr, -1, true, head);
		case AST_UNARY_POST_INCREMENT:
			return __emit_inc_dec_expr(unary_op->expr, 1, true, head);
		case AST_UNARY_BIT_NEGATION: /* TODO One's complement */
		case AST_UNARY_LOGICAL_NEGATION:
		case AST_UNARY_ADDRESS:
		case AST_UNARY_INDIRECTION:
		case AST_UNARY_SIZEOF_EXPR:
		default:
			/* TODO Unimplemented unary operators */
			assert(false);
	}

	dest = create_ir_temp();

	temp = emit_expression(unary_op->expr, head);

	append_ir_tuple(create_ir_assign(assign_op, dest, temp, NULL), head);

	return dest;
}

struct ccir_value *emit_binary_op(struct ast_binary_operation *binary_op,
				  struct ccir_tuple *head)
{
	struct ccir_value *rhs;
	struct ccir_value *lhs;
	struct ccir_value *dest;
	enum ccir_assign_op assign_op;

	assert(binary_op != NULL);
	assert(head != NULL);

	switch (binary_op->kind) {
		case AST_BINARY_MUL:		assign_op = CCIR_OP_MUL; break;
		case AST_BINARY_DIV:		assign_op = CCIR_OP_DIV; break;
		case AST_BINARY_MOD:		assign_op = CCIR_OP_REM; break;
		case AST_BINARY_ADD:		assign_op = CCIR_OP_ADD; break;
		case AST_BINARY_SUB:		assign_op = CCIR_OP_SUB; break;
		case AST_BINARY_BIT_SHL:	assign_op = CCIR_OP_LSHL; break;
		/* TODO should do CCIR_OP_LSHR for unsigned integers? */
		case AST_BINARY_BIT_SHR:	assign_op = CCIR_OP_ASHR; break;
		case AST_BINARY_BIT_AND:	assign_op = CCIR_OP_AND; break;
		case AST_BINARY_BIT_XOR:	assign_op = CCIR_OP_XOR; break;
		case AST_BINARY_BIT_OR:		assign_op = CCIR_OP_OR; break;
		case AST_BINARY_LESS:		assign_op = CCIR_CMP_LT; break;
		case AST_BINARY_LESS_EQUAL:	assign_op = CCIR_CMP_LE; break;
		case AST_BINARY_GREATER:	assign_op = CCIR_CMP_GT; break;
		case AST_BINARY_GREATER_EQUAL:	assign_op = CCIR_CMP_GE; break;
		case AST_BINARY_EQUAL:		assign_op = CCIR_CMP_EQ; break;
		case AST_BINARY_NOT_EQUAL:	assign_op = CCIR_CMP_NE; break;
		case AST_BINARY_LOGICAL_AND:	assign_op = CCIR_CMP_LAND; break;
		case AST_BINARY_LOGICAL_OR:	assign_op = CCIR_CMP_LOR; break;
		default:
			/* TODO Error handling */
			assert(false);
	}

	dest = create_ir_temp();

	lhs = emit_expression(binary_op->lexpr, head);

	if (is_constant_expr(binary_op->rexpr))
		rhs = __get_primitive_expr_value(binary_op->rexpr);
	else
		rhs = emit_expression(binary_op->rexpr, head);

	append_ir_tuple(create_ir_assign(assign_op, dest, lhs, rhs), head);

	return dest;
}

struct ccir_value *emit_assignment(struct ast_assignment *asgmt,
				   struct ccir_tuple *head)
{
	struct ccir_value *temp;
	struct ccir_value *value;
	struct ccir_value *dest;
	enum ccir_assign_op assign_op;

	assert(asgmt != NULL);
	assert(head != NULL);

	switch (asgmt->kind) {
		case AST_ASSIGN:		assign_op = CCIR_OP_NOP; break;
		case AST_ASSIGN_ADD:		assign_op = CCIR_OP_ADD; break;
		case AST_ASSIGN_SUB:		assign_op = CCIR_OP_SUB; break;
		case AST_ASSIGN_MUL:		assign_op = CCIR_OP_MUL; break;
		case AST_ASSIGN_DIV:		assign_op = CCIR_OP_DIV; break;
		case AST_ASSIGN_MOD:		assign_op = CCIR_OP_REM; break;
		case AST_ASSIGN_BIT_AND:	assign_op = CCIR_OP_AND; break;
		case AST_ASSIGN_BIT_OR:		assign_op = CCIR_OP_OR; break;
		case AST_ASSIGN_BIT_XOR:	assign_op = CCIR_OP_XOR; break;
		case AST_ASSIGN_BIT_SHL:	assign_op = CCIR_OP_LSHL; break;
		/* TODO use CCIR_OP_LSHR if integer is unsigned? */
		case AST_ASSIGN_BIT_SHR:	assign_op = CCIR_OP_ASHR; break;
		default:
			/* TODO Error handling */
			assert(false);
	}

	/* FIXME This should already be done in a semantic checker */
	assert(asgmt->lhs->kind == AST_EXPR_IDENTIFIER);

	/* FIXME This should be abstracted out from here */
	dest = create_ir_symbol(asgmt->lhs->id->name);

	if (asgmt->kind == AST_ASSIGN) {
		/* simply assign the value without an operation... */
		value = emit_expression(asgmt->rhs, head);
	} else {
		/* ...else this self-modifies and executes an operation */
		/* FIXME Could be emit_primitive_expression, no? */
		temp = emit_expression(asgmt->lhs, head);
		value = emit_expression(asgmt->rhs, head);

		append_ir_tuple(create_ir_assign(assign_op, temp, temp, value), head);
	}

	append_ir_tuple(create_ir_assign(CCIR_OP_NOP, dest, value, NULL), head);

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
			return emit_unary_op(expr->unary_op, head);
		case AST_EXPR_BINARY_OP:
			return emit_binary_op(expr->binary_op, head);
		case AST_EXPR_ASSIGNMENT:
			return emit_assignment(expr->asgmt, head);
		case AST_EXPR_CALL:
		case AST_EXPR_CAST:
		case AST_EXPR_CONDITIONAL:
		default:
			/* TODO Unimplemented call, cast, conditional expr */
			assert(false);
			return NULL;
	}
}

void emit_label_stmt(struct ast_label_statement *label_stmt,
		     struct ccir_tuple *head)
{
	assert(label_stmt != NULL);
	assert(head != NULL);

	append_ir_tuple(create_ir_label(label_stmt->id->name), head);
	emit_statement(label_stmt->stmt, head);
}

void emit_if_stmt(struct ast_if_statement *if_stmt, struct ccir_tuple *head)
{
	struct ccir_label *after_label_value;
	struct ccir_label *else_label_value;
	struct ccir_label *then_label_value;
	struct ccir_tuple *after_label;
	struct ccir_tuple *else_label;
	struct ccir_tuple *then_label;
	struct ccir_value *cond;

	assert(if_stmt != NULL);
	assert(head != NULL);

	/* TODO allow more complex comparisons in if conditions */
	assert(is_binary_op(if_stmt->cond));

	cond = emit_expression(if_stmt->cond, head);

	then_label = create_ir_label(NULL);
	else_label = create_ir_label(NULL);
	then_label_value = get_ir_label(then_label);
	else_label_value = get_ir_label(else_label);
	append_ir_tuple(create_ir_branch(cond, then_label_value, else_label_value), head);

	if (if_stmt->rbody) {
		after_label = create_ir_label(NULL);
		after_label_value = get_ir_label(after_label);
	}

	append_ir_tuple(then_label, head);
	if (if_stmt->lbody) {
		emit_statement(if_stmt->lbody, head);

		if (if_stmt->rbody)
			append_ir_tuple(create_ir_goto(after_label_value), head);
	}

	append_ir_tuple(else_label, head);
	if (if_stmt->rbody) {
		emit_statement(if_stmt->rbody, head);
		append_ir_tuple(after_label, head);
	}
}

void emit_goto_stmt(struct ast_goto_statement *goto_stmt,
		    struct ccir_tuple *head)
{
	struct ccir_label *dest_label_value;
	struct ccir_tuple *dest_label;

	assert(goto_stmt != NULL);
	assert(head != NULL);

	dest_label = create_ir_label(goto_stmt->id->name);
	dest_label_value = get_ir_label(dest_label);

	append_ir_tuple(create_ir_goto(dest_label_value), head);
}

void emit_return_stmt(struct ast_return_statement *return_stmt,
		      struct ccir_tuple *head)
{
	struct ccir_value *value;

	assert(return_stmt != NULL);
	assert(head != NULL);

	if (return_stmt->expr)
		value = emit_expression(return_stmt->expr, head);
	else
		value = NULL;

	append_ir_tuple(create_ir_return(value), head);
}

void __emit_statement(struct ast_statement *stmt,
		      struct ccir_label *continue_label,
		      struct ccir_label *break_label,
		      struct ccir_tuple *head)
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
			emit_label_stmt(stmt->label_stmt, head);
			break;
		case AST_STMT_CASE:
		case AST_STMT_DEFAULT:
			/* TODO Handle switch statements */
			assert(false);
			break;
		case AST_STMT_COMPOUND:
			list_for_each_entry(curr_stmt, &stmt->stmt_list, stmt_list) {
				if (curr_stmt->kind != AST_STMT_DECLARATION) {
					__emit_statement(curr_stmt, continue_label, break_label, head);
				}
			}
			break;
		case AST_STMT_IF:
			emit_if_stmt(stmt->if_stmt, head);
			break;
		case AST_STMT_SWITCH:
			/* TODO Unimplemented switch statement */
			break;
		case AST_STMT_WHILE:
			emit_while_stmt(stmt->while_stmt, false, head);
			break;
		case AST_STMT_DO_WHILE:
			emit_while_stmt(stmt->while_stmt, true, head);
			break;
		case AST_STMT_FOR:
			emit_for_stmt(stmt->for_stmt, head);
			break;
		case AST_STMT_GOTO:
			emit_goto_stmt(stmt->goto_stmt, head);
			break;
		case AST_STMT_CONTINUE:
			/* check whether statement is inside a loop */
			assert(continue_label != NULL);

			append_ir_tuple(create_ir_goto(continue_label), head);
			break;
		case AST_STMT_BREAK:
			/* check whether statement is inside a loop */
			assert(break_label != NULL);

			append_ir_tuple(create_ir_goto(break_label), head);
			break;
		case AST_STMT_RETURN:
			emit_return_stmt(stmt->return_stmt, head);
			break;
	}
}

void __emit_loop_cond(struct ast_expression *cond_expr,
		      struct ccir_tuple *body_label,
		      struct ccir_tuple *cond_label,
		      struct ccir_tuple *end_label,
		      struct ccir_tuple *head)
{
	struct ccir_label *end_label_value;
	struct ccir_label *body_label_value;
	struct ccir_value *cond;

	append_ir_tuple(cond_label, head);
	cond = emit_expression(cond_expr, head);
	body_label_value = get_ir_label(body_label);
	end_label_value = get_ir_label(end_label);
	append_ir_tuple(create_ir_branch(cond, body_label_value, end_label_value), head);
}

void __emit_loop_body(struct ast_statement *stmt,
		      struct ccir_tuple *body_label,
		      struct ccir_tuple *continue_label,
		      struct ccir_tuple *break_label,
		      struct ccir_tuple *head)
{
	struct ccir_label *break_label_value;
	struct ccir_label *continue_label_value;

	append_ir_tuple(body_label, head);

	continue_label_value = get_ir_label(continue_label);

	if (stmt) {
		break_label_value = get_ir_label(break_label);
		__emit_statement(stmt, continue_label_value, break_label_value, head);
	}

	append_ir_tuple(create_ir_goto(continue_label_value), head);
}

void emit_while_stmt(struct ast_while_statement *while_stmt,
		     bool treat_as_post, struct ccir_tuple *head)
{
	struct ccir_tuple *end_label;
	struct ccir_tuple *body_label;
	struct ccir_tuple *cond_label;

	assert(while_stmt != NULL);
	assert(head != NULL);

	/* TODO allow more complex comparisons in while conditions */
	assert(is_binary_op(while_stmt->cond));

	cond_label = create_ir_label(NULL);
	body_label = create_ir_label(NULL);
	end_label = create_ir_label(NULL);

	if (treat_as_post) {
		__emit_loop_body(while_stmt->body, body_label, cond_label, end_label, head);
		__emit_loop_cond(while_stmt->cond, body_label, cond_label, end_label, head);
	} else {
		__emit_loop_cond(while_stmt->cond, body_label, cond_label, end_label, head);
		__emit_loop_body(while_stmt->body, body_label, cond_label, end_label, head);
	}

	append_ir_tuple(end_label, head);
}

void emit_for_stmt(struct ast_for_statement *for_stmt, struct ccir_tuple *head)
{
	struct ccir_label *cond_label_value;
	struct ccir_tuple *end_label;
	struct ccir_tuple *advance_label;
	struct ccir_tuple *body_label;
	struct ccir_tuple *cond_label;

	assert(for_stmt != NULL);
	assert(head != NULL);

	/* TODO allow more complex comparisons in for conditions */
	assert(is_binary_op(for_stmt->cond));

	cond_label = create_ir_label(NULL);
	body_label = create_ir_label(NULL);
	advance_label = create_ir_label(NULL);
	end_label = create_ir_label(NULL);

	emit_statement(for_stmt->init, head);

	__emit_loop_cond(for_stmt->cond, body_label, cond_label, end_label, head);
	__emit_loop_body(for_stmt->body, body_label, advance_label, end_label, head);

	append_ir_tuple(advance_label, head);
	emit_expression(for_stmt->advance, head);
	cond_label_value = get_ir_label(cond_label);
	append_ir_tuple(create_ir_goto(cond_label_value), head);

	append_ir_tuple(end_label, head);
}

void emit_statement(struct ast_statement *stmt, struct ccir_tuple *head)
{
	__emit_statement(stmt, NULL, NULL, head);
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
