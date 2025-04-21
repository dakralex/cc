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

enum ast_expression_type {
	/* Identifier expression */
	AST_EXPR_IDENTIFIER,

	/* Constant value expressions */
	AST_EXPR_INT_CONST,
	AST_EXPR_FLOAT_CONST,
	AST_EXPR_CHAR_CONST,
	AST_EXPR_STR_LITERAL,
};

struct ast_expression {
	enum ast_expression_type			kind;
	union {
		struct ast_identifier			*id;
		struct ast_integer_constant		*int_cst;
		struct ast_float_constant		*float_cst;
		struct ast_char_constant		*char_cst;
		struct ast_string_literal		*str_lit;
	};
};

struct ast_expression *create_identifier_expr(struct symtab *table,
					      char *identifier);

struct ast_expression *create_int_expr(long long value);
struct ast_expression *create_float_expr(long double value);
struct ast_expression *create_char_expr(char value);
struct ast_expression *create_str_expr(char *value);

#endif /* _AST_H */
