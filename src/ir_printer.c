#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "ir_printer.h"

void __get_ir_value_str(struct ccir_value *value, char *strval)
{
	assert(value != NULL);

	switch (value->type) {
		case CCIR_TYPE_VOID:
			strval = "";
			break;
		case CCIR_TYPE_TEMP:
			sprintf(strval, "%%%ld", value->intval);
			break;
		case CCIR_TYPE_SYMBOL:
			sprintf(strval, "%%%s", value->strval);
			break;
		case CCIR_TYPE_INT_BYTE:
			if (value->f_unsigned)
				sprintf(strval, "%u", (unsigned char) value->intval);
			else
				sprintf(strval, "%d", (signed char) value->intval);
			break;
		case CCIR_TYPE_INT_HALF:
			if (value->f_unsigned)
				sprintf(strval, "%u", (unsigned short) value->intval);
			else
				sprintf(strval, "%d", (signed short) value->intval);
			break;
		case CCIR_TYPE_INT_WORD:
			if (value->f_unsigned)
				sprintf(strval, "%u", (unsigned int) value->intval);
			else
				sprintf(strval, "%d", (signed int) value->intval);
			break;
		case CCIR_TYPE_INT_DWORD:
			if (value->f_unsigned)
				sprintf(strval, "%lu", (unsigned long) value->intval);
			else
				sprintf(strval, "%ld", (signed long) value->intval);
			break;
		case CCIR_TYPE_FLOAT_BIN32:
			sprintf(strval, "%f", (float) value->floatval);
			break;
		case CCIR_TYPE_FLOAT_BIN64:
			sprintf(strval, "%f", (double) value->floatval);
			break;
		default:
			sprintf(strval, " (unknown value)");
	}
}

char *__get_ir_type_str(struct ccir_value *value)
{
	switch (value->type) {
		case CCIR_TYPE_VOID:
			return "void";
		case CCIR_TYPE_TEMP:
		case CCIR_TYPE_SYMBOL:
			return "";
		case CCIR_TYPE_INT_BYTE:
			if (value->f_unsigned)
				return "u8";
			else
				return "i8";
		case CCIR_TYPE_INT_HALF:
			if (value->f_unsigned)
				return "u16";
			else
				return "i16";
		case CCIR_TYPE_INT_WORD:
			if (value->f_unsigned)
				return "u32";
			else
				return "i32";
		case CCIR_TYPE_INT_DWORD:
			if (value->f_unsigned)
				return "u64";
			else
				return "i64";
		case CCIR_TYPE_FLOAT_BIN32:
			return "f32";
		case CCIR_TYPE_FLOAT_BIN64:
			return "f64";
		default:
			return "(unknown type)";
	}
}

char *__get_ir_assign_op_str(struct ccir_assign *asgmt_tpl)
{
	switch (asgmt_tpl->opcode) {
		case CCIR_OP_NOP:
			/* TODO load/store/assign */
			if (asgmt_tpl->dest->type == CCIR_TYPE_SYMBOL) {
				if (asgmt_tpl->op2 != NULL) {
					return "store?";
				}
				return "store";
			} else if (asgmt_tpl->dest->type == CCIR_TYPE_TEMP) {
				if (asgmt_tpl->op2 != NULL) {
					return "load?";
				}

				if (asgmt_tpl->op1->type == CCIR_TYPE_SYMBOL
					|| asgmt_tpl->op1->type == CCIR_TYPE_TEMP) {
					return "load";
				} else {
					return "load imm";
				}
			} else {
				return "hm?";
			}
			break;
		case CCIR_OP_NEG:
			return "neg";
		case CCIR_OP_ADD:
			return "add";
		case CCIR_OP_SUB:
			return "sub";
		case CCIR_OP_MUL:
			return "mul";
		case CCIR_OP_DIV:
			return "div";
		case CCIR_OP_REM:
			return "rem";
		case CCIR_OP_LSHL:
			return "lshl";
		case CCIR_OP_LSHR:
			return "lshr";
		case CCIR_OP_ASHR:
			return "ashr";
		case CCIR_OP_AND:
			return "and";
		case CCIR_OP_XOR:
			return "xor";
		case CCIR_OP_OR:
			return "or";
		case CCIR_CMP_LAND:
			return "cmp land";
		case CCIR_CMP_LOR:
			return "cmp lor";
		case CCIR_CMP_EQ:
			return "cmp eq";
		case CCIR_CMP_NE:
			return "cmp ne";
		case CCIR_CMP_GE:
			return "cmp ge";
		case CCIR_CMP_LE:
			return "cmp le";
		case CCIR_CMP_GT:
			return "cmp gt";
		case CCIR_CMP_LT:
			return "cmp lt";
		default:
			return "(unknown opcode)";
	}

	return "(unknown opcode)";
}

