#ifndef _IR_GENERATOR_H
#define _IR_GENERATOR_H

#include <stdbool.h>

#include "ast.h"
#include "ir.h"

struct ccir_value *emit_primitive_expr(struct ast_expression *expr,
				       struct ccir_tuple *head);
struct ccir_value *emit_unary_op(struct ast_unary_operation *unary_op,
				 struct ccir_tuple *head);
struct ccir_value *emit_binary_op(struct ast_binary_operation *binary_op,
				  struct ccir_tuple *head);
struct ccir_value *emit_assignment(struct ast_assignment *asgmt,
				   struct ccir_tuple *head);

struct ccir_value *emit_expression(struct ast_expression *expr,
				   struct ccir_tuple *head);

void emit_label_stmt(struct ast_label_statement *label_stmt,
		     struct ccir_tuple *head);
void emit_if_stmt(struct ast_if_statement *if_stmt, struct ccir_tuple *head);
void emit_while_stmt(struct ast_while_statement *while_stmt,
		     bool treast_as_post, struct ccir_tuple *head);
void emit_for_stmt(struct ast_for_statement *for_stmt, struct ccir_tuple *head);
void emit_goto_stmt(struct ast_goto_statement *goto_stmt,
		    struct ccir_tuple *head);
void emit_return_stmt(struct ast_return_statement *return_stmt,
		      struct ccir_tuple *head);

void emit_statement(struct ast_statement *stmt, struct ccir_tuple *head);

struct ccir_tuple *emit_ir_from_ast(struct ast_declaration *ast_tree);

#endif /* _IR_GENERATOR_H */
