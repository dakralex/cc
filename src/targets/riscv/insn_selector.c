#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "regs.h"
#include "insn_selector.h"
#include "list.h"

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
			/* TODO Handle branch tuples */
			break;
		case CCIR_RETURN:
			/* TODO Handle return tuples */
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
