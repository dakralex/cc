#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "list.h"
#include "asm_printer.h"

void print_asm_label(FILE *file, char *label)
{
	fprintf(file, "%s:\n", label);
}

char *__get_asm_reg_str(enum register_slot slot)
{
	switch (slot) {
		case REG_X0:		return "x0";
		case REG_RA:		return "ra";
		case REG_SP:		return "sp";
		case REG_GP:		return "gp";
		case REG_TP:		return "tp";
		case REG_T0:		return "t0";
		case REG_T1:		return "t1";
		case REG_T2:		return "t2";
		case REG_S0:		return "s0";
		case REG_S1:		return "s1";
		case REG_A0:		return "a0";
		case REG_A1:		return "a1";
		case REG_A2:		return "a2";
		case REG_A3:		return "a3";
		case REG_A4:		return "a4";
		case REG_A5:		return "a5";
		case REG_A6:		return "a6";
		case REG_A7:		return "a7";
		case REG_S2:		return "s2";
		case REG_S3:		return "s3";
		case REG_S4:		return "s4";
		case REG_S5:		return "s5";
		case REG_S6:		return "s6";
		case REG_S7:		return "s7";
		case REG_S8:		return "s8";
		case REG_S9:		return "s9";
		case REG_S10:		return "s10";
		case REG_S11:		return "s11";
		case REG_T3:		return "t3";
		case REG_T4:		return "t4";
		case REG_T5:		return "t5";
		case REG_T6:		return "t6";
		default:
			assert(false);
			return NULL;
	}
}

char *__get_asm_op_str(struct asm_operator *op)
{
	/* TODO Improve printing of assembly operators */
	char *return_str;

	if (op == NULL)
		return "";

	switch (op->kind) {
		case ASMOP_TYPE_SYMBOL:
			return_str = calloc(64, sizeof(char));
			sprintf(return_str, "$%s", op->name);
			return return_str;
		case ASMOP_TYPE_LABEL:
			return_str = calloc(64, sizeof(char));
			sprintf(return_str, "%s", op->name);
			return return_str;
		case ASMOP_TYPE_TEMP:
			return_str = calloc(64, sizeof(char));
			sprintf(return_str, "%%%lu", op->temp);
			return return_str;
		case ASMOP_TYPE_REG:
			return __get_asm_reg_str(op->reg);
		default:
			assert(false);
	}
}

char *__get_asm_opcode_str(enum asm_instruction_opcode opcode)
{
	switch (opcode) {
		/* INSN_FORMAT_R */
		case INSN_ADD:		return "add";
		case INSN_AND:		return "and";
		case INSN_OR:		return "or";
		case INSN_SLL:		return "sll";
		case INSN_SLT:		return "slt";
		case INSN_SLTU:		return "sltu";
		case INSN_SRA:		return "sra";
		case INSN_SRL:		return "srl";
		case INSN_SUB:		return "sub";
		case INSN_XOR:		return "xor";
		/* INSN_FORMAT_R + M extension */
		case INSN_DIV:		return "div";
		case INSN_DIVU:		return "divu";
		case INSN_MUL:		return "mul";
		case INSN_MULH:		return "mulu";
		case INSN_MULSU:	return "mulsu";
		case INSN_MULU:		return "mulu";
		case INSN_REM:		return "rem";
		case INSN_REMU:		return "remu";
		/* INSN_FORMAT_I */
		case INSN_ADDI:		return "addi";
		case INSN_ANDI:		return "andi";
		case INSN_JALR:		return "jalr";
		case INSN_LB:		return "lb";
		case INSN_LBU:		return "lbu";
		case INSN_LH:		return "lh";
		case INSN_LHU:		return "lhu";
		case INSN_LW:		return "lw";
		case INSN_ORI:		return "ori";
		case INSN_SLLI:		return "slli";
		case INSN_SLTI:		return "slti";
		case INSN_SLTIU:	return "sltiu";
		case INSN_SRAI:		return "srai";
		case INSN_SRLI:		return "srli";
		case INSN_XORI:		return "xori";
		/* INSN_FORMAT_S */
		case INSN_SB:		return "sb";
		case INSN_SH:		return "sh";
		case INSN_SW:		return "sw";
		/* INSN_FORMAT_B */
		case INSN_BEQ:		return "beq";
		case INSN_BGE:		return "bge";
		case INSN_BGEU:		return "bgeu";
		case INSN_BLT:		return "blt";
		case INSN_BLTU:		return "bltu";
		case INSN_BNE:		return "bne";
		/* INSN_FORMAT_U */
		case INSN_AUIPC:	return "aupic";
		case INSN_LUI:		return "lui";
		/* INSN_FORMAT_J */
		case INSN_JAL:		return "jal";
		/* INSN_FORMAT_P_NOARGS */
		case INSN_EBREAK:	return "ebreak";
		case INSN_ECALL:	return "ecall";
		case INSN_RET:		return "ret";
		case INSN_NOP:		return "nop";
		/* INSN_FORMAT_P_SYM */
		case INSN_J_SYM:	return "j";
		/* INSN_FORMAT_P_RDIMM */
		case INSN_LI:		return "li";
		/* INSN_FORMAT_P_RDSYM */
		case INSN_LA:		return "la";
		case INSN_LB_SYM:	return "lb";
		case INSN_LH_SYM:	return "lh";
		case INSN_MV:		return "mv";
		/* INSN_FORMAT_P_RDSYMRT */
		case INSN_SB_SYM:	return "sb";
		case INSN_SH_SYM:	return "sh";
		default:
			assert(false);
			return NULL;
	}
}

