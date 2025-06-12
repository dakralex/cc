#ifndef _RISCV_STACK_H
#define _RISCV_STACK_H

#include "symtab.h"
#include "targets/riscv/insn.h"

struct asm_stack {
	unsigned long	size;
};

struct asm_stack *create_asm_stack(struct symtab *table);

void prepend_prologue(struct asm_stack *stack, struct asm_statement *head);
void place_stack_refs_in_asm_stmts(struct symtab *table,
				   struct asm_stack *stack,
				   struct asm_statement *head);
void append_epilogue(struct asm_stack *stack, struct asm_statement *head);

#endif /* _RISCV_STACK_H */
