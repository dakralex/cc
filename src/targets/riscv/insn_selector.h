#ifndef _INSN_SELECTOR_H
#define _INSN_SELECTOR_H

#include "ir.h"
#include "targets/riscv/insn.h"

void emit_asm_statement(struct ccir_tuple *tuple, struct asm_statement *head);

struct asm_statement *emit_asm_from_ir(struct ccir_tuple *start);

#endif /* _INSN_SELECTOR_H */