void __print_ir_assign(FILE *file, struct ccir_assign *asgmt_tpl)
{
	/* TODO Improve handling of long value strings */
	char dest_str[64];
	char op1_str[64];
	char op2_str[64];

	assert(asgmt_tpl != NULL);
	assert(asgmt_tpl->dest != NULL);
	assert(asgmt_tpl->op1 != NULL);

	__get_ir_value_str(asgmt_tpl->dest, dest_str);
	__get_ir_value_str(asgmt_tpl->op1, op1_str);

	/* asgmt_tpl->op2 may be NULL */
	if (asgmt_tpl->op2) {
		__get_ir_value_str(asgmt_tpl->op2, op2_str);

		fprintf(file,
			"\t%s = %s %s %s, %s\n",
			dest_str,
			__get_ir_assign_op_str(asgmt_tpl),
			__get_ir_type_str(asgmt_tpl->op1),
			op1_str,
			op2_str);
	} else {
		fprintf(file,
			"\t%s = %s %s %s\n",
			dest_str,
			__get_ir_assign_op_str(asgmt_tpl),
			__get_ir_type_str(asgmt_tpl->op1),
			op1_str);
	}
}

void __print_ir_label(FILE *file, struct ccir_label *label_tpl)
{
	fprintf(file, "%%%s:\n", label_tpl->name);
}

void __print_ir_goto(FILE *file, struct ccir_goto *goto_tpl)
{
	fprintf(file, "\tgoto %%%s\n", goto_tpl->dest->name);
}

void __print_ir_branch(FILE *file, struct ccir_branch *branch_tpl)
{
	/* TODO Improve handling of long condition value strings */
	char condval_str[64];

	__get_ir_value_str(branch_tpl->cond, condval_str);

	fprintf(file,
		"\tbranch %s, label %%%s, label %%%s\n",
		condval_str,
		branch_tpl->then_label->name,
		branch_tpl->else_label->name);
}

void __print_ir_return(FILE *file, struct ccir_return *return_tpl)
{
	/* TODO Improve handling of long return value strings */
	char retval_str[64];

	if (return_tpl->value == NULL) {
		fprintf(file, "\tret\n");
	} else {
		__get_ir_value_str(return_tpl->value, retval_str);

		fprintf(file, "\tret %s\n", retval_str);
	}
}

void print_ir_tuple(FILE *file, struct ccir_tuple *tuple)
{
	switch (tuple->kind) {
		case CCIR_NOP:
			fprintf(file, "nop");
			break;
		case CCIR_ASSIGN:
			__print_ir_assign(file, tuple->asgmt_tpl);
			break;
		case CCIR_LABEL:
			__print_ir_label(file, tuple->label_tpl);
			break;
		case CCIR_GOTO:
			__print_ir_goto(file, tuple->goto_tpl);
			break;
		case CCIR_BRANCH:
			__print_ir_branch(file, tuple->branch_tpl);
			break;
		case CCIR_RETURN:
			__print_ir_return(file, tuple->return_tpl);
			break;
		default:
			fprintf(file, "\t<unknown tuple type>\n");
	}
}

void print_ir_listing(FILE *file, struct ccir_tuple *head)
{
	struct ccir_tuple *curr_tuple;

	if (list_empty(&head->tuple_list))
		printf("No CCIR generated, therefore there's nothing to print.\n");

	print_ir_tuple(file, head);
	list_for_each_entry_reverse(curr_tuple, &head->tuple_list, tuple_list) {
		print_ir_tuple(file, curr_tuple);
	}
}
