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
struct ast_expression *create_cond_expr(struct ast_expression *cond,
					struct ast_expression *texpr,
					struct ast_expression *fexpr);
struct ast_expression *create_assign_expr(enum ast_assignment_type kind,
					  struct ast_expression *lhs,
					  struct ast_expression *rhs);


/* Statements */

struct ast_statement;

struct ast_if_statement {
	struct ast_expression		*cond;
	struct ast_statement		*lbody;
	struct ast_statement		*rbody;
};

struct ast_while_statement {
	struct ast_expression		*cond;
	struct ast_statement		*body;
};

struct ast_return_statement {
	struct ast_expression		*expr;
};

enum ast_statement_type {
	/* Expression statements */
	AST_STMT_EXPR,

	/* Compound statements */
	AST_STMT_COMPOUND,

	/* Selection statements */
	AST_STMT_IF,

	/* Iteration statements */
	AST_STMT_WHILE,
	AST_STMT_DO_WHILE,

	/* Jump statements */
	AST_STMT_CONTINUE,
	AST_STMT_BREAK,
	AST_STMT_RETURN,
};

struct ast_statement {
	enum ast_statement_type			kind;
	union {
		struct ast_expression		*expr;
		struct ast_if_statement		*if_stmt;
		struct ast_while_statement	*while_stmt;
		struct ast_return_statement	*return_stmt;
	};
	struct list_head			stmt_list;
};

struct ast_statement *append_stmt(struct ast_statement *stmt, struct ast_statement *head);
struct ast_statement *create_expr_stmt(struct ast_expression *expr);
struct ast_statement *create_compound_stmt(struct ast_statement *head_stmt);
struct ast_statement *create_if_stmt(struct ast_expression *cond,
				     struct ast_statement *lbody,
				     struct ast_statement *rbody);
struct ast_statement *create_while_stmt(enum ast_statement_type kind,
					struct ast_expression *cond,
					struct ast_statement *body);
struct ast_statement *create_continue_stmt(void);
struct ast_statement *create_break_stmt(void);
struct ast_statement *create_return_stmt(struct ast_expression *expr);

#endif /* _AST_H */
