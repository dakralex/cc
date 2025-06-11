#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "regs.h"
#include "insn_selector.h"
#include "list.h"

struct ccir_tuple *peek_next_tuple(struct ccir_tuple *tuple)
{
	return list_next_entry(tuple, tuple_list);
}

void __emit_load_store_asm_stmt(struct ccir_assign *asgmt_tpl,
				struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;
	enum asm_instruction_opcode opcode;

	assert(asgmt_tpl->op2 == NULL);

	/* handle stores... */
	if (asgmt_tpl->dest->type == CCIR_TYPE_SYMBOL) {
		assert(asgmt_tpl->op1 != NULL);
		/* FIXME Assign types to symbols and temporaries in CCIR */
		// assert(asgmt_tpl->op1->type == CCIR_TYPE_INT_WORD);

		/* FIXME check type for store */
		opcode = INSN_SW;
		dest = create_asm_symbol_op(asgmt_tpl->dest->strval);
		source1 = create_asm_temp_op(asgmt_tpl->op1->intval);
		immediate = 0;
	/* ...and loads */
	} else if (asgmt_tpl->dest->type == CCIR_TYPE_TEMP) {
		dest = create_asm_temp_op(asgmt_tpl->dest->intval);

		/* load symbols... */
		if (asgmt_tpl->op1->type == CCIR_TYPE_SYMBOL) {
			/* FIXME check type for load */
			opcode = INSN_LW;
			source1 = create_asm_symbol_op(asgmt_tpl->op1->strval);
			immediate = 0;
		} else if (asgmt_tpl->op1->type == CCIR_TYPE_TEMP) {
			opcode = INSN_MV;
			source1 = create_asm_temp_op(asgmt_tpl->op1->intval);
			immediate = 0;
		/* ...or immediates */
		} else {
			/* FIXME Check if is actually an integer */
			opcode = INSN_LI;
			source1 = NULL;
			immediate = asgmt_tpl->op1->intval;
		}
	} else {
		/* TODO Error handling */
		assert(false);
	}

	append_asm_stmt(create_asm_instruction(opcode, dest, source1, NULL, immediate), head);
}

void __emit_immediateable_asm_stmt(struct ccir_assign *asgmt_tpl,
				   struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source2;
	struct asm_operator *source1;
	struct asm_operator *dest;
	enum asm_instruction_opcode opcode;

	dest = create_asm_temp_op(asgmt_tpl->dest->intval);
	source1 = create_asm_temp_op(asgmt_tpl->op1->intval);

	if (asgmt_tpl->op2->type == CCIR_TYPE_TEMP) {
		source2 = create_asm_temp_op(asgmt_tpl->op2->intval);

		switch (asgmt_tpl->opcode) {
			case CCIR_OP_ADD:	opcode = INSN_ADD; break;
			case CCIR_OP_SUB:	opcode = INSN_SUB; break;
			case CCIR_OP_MUL:	opcode = INSN_MUL; break;
			case CCIR_OP_DIV:	opcode = INSN_DIV; break;
			case CCIR_OP_REM:	opcode = INSN_REM; break;
			case CCIR_OP_LSHL:	opcode = INSN_SLL; break;
			case CCIR_OP_LSHR:	opcode = INSN_SRL; break;
			case CCIR_OP_ASHR:	opcode = INSN_SRA; break;
			case CCIR_OP_AND:	opcode = INSN_AND; break;
			case CCIR_OP_XOR:	opcode = INSN_XOR; break;
			case CCIR_OP_OR:	opcode = INSN_OR; break;
			default:
				assert(false);
		}

		append_asm_stmt(create_asm_instruction(opcode, dest, source1, source2, 0), head);
	} else {
		immediate = asgmt_tpl->op2->intval;

		switch (asgmt_tpl->opcode) {
			case CCIR_OP_ADD:	opcode = INSN_ADDI; break;
			case CCIR_OP_SUB:
				opcode = INSN_ADDI;
				immediate = -immediate;
				break;
			case CCIR_OP_MUL:	opcode = INSN_MUL; break;
			case CCIR_OP_DIV:	opcode = INSN_DIV; break;
			case CCIR_OP_REM:	opcode = INSN_REM; break;
			case CCIR_OP_LSHL:	opcode = INSN_SLLI; break;
			case CCIR_OP_LSHR:	opcode = INSN_SRLI; break;
			case CCIR_OP_ASHR:	opcode = INSN_SRAI; break;
			case CCIR_OP_AND:	opcode = INSN_ANDI; break;
			case CCIR_OP_XOR:	opcode = INSN_XORI; break;
			case CCIR_OP_OR:	opcode = INSN_ORI; break;
			default:
				assert(false);
		}

		append_asm_stmt(create_asm_instruction(opcode, dest, source1, NULL, immediate), head);
	}
}

