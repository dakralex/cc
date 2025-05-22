#ifndef _IR_H
#define _IR_H

#include "list_types.h"

/* IR Values */

enum ccir_type {
	CCIR_TYPE_VOID,

	CCIR_TYPE_TEMP,
	CCIR_TYPE_SYMBOL,

	CCIR_TYPE_INT_BYTE,
	CCIR_TYPE_INT_HALF,
	CCIR_TYPE_INT_WORD,
	CCIR_TYPE_INT_DWORD,

	CCIR_TYPE_FLOAT_BIN32,
	CCIR_TYPE_FLOAT_BIN64,
};

struct ccir_value {
	enum ccir_type		type;
	unsigned int		f_unsigned : 1;
	union {
		unsigned long	intval;
		unsigned char	charval;
		double		floatval;
		char		*strval;
	};
};

struct ccir_value *create_ir_int_value(enum ccir_type type,
				       unsigned int f_unsigned,
				       unsigned long value);
struct ccir_value *create_ir_float_value(enum ccir_type type,
					 double value);
struct ccir_value *create_ir_symbol(char *name);
struct ccir_value *create_ir_temp(void);


/* IR Tuples */

enum ccir_kind {
	CCIR_NOP,

	CCIR_ASSIGN,
	CCIR_LABEL,
	CCIR_GOTO,
	CCIR_BRANCH,
	CCIR_RETURN,
};

enum ccir_assign_op {
	CCIR_OP_NOP,	/* unary */

	/* Arithmetic operations */
	CCIR_OP_NEG,	/* unary */
	CCIR_OP_ADD,
	CCIR_OP_SUB,
	CCIR_OP_MUL,
	CCIR_OP_DIV,
	CCIR_OP_REM,

	/* Bitwise operations */
	CCIR_OP_LSHL,
	CCIR_OP_LSHR,
	CCIR_OP_ASHR,
	CCIR_OP_AND,
	CCIR_OP_XOR,
	CCIR_OP_OR,

	/* Logical operations */
	CCIR_CMP_LAND,
	CCIR_CMP_LOR,

	/* Equality comparators */
	CCIR_CMP_EQ,
	CCIR_CMP_NE,

	/* Relatational comparators */
	CCIR_CMP_GE,
	CCIR_CMP_LE,
	CCIR_CMP_GT,
	CCIR_CMP_LT,
};

struct ccir_assign {
	enum ccir_assign_op	opcode;
	struct ccir_value	*dest;
	struct ccir_value	*op1;
	struct ccir_value	*op2;
};

struct ccir_label {
	char			*name;
};

struct ccir_goto {
	struct ccir_label	*dest;
};

struct ccir_branch {
	struct ccir_value	*cond;
	struct ccir_label	*then_label;
	struct ccir_label	*else_label;
};

struct ccir_return {
	struct ccir_value	*value;
};

struct ccir_tuple {
	enum ccir_kind			kind;
	union {
		struct ccir_assign	*asgmt_tpl;
		struct ccir_label	*label_tpl;
		struct ccir_goto	*goto_tpl;
		struct ccir_branch	*branch_tpl;
		struct ccir_return	*return_tpl;
	};
	struct list_head		tuple_list;
};

struct ccir_value *get_ir_target(struct ccir_tuple *tuple);
struct ccir_value *get_ir_source(struct ccir_tuple *tuple);
struct ccir_label *get_ir_label(struct ccir_tuple *tuple);

struct ccir_tuple *append_ir_tuple(struct ccir_tuple *tuple,
				   struct ccir_tuple *head);
struct ccir_tuple *steal_ir_tuple(struct ccir_tuple *tuple);

struct ccir_tuple *create_ir_assign(enum ccir_assign_op assign_op,
				    struct ccir_value *dest,
				    struct ccir_value *op1,
				    struct ccir_value *op2);
struct ccir_tuple *create_ir_label(char *name);
struct ccir_tuple *create_ir_goto(struct ccir_label *dest);
struct ccir_tuple *create_ir_branch(struct ccir_value *cond,
				    struct ccir_label *then_label,
				    struct ccir_label *else_label);
struct ccir_tuple *create_ir_return(struct ccir_value *value);

#endif /* _IR_H */
