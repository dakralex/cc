#ifndef _REGALLOC_H
#define _REGALLOC_H

#include "targets/riscv/regs.h"

void allocate_registers(struct asm_statement *head);

#endif /* _REGALLOC_H */