void emit_asm_assign(struct ccir_assign *asgmt_tpl, struct asm_statement *head)
{
	assert(asgmt_tpl->dest != NULL);

	switch (asgmt_tpl->opcode) {
		case CCIR_OP_NOP:
			__emit_load_store_asm_stmt(asgmt_tpl, head);
			break;
		case CCIR_OP_NEG:
			/* TODO Emit numeric negation */
			assert(false);
			break;
		case CCIR_OP_ADD:
		case CCIR_OP_SUB:
		case CCIR_OP_MUL:
		case CCIR_OP_DIV:
		case CCIR_OP_REM:
		case CCIR_OP_LSHL:
		case CCIR_OP_LSHR:
		case CCIR_OP_ASHR:
		case CCIR_OP_AND:
		case CCIR_OP_XOR:
		case CCIR_OP_OR:
			__emit_immediateable_asm_stmt(asgmt_tpl, head);
			break;
		case CCIR_CMP_LAND:
		case CCIR_CMP_LOR:
		case CCIR_CMP_EQ:
		case CCIR_CMP_NE:
		case CCIR_CMP_GE:
		case CCIR_CMP_LE:
		case CCIR_CMP_GT:
		case CCIR_CMP_LT:
			/* comparison should be handled by branch emission */
			assert(false);
		default:
			assert(false);
	}
}

void emit_asm_label(struct ccir_label *label_tpl, struct asm_statement *head)
{
	append_asm_stmt(create_asm_label(label_tpl->name), head);
}

void emit_asm_goto(struct ccir_goto *goto_tpl, struct asm_statement *head)
{
	struct asm_operator *dest;

	dest = create_asm_label_op(goto_tpl->dest->name);

	append_asm_stmt(create_asm_instruction(INSN_J_SYM, dest, NULL, NULL, 0), head);
}

void swap_asm_operators(struct asm_operator **op_a, struct asm_operator **op_b)
{
	struct asm_operator *op_tmp;

	op_tmp = *op_a;
	*op_a = *op_b;
	*op_b = op_tmp;
}

void emit_asm_branch(struct ccir_tuple *tuple, struct asm_statement *head)
{
	struct asm_operator *source2;
	struct asm_operator *source1;
	struct asm_operator *else_dest;
	struct asm_operator *then_dest;
	enum asm_instruction_opcode opcode;
	struct ccir_tuple *cmp_tpl;
	struct ccir_branch *branch_tpl;

	/* tuple MUST be CCIR_BRANCH, but we need access to other tuples */
	assert(tuple->kind == CCIR_BRANCH);
	assert(tuple->branch_tpl->cond->type == CCIR_TYPE_TEMP);

	branch_tpl = tuple->branch_tpl;

	cmp_tpl = tuple;
	/* FIXME Possible infinite loop */
	do {
		cmp_tpl = peek_next_tuple(cmp_tpl);
	} while (cmp_tpl->kind != CCIR_ASSIGN
		|| cmp_tpl->asgmt_tpl->dest->type != CCIR_TYPE_TEMP
		|| cmp_tpl->asgmt_tpl->dest->intval != branch_tpl->cond->intval);

	cmp_tpl = steal_ir_tuple(cmp_tpl);

	then_dest = create_asm_label_op(branch_tpl->then_label->name);
	else_dest = create_asm_label_op(branch_tpl->else_label->name);

	/* In the following, we generate already inverted comparisons... */

	/* TODO Handle zero value in operators */
	source1 = create_asm_temp_op(cmp_tpl->asgmt_tpl->op1->intval);
	source2 = create_asm_temp_op(cmp_tpl->asgmt_tpl->op2->intval);

	/* TODO Handle unsigned integer comparisons */
	switch (cmp_tpl->asgmt_tpl->opcode) {
		/* Logical operations */
		case CCIR_CMP_LAND:
		case CCIR_CMP_LOR:
			/* TODO Handle more complex comparators */
			assert(false);
			break;

		/* Equality comparators */
		case CCIR_CMP_EQ:
			/* !(a == b) -> a != b */
			opcode = INSN_BNE;
			break;
		case CCIR_CMP_NE:
			/* !(a != b) -> a == b */
			opcode = INSN_BEQ;
			break;

		/* Relatational comparators */
		case CCIR_CMP_GE:
			/* !(a >= b) -> a < b */
			opcode = INSN_BLT;
			break;
		case CCIR_CMP_LE:
			/* !(a <= b) -> b < a */
			opcode = INSN_BLT;
			swap_asm_operators(&source1, &source2);
			break;
		case CCIR_CMP_GT:
			/* !(a > b) -> b >= a */
			opcode = INSN_BGE;
			swap_asm_operators(&source1, &source2);
			break;
		case CCIR_CMP_LT:
			/* !(a < b) -> a >= b */
			opcode = INSN_BGE;
			break;
		default:
			/* Assignment operator is not a comparator */
			assert(false);
	}

	append_asm_stmt(create_asm_instruction(INSN_J_SYM, then_dest, NULL, NULL, 0), head);
	append_asm_stmt(create_asm_instruction(opcode, else_dest, source1, source2, 0), head);
}

