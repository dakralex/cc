#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "ir.h"
#include "list.h"

struct ccir_value *create_ir_int_value(enum ccir_type type,
				       unsigned int f_unsigned,
				       unsigned long value)
{
	struct ccir_value *result;

	result = (struct ccir_value *) calloc(1, sizeof(struct ccir_value));

	result->type = type;
	result->f_unsigned = f_unsigned;
	result->intval = value;

	return result;
}

struct ccir_value *create_ir_float_value(enum ccir_type type, double value)
{
	struct ccir_value *result;

	result = (struct ccir_value *) calloc(1, sizeof(struct ccir_value));

	result->type = type;
	result->floatval = value;

	return result;
}

struct ccir_value *create_ir_symbol(char *name)
{
	struct ccir_value *result;

	result = (struct ccir_value *) calloc(1, sizeof(struct ccir_value));

	result->type = CCIR_TYPE_SYMBOL;
	result->strval = name;

	return result;
}

/* TODO Introduce counter for temporaries + labels */
unsigned long temp_count = 1;

struct ccir_value *create_ir_temp(void)
{
	struct ccir_value *result;

	result = (struct ccir_value *) calloc(1, sizeof(struct ccir_value));

	result->type = CCIR_TYPE_TEMP;
	result->intval = temp_count++;

	return result;
}

struct ccir_value *get_ir_target(struct ccir_tuple *tuple)
{
	assert(tuple->kind == CCIR_ASSIGN);

	return tuple->asgmt_tpl->dest;
}

struct ccir_value *get_ir_source(struct ccir_tuple *tuple)
{
	assert(tuple->kind == CCIR_ASSIGN);
	assert(tuple->asgmt_tpl->op1 != NULL);
	assert(tuple->asgmt_tpl->op1->type == CCIR_TYPE_SYMBOL);
	assert(tuple->asgmt_tpl->op2 == NULL);

	return tuple->asgmt_tpl->op1;
}

struct ccir_label *get_ir_label(struct ccir_tuple *tuple)
{
	return tuple->label_tpl;
}

struct ccir_tuple *append_ir_tuple(struct ccir_tuple *tuple,
				   struct ccir_tuple *head)
{
	list_add(&tuple->tuple_list, &head->tuple_list);

	return tuple;
}

struct ccir_tuple *steal_ir_tuple(struct ccir_tuple *tuple)
{
	list_del(&tuple->tuple_list);

	return tuple;
}

struct ccir_tuple *__create_ir_tuple(enum ccir_kind kind)
{
	struct ccir_tuple *result;

	result = (struct ccir_tuple *) calloc(1, sizeof(struct ccir_tuple));
	result->kind = kind;

	INIT_LIST_HEAD(&result->tuple_list);

	return result;
}

struct ccir_tuple *create_ir_assign(enum ccir_assign_op assign_op,
				    struct ccir_value *dest,
				    struct ccir_value *op1,
				    struct ccir_value *op2)
{
	struct ccir_tuple *result;

	assert(dest != NULL);
	assert(op1 != NULL);
	/* op2 may be NULL if unary operation */

	result = __create_ir_tuple(CCIR_ASSIGN);
	result->asgmt_tpl = (struct ccir_assign *) calloc(1, sizeof(struct ccir_assign));

	result->asgmt_tpl->opcode = assign_op;
	result->asgmt_tpl->dest = dest;
	result->asgmt_tpl->op1 = op1;
	result->asgmt_tpl->op2 = op2;

	return result;
}

struct ccir_tuple *create_ir_label(char *name)
{
	struct ccir_tuple *result;

	result = __create_ir_tuple(CCIR_LABEL);
	result->label_tpl = (struct ccir_label *) calloc(1, sizeof(struct ccir_label));

	/* name may be NULL to create a temporary label */
	if (name == NULL) {
		/* TODO Improve handling of long label names */
		result->label_tpl->name = (char *) calloc(64, sizeof(char));
		sprintf(result->label_tpl->name, ".%lu", temp_count++);
	} else {
		result->label_tpl->name = name;
	}

	return result;
}

struct ccir_tuple *create_ir_goto(struct ccir_label *dest)
{
	struct ccir_tuple *result;

	assert(dest != NULL);

	result = __create_ir_tuple(CCIR_GOTO);
	result->goto_tpl = (struct ccir_goto *) calloc(1, sizeof(struct ccir_goto));

	result->goto_tpl->dest = dest;

	return result;
}

struct ccir_tuple *create_ir_branch(struct ccir_value *cond,
				    struct ccir_label *then_label,
				    struct ccir_label *else_label)
{
	struct ccir_tuple *result;

	assert(cond != NULL);
	assert(then_label != NULL);
	assert(else_label != NULL);

	result = __create_ir_tuple(CCIR_BRANCH);
	result->branch_tpl = (struct ccir_branch *) calloc(1, sizeof(struct ccir_branch));

	result->branch_tpl->cond = cond;
	result->branch_tpl->then_label = then_label;
	result->branch_tpl->else_label = else_label;

	return result;
}

struct ccir_tuple *create_ir_return(struct ccir_value *value)
{
	struct ccir_tuple *result;

	/* value may be NULL if return is void */

	result = __create_ir_tuple(CCIR_RETURN);
	result->return_tpl = (struct ccir_return *) calloc(1, sizeof(struct ccir_return));

	result->return_tpl->value = value;

	return result;
}
