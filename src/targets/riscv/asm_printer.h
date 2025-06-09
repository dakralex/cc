#ifndef _ASM_PRINTER_H
#define _ASM_PRINTER_H

#include "targets/riscv/insn.h"

void print_asm_label(FILE *file, char *label);
void print_asm_instruction(FILE *file, struct asm_instruction *insn);

void print_asm_statement(FILE *file, struct asm_statement *stmt);

void print_asm_listing(FILE *file, struct asm_statement *head);

#endif /* _ASM_PRINTER_H */