void __place_return_register_in_last_stmt(struct ccir_tuple *tuple, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;
	enum asm_instruction_opcode opcode;
	struct ccir_tuple *return_value_tpl;
	struct ccir_return *return_tpl;

	return_tpl = tuple->return_tpl;

	return_value_tpl = tuple;
	/* FIXME Possible infinite loop */
	do {
		return_value_tpl = peek_next_tuple(return_value_tpl);
	} while (return_value_tpl->kind != CCIR_ASSIGN
		|| return_value_tpl->asgmt_tpl->dest->type != CCIR_TYPE_TEMP
		|| return_value_tpl->asgmt_tpl->dest->intval != return_tpl->value->intval);

	return_value_tpl = steal_ir_tuple(return_value_tpl);

	/* FIXME Could collide with register allocator */
	/* FIXME Move machine-dependent code elsewhere */
	dest = create_asm_reg_op(REG_A0);

	/* NOTE Copy-pasted from __emit_load_store_asm_stmt(...) */
	/* load symbols... */
	if (return_value_tpl->asgmt_tpl->op1->type == CCIR_TYPE_SYMBOL) {
		/* FIXME check type for load */
		opcode = INSN_LW;
		source1 = create_asm_symbol_op(return_value_tpl->asgmt_tpl->op1->strval);
		immediate = 0;
	} else if (return_value_tpl->asgmt_tpl->op1->type == CCIR_TYPE_TEMP) {
		opcode = INSN_LW;
		source1 = create_asm_temp_op(return_value_tpl->asgmt_tpl->op1->intval);
		immediate = 0;
	/* ...or immediates */
	} else {
		/* FIXME Check if is actually an integer */
		opcode = INSN_LI;
		source1 = NULL;
		immediate = return_value_tpl->asgmt_tpl->op1->intval;
	}

	prepend_asm_stmt(create_asm_instruction(opcode, dest, source1, NULL, immediate), head);
}

void emit_asm_return(struct ccir_tuple *tuple, struct asm_statement *head)
{

	assert(tuple->kind == CCIR_RETURN);

	if (tuple->return_tpl->value) {
		__place_return_register_in_last_stmt(tuple, head);
	}

	prepend_asm_stmt(create_asm_instruction(INSN_RET, NULL, NULL, NULL, 0), head);
}

void emit_asm_statement(struct ccir_tuple *tuple, struct asm_statement *head)
{
	switch (tuple->kind) {
		case CCIR_NOP:
			break;
		case CCIR_ASSIGN:
			emit_asm_assign(tuple->asgmt_tpl, head);
			break;
		case CCIR_LABEL:
			emit_asm_label(tuple->label_tpl, head);
			break;
		case CCIR_GOTO:
			emit_asm_goto(tuple->goto_tpl, head);
			break;
		case CCIR_BRANCH:
			/* Branches should best be generated with comparison... */
			emit_asm_branch(tuple, head);
			break;
		case CCIR_RETURN:
			emit_asm_return(tuple, head);
			break;
		default:
			assert(false);
	}
}

struct asm_statement *emit_asm_from_ir(struct ccir_tuple *start)
{
	struct asm_statement *head;
	struct ccir_tuple *curr_tuple;

	if (list_empty(&start->tuple_list)) {
		printf("No CCIR generated, therefore there's no ASM to generate.\n");
		return NULL;
	}

	head = create_asm_label("main");

	list_for_each_entry(curr_tuple, &start->tuple_list, tuple_list) {
		emit_asm_statement(curr_tuple, head);
	}

	return head;
}
