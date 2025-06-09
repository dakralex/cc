#ifndef _AST_HELPERS_H
#define _AST_HELPERS_H

#include <stdbool.h>

#include "ast.h"

static inline bool is_binary_op(struct ast_expression *expr)
{
	return expr->kind == AST_EXPR_BINARY_OP;
}

static inline bool is_constant_expr(struct ast_expression *expr)
{
	switch (expr->kind) {
		/* TODO For now only allow integer constants */
		case AST_EXPR_INT_CONST:
			return true;
		default:
			return false;
	}
}

#endif /* _AST_HELPERS_H */
