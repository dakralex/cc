#ifndef _RISCV_INSN_H
#define _RISCV_INSN_H

#include "list_types.h"
#include "targets/riscv/regs.h"

enum asm_instruction_format {
	INSN_FORMAT_R,		/* <insn> <rd>, <rs1>, <rs2> */
	INSN_FORMAT_I,		/* <insn> <rd>, <rs1>, <imm> */
	INSN_FORMAT_S,		/* <insn> <rs1>, <imm>(<rd>) */
	INSN_FORMAT_B,		/* <insn> <rs1>, <rs2>, <imm> */
	INSN_FORMAT_U,		/* <insn> <rd>, <imm> */
	INSN_FORMAT_J,		/* <insn> <rd>, <imm> */

	INSN_FORMAT_P_NOARGS,	/* <insn> */
	INSN_FORMAT_P_SYM,	/* <insn> <symbol> */
	INSN_FORMAT_P_RDIMM,	/* <insn> <rd>, <imm> */
	INSN_FORMAT_P_RDSYM,	/* <insn> <rd>, <symbol> */
	INSN_FORMAT_P_RDSYMRT,	/* <insn> <rd>, <symbol>, <rt> */
};

enum asm_instruction_opcode {
	/* INSN_FORMAT_R */
	INSN_ADD,		/* rd = rs1 + rs2 */
	INSN_AND,		/* rd = rs1 & rs2 */
	INSN_OR,		/* rd = rs1 | rs2 */
	INSN_SLL,		/* rd = rs1 << rs2 */
	INSN_SLT,		/* rd = (rs1 < rs2) ? 1 : 0 */
	INSN_SLTU,		/* rd = (rs1 < rs2) ? 1 : 0 (+ zero extension) */
	INSN_SRA,		/* rd = rs1 >> rs2 (+ sign extension) */
	INSN_SRL,		/* rd = rs1 >> rs2 */
	INSN_SUB,		/* rd = rs1 - rs2 */
	INSN_XOR,		/* rd = rs1 ^ rs2 */

	/* INSN_FORMAT_R + M extension */
	INSN_DIV,		/* rd = rs1 / rs2 */
	INSN_DIVU,		/* rd = rs1 / rs2 */
	INSN_MUL,		/* rd = (rs1 * rs2)[31:0] */
	INSN_MULH,		/* rd = (rs1 * rs2)[63:32] */
	INSN_MULSU,		/* rd = (rs1 * rs2)[63:32] */
	INSN_MULU,		/* rd = (rs1 * rs2)[63:32] */
	INSN_REM,		/* rd = rs1 % rs2 */
	INSN_REMU,		/* rd = rs1 % rs2 */

	/* INSN_FORMAT_I */
	INSN_ADDI,		/* rd = rs1 + imm */
	INSN_ANDI,		/* rd = rs1 & imm */
	INSN_JALR,		/* rd = PC+4; PC = rs1 + imm */
	INSN_LB,		/* rd = M[rs1+imm][0:7] */
	INSN_LBU,		/* rd = M[rs1+imm][0:7] (+ zero extension) */
	INSN_LH,		/* rd = M[rs1+imm][0:15] */
	INSN_LHU,		/* rd = M[rs1+imm][0:15] (+ zero extension) */
	INSN_LW,		/* rd = M[rs1+imm][0:31] */
	INSN_ORI,		/* rd = rs1 | imm */
	INSN_SLLI,		/* rd = rs1 << imm[0:4] */
	INSN_SLTI,		/* rd = (rs1 < imm) ? 1 : 0 */
	INSN_SLTIU,		/* rd = (rs1 < imm) ? 1 : 0 (+ zero extension) */
	INSN_SRAI,		/* rd = rs1 >> imm[0:4] (+ sign extension) */
	INSN_SRLI,		/* rd = rs1 >> imm[0:4] */
	INSN_XORI,		/* rd = rs1 ^ imm */

	/* INSN_FORMAT_S */
	INSN_SB,		/* M[rs1+imm][0:7] = rs2[0:7] */
	INSN_SH,		/* M[rs1+imm][0:15] = rs2[0:15] */
	INSN_SW,		/* M[rs1+imm][0:31] = rs2[0:31] */

	/* INSN_FORMAT_B */
	INSN_BEQ,		/* if (rs1 == rs2) PC += imm */
	INSN_BGE,		/* if (rs2 >= rs2) PC += imm */
	INSN_BGEU,		/* if (rs1 >= rs2) PC += imm (+ zero extension) */
	INSN_BLT,		/* if (rs1 <  rs2) PC += imm */
	INSN_BLTU,		/* if (rs1 <  rs2) PC += imm (+ zero extension) */
	INSN_BNE,		/* if (rs1 != rs2) PC += imm */

	/* INSN_FORMAT_U */
	INSN_AUIPC,		/* rd = PC + (imm << 12) */
	INSN_LUI,		/* rd = imm << 12 */

	/* INSN_FORMAT_J */
	INSN_JAL,		/* rd = PC+4; PC += imm */

	/* INSN_FORMAT_P_NOARGS */
	INSN_EBREAK,		/* transfer control to debugging environment */
	INSN_ECALL,		/* transfer control to execution environment */
	INSN_NOP,		/* no operation */
	INSN_RET,		/* return from subroutine */

	/* INSN_FORMAT_P_SYM */
	INSN_J_SYM,		/* rd = PC+4; PC = &symbol */

	/* INSN_FORMAT_P_RDIMM */
	INSN_LI,

	/* INSN_FORMAT_P_RDSYM */
	INSN_LA,
	INSN_LB_SYM,
	INSN_LH_SYM,
	INSN_MV,

	/* INSN_FORMAT_P_RDSYMRT */
	INSN_SB_SYM,
	INSN_SH_SYM,
};

enum asm_operator_type {
	ASMOP_TYPE_SYMBOL,
	ASMOP_TYPE_LABEL,
	ASMOP_TYPE_TEMP, /* unallocated temporary */
	ASMOP_TYPE_REG, /* allocated register */
};

struct asm_operator {
	enum asm_operator_type		kind;
	union {
		char			*name;
		unsigned long		temp;
		enum register_slot	reg;
	};
};

struct asm_operator *create_asm_symbol_op(char *name);
struct asm_operator *create_asm_label_op(char *name);
struct asm_operator *create_asm_temp_op(unsigned long temp);
struct asm_operator *create_asm_reg_op(enum register_slot reg);

struct asm_instruction {
	enum asm_instruction_format	format;
	enum asm_instruction_opcode	opcode;
	struct asm_operator		*dest;
	struct asm_operator		*source1;
	struct asm_operator		*source2;
	long long			immediate;
};

enum asm_statement_type {
	INSN_TYPE_LABEL,
	INSN_TYPE_INSN,
};

struct asm_statement {
	enum asm_statement_type		kind;
	union {
		char			*label;
		struct asm_instruction	*insn;
	};
	struct list_head		stmt_list;
};

struct asm_statement *prepend_asm_stmt(struct asm_statement *stmt,
				       struct asm_statement *head);
struct asm_statement *append_asm_stmt(struct asm_statement *stmt,
				      struct asm_statement *head);

struct asm_statement *create_asm_instruction(enum asm_instruction_opcode opcode,
					     struct asm_operator *dest,
					     struct asm_operator *source1,
					     struct asm_operator *source2,
					     long long immediate);

struct asm_statement *create_asm_label(char *label);

#endif /* _RISCV_INSN_H */
