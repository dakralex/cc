#ifndef _RISCV_REGS_H
#define _RISCV_REGS_H

enum register_slot {
	REG_X0 = 0,		REG_ZERO = 0,
	REG_X1 = 1,		REG_RA = 1,
	REG_X2 = 2,		REG_SP = 2,
	REG_X3 = 3,		REG_GP = 3,
	REG_X4 = 4,		REG_TP = 4,
	REG_X5 = 5,		REG_T0 = 5,
	REG_X6 = 6,		REG_T1 = 6,
	REG_X7 = 7,		REG_T2 = 7,
	REG_X8 = 8,		REG_S0 = 8,
	REG_X9 = 9,		REG_S1 = 9,
	REG_X10 = 10,		REG_A0 = 10,
	REG_X11 = 11,		REG_A1 = 11,
	REG_X12 = 12,		REG_A2 = 12,
	REG_X13 = 13,		REG_A3 = 13,
	REG_X14 = 14,		REG_A4 = 14,
	REG_X15 = 15,		REG_A5 = 15,
	REG_X16 = 16,		REG_A6 = 16,
	REG_X17 = 17,		REG_A7 = 17,
	REG_X18 = 18,		REG_S2 = 18,
	REG_X19 = 19,		REG_S3 = 19,
	REG_X20 = 20,		REG_S4 = 20,
	REG_X21 = 21,		REG_S5 = 21,
	REG_X22 = 22,		REG_S6 = 22,
	REG_X23 = 23,		REG_S7 = 23,
	REG_X24 = 24,		REG_S8 = 24,
	REG_X25 = 25,		REG_S9 = 25,
	REG_X26 = 26,		REG_S10 = 26,
	REG_X27 = 27,		REG_S11 = 27,
	REG_X28 = 28,		REG_T3 = 28,
	REG_X29 = 29,		REG_T4 = 29,
	REG_X30 = 30,		REG_T5 = 30,
	REG_X31 = 31,		REG_T6 = 31,
};

#endif /* _RISCV_REGS_H */