void print_asm_instruction(FILE *file, struct asm_instruction *insn)
{
	char *opcode_str;

	opcode_str = __get_asm_opcode_str(insn->opcode);

	switch (insn->format) {
		case INSN_FORMAT_R:
			fprintf(file,
				"\t%s\t%s, %s, %s\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				__get_asm_op_str(insn->source1),
				__get_asm_op_str(insn->source2));
			break;
		case INSN_FORMAT_I:
			/* FIXME Should check for other memory load instrs */
			if (insn->opcode == INSN_LW) {
				fprintf(file,
					"\t%s\t%s, %lld(%s)\n",
					opcode_str,
					__get_asm_op_str(insn->dest),
					insn->immediate,
					__get_asm_op_str(insn->source1));
			} else {
				fprintf(file,
					"\t%s\t%s, %s, %lld\n",
					opcode_str,
					__get_asm_op_str(insn->dest),
					__get_asm_op_str(insn->source1),
					insn->immediate);
			}
			break;
		case INSN_FORMAT_S:
			fprintf(file,
				"\t%s\t%s, %lld(%s)\n",
				opcode_str,
				__get_asm_op_str(insn->source1),
				insn->immediate,
				__get_asm_op_str(insn->dest));
			break;
		case INSN_FORMAT_B:
			fprintf(file,
				"\t%s\t%s, %s, %s\n",
				opcode_str,
				__get_asm_op_str(insn->source1),
				__get_asm_op_str(insn->source2),
				__get_asm_op_str(insn->dest));
			break;
		case INSN_FORMAT_U:
			fprintf(file,
				"\t%s\t%s, %lld\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				insn->immediate);
			break;
		case INSN_FORMAT_J:
			fprintf(file,
				"\t%s\t%s, %lld\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				insn->immediate);
			break;
		case INSN_FORMAT_P_NOARGS:
			fprintf(file, "\t%s\n", opcode_str);
			break;
		case INSN_FORMAT_P_SYM:
			fprintf(file,
				"\t%s\t%s\n",
				opcode_str,
				__get_asm_op_str(insn->dest));
			break;
		case INSN_FORMAT_P_RDIMM:
			fprintf(file,
				"\t%s\t%s, %lld\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				insn->immediate);
			break;
		case INSN_FORMAT_P_RDSYM:
			fprintf(file,
				"\t%s\t%s, %s\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				__get_asm_op_str(insn->source1));
			break;
		case INSN_FORMAT_P_RDSYMRT:
			fprintf(file,
				"\t%s\t%s, %s, %s\n",
				opcode_str,
				__get_asm_op_str(insn->dest),
				__get_asm_op_str(insn->source1),
				__get_asm_op_str(insn->source2));
			break;
		default:
			assert(false);
	}
}

void print_asm_statement(FILE *file, struct asm_statement *stmt)
{
	switch (stmt->kind) {
		case INSN_TYPE_LABEL:
			print_asm_label(file, stmt->label);
			break;
		case INSN_TYPE_INSN:
			print_asm_instruction(file, stmt->insn);
			break;
		default:
			assert(false);
	}
}

void print_asm_listing(FILE *file, struct asm_statement *head)
{
	struct asm_statement *curr_stmt;

	if (list_empty(&head->stmt_list))
		printf("No ASM generated, therefore there's nothing to print.\n");

	fprintf(file, "\t.text\n");
	fprintf(file, "\t.align\t2\n");
	fprintf(file, "\t.globl\tmain\n");

	print_asm_statement(file, head);
	list_for_each_entry(curr_stmt, &head->stmt_list, stmt_list) {
		print_asm_statement(file, curr_stmt);
	}
}
