#ifndef _AST_H
#define _AST_H

#include "symtab.h"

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

enum ast_expression_type {
	/* Identifier expression */
	AST_EXPR_IDENTIFIER,

	/* Constant value expressions */
	AST_EXPR_INT_CONST,
	AST_EXPR_FLOAT_CONST,
	AST_EXPR_CHAR_CONST,
	AST_EXPR_STR_LITERAL,

	/* General unary expressions */
	AST_EXPR_UNARY_OP,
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
	};
};

struct ast_expression *create_identifier_expr(struct symtab *table,
					      char *identifier);

struct ast_expression *create_int_expr(long long value);
struct ast_expression *create_float_expr(long double value);
struct ast_expression *create_char_expr(char value);
struct ast_expression *create_str_expr(char *value);

struct ast_expression *create_unary_expr(enum ast_unary_op_type kind,
					 struct ast_expression *expr);

#endif /* _AST_H */
