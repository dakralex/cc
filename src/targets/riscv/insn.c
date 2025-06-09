#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#include "insn.h"
#include "list.h"

enum asm_instruction_format __get_insn_format_from_opcode(enum asm_instruction_opcode opcode)
{
	switch (opcode) {
		/* INSN_FORMAT_R */
		case INSN_ADD:
		case INSN_AND:
		case INSN_OR:
		case INSN_SLL:
		case INSN_SLT:
		case INSN_SLTU:
		case INSN_SRA:
		case INSN_SRL:
		case INSN_SUB:
		case INSN_XOR:
		/* INSN_FORMAT_R + M extension */
		case INSN_DIV:
		case INSN_DIVU:
		case INSN_MUL:
		case INSN_MULH:
		case INSN_MULSU:
		case INSN_MULU:
		case INSN_REM:
		case INSN_REMU:
			return INSN_FORMAT_R;

		/* INSN_FORMAT_I */
		case INSN_ADDI:
		case INSN_ANDI:
		case INSN_JALR:
		case INSN_LB:
		case INSN_LBU:
		case INSN_LH:
		case INSN_LHU:
		case INSN_LW:
		case INSN_ORI:
		case INSN_SLLI:
		case INSN_SLTI:
		case INSN_SLTIU:
		case INSN_SRAI:
		case INSN_SRLI:
		case INSN_XORI:
			return INSN_FORMAT_I;

		/* INSN_FORMAT_S */
		case INSN_SB:
		case INSN_SH:
		case INSN_SW:
			return INSN_FORMAT_S;

		/* INSN_FORMAT_B */
		case INSN_BEQ:
		case INSN_BGE:
		case INSN_BGEU:
		case INSN_BLT:
		case INSN_BLTU:
		case INSN_BNE:
			return INSN_FORMAT_B;

		/* INSN_FORMAT_U */
		case INSN_AUIPC:
		case INSN_LUI:
			return INSN_FORMAT_U;

		/* INSN_FORMAT_J */
		case INSN_JAL:
			return INSN_FORMAT_J;

		/* INSN_FORMAT_P_NOARGS */
		case INSN_EBREAK:
		case INSN_ECALL:
		case INSN_NOP:
		case INSN_RET:
			return INSN_FORMAT_P_NOARGS;

		/* INSN_FORMAT_P_SYM */
		case INSN_J_SYM:
			return INSN_FORMAT_P_SYM;

		/* INSN_FORMAT_P_RDIMM */
		case INSN_LI:
			return INSN_FORMAT_P_RDIMM;

		/* INSN_FORMAT_P_RDSYM */
		case INSN_LA:
		case INSN_LB_SYM:
		case INSN_LH_SYM:
		case INSN_MV:
			return INSN_FORMAT_P_RDSYM;

		/* INSN_FORMAT_P_RDSYMRT */
		case INSN_SB_SYM:
		case INSN_SH_SYM:
			return INSN_FORMAT_P_RDSYMRT;

		default:
			assert(false);
	}
}

struct asm_operator *__create_asm_operator(enum asm_operator_type kind)
{
	struct asm_operator *result;

	result = (struct asm_operator *) calloc(1, sizeof(struct asm_operator));
	result->kind = kind;

	return result;
}

struct asm_operator *create_asm_symbol_op(char *name)
{
	struct asm_operator *result;

	result = __create_asm_operator(ASMOP_TYPE_SYMBOL);
	
	result->name = name;

	return result;
}

struct asm_operator *create_asm_label_op(char *name)
{
	struct asm_operator *result;

	result = __create_asm_operator(ASMOP_TYPE_LABEL);
	
	result->name = name;

	return result;
}

struct asm_operator *create_asm_temp_op(unsigned long temp)
{
	struct asm_operator *result;

	result = __create_asm_operator(ASMOP_TYPE_TEMP);
	
	result->temp = temp;

	return result;
}

struct asm_operator *create_asm_reg_op(enum register_slot reg)
{
	struct asm_operator *result;

	result = __create_asm_operator(ASMOP_TYPE_REG);
	
	result->reg = reg;

	return result;
}

struct asm_statement *__create_asm_statement(enum asm_statement_type kind)
{
	struct asm_statement *result;

	result = (struct asm_statement *) calloc(1, sizeof(struct asm_statement));
	result->kind = kind;

	INIT_LIST_HEAD(&result->stmt_list);

	return result;
}

struct asm_statement *prepend_asm_stmt(struct asm_statement *stmt,
				       struct asm_statement *head)
{
	list_add_tail(&stmt->stmt_list, &head->stmt_list);

	return stmt;
}

struct asm_statement *append_asm_stmt(struct asm_statement *stmt,
				      struct asm_statement *head)
{
	list_add(&stmt->stmt_list, &head->stmt_list);

	return stmt;
}

struct asm_statement *create_asm_instruction(enum asm_instruction_opcode opcode,
					     struct asm_operator *dest,
					     struct asm_operator *source1,
					     struct asm_operator *source2,
					     long long immediate)
{
	struct asm_statement *result;

	result = __create_asm_statement(INSN_TYPE_INSN);
	result->insn = (struct asm_instruction *) calloc(1, sizeof(struct asm_instruction));

	result->insn->format = __get_insn_format_from_opcode(opcode);
	result->insn->opcode = opcode;
	result->insn->dest = dest;
	result->insn->source1 = source1;
	result->insn->source2 = source2;
	result->insn->immediate = immediate;

	return result;
}

struct asm_statement *create_asm_label(char *label)
{
	struct asm_statement *result;

	result = __create_asm_statement(INSN_TYPE_LABEL);

	result->label = label;

	return result;
}
