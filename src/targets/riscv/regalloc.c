#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "list.h"
#include "targets/riscv/insn.h"
#include "targets/riscv/regalloc.h"

unsigned int __get_asm_temp(struct asm_statement *curr_stmt)
{
	assert(curr_stmt->kind == INSN_TYPE_INSN);

	if (curr_stmt->insn->dest != NULL
		&& curr_stmt->insn->dest->kind == ASMOP_TYPE_TEMP)
		return curr_stmt->insn->dest->temp;

	if (curr_stmt->insn->source1 != NULL
		&& curr_stmt->insn->source1->kind == ASMOP_TYPE_TEMP)
		return curr_stmt->insn->source1->temp;

	if (curr_stmt->insn->source2 != NULL
		&& curr_stmt->insn->source2->kind == ASMOP_TYPE_TEMP)
		return curr_stmt->insn->source2->temp;

	return 0;
}

unsigned int __has_asm_temp(struct asm_statement *stmt, unsigned int temp)
{
	return __get_asm_temp(stmt) == temp;
}

int __replace_temp_with_register(unsigned long temp, enum register_slot reg,
				 struct asm_statement *curr_stmt)
{
	int changed;

	/* Just to make sure... */
	assert(curr_stmt->kind == INSN_TYPE_INSN);

	changed = 0;

	if (curr_stmt->insn->source1 != NULL
		&& curr_stmt->insn->source1->kind == ASMOP_TYPE_TEMP
		&& curr_stmt->insn->source1->temp == temp) {
		curr_stmt->insn->source1 = create_asm_reg_op(reg);
		changed = 1;
	}

	if (curr_stmt->insn->source2 != NULL
		&& curr_stmt->insn->source2->kind == ASMOP_TYPE_TEMP
		&& curr_stmt->insn->source2->temp == temp) {
		curr_stmt->insn->source2 = create_asm_reg_op(reg);
		changed = 1;
	}

	if (curr_stmt->insn->dest != NULL
		&& curr_stmt->insn->dest->kind == ASMOP_TYPE_TEMP
		&& curr_stmt->insn->dest->temp == temp) {
		curr_stmt->insn->dest = create_asm_reg_op(reg);
		changed = 1;
	}

	return changed;
}

/* return last changed statement index */
unsigned int __replace_temp_with_register_in_basic_block(unsigned long temp,
							 enum register_slot reg,
							 struct asm_statement *head,
							 unsigned int start_idx)
{
	struct asm_statement *curr_stmt;
	unsigned int last_changed_idx;
	unsigned int curr_idx;

	curr_idx = start_idx;
	last_changed_idx = 0;

	__replace_temp_with_register(temp, reg, head);

	list_for_each_entry(curr_stmt, &head->stmt_list, stmt_list) {
		/* Do not go over the basic block boundary */
		if (curr_stmt->kind == INSN_TYPE_LABEL)
			break;

		++curr_idx;

		if (__replace_temp_with_register(temp, reg, curr_stmt))
			last_changed_idx = curr_idx;
	}

	return last_changed_idx;
}

#define NR_REGISTERS 8

unsigned int register_available_after[] = {
	[REG_A0] = 0,
	[REG_A1] = 0,
	[REG_A2] = 0,
	[REG_A3] = 0,
	[REG_A4] = 0,
	[REG_A5] = 0,
	[REG_A6] = 0,
	[REG_A7] = 0,
};

void __adjust_available_registers(unsigned int curr_idx)
{
	int i;

	for (i = REG_A0; i < REG_A0 + NR_REGISTERS; ++i) {
		if (curr_idx > register_available_after[i])
			register_available_after[i] = 0;
	}
}

void __reset_available_registers(void)
{
	int i;

	for (i = REG_A0; i < REG_A0 + NR_REGISTERS; ++i) {
		register_available_after[i] = 0;
	}
}

enum register_slot __get_next_available_register(void)
{
	int i;

	for (i = REG_A0; i < REG_A0 + NR_REGISTERS; ++i) {
		if (register_available_after[i] == 0)
			return i;
	}

	assert(false);
}

void __take_register(enum register_slot reg, unsigned int last_changed_idx)
{
	register_available_after[reg] = last_changed_idx + 1;
}

void allocate_registers(struct asm_statement *head)
{
	unsigned int curr_temp;
	unsigned int last_changed_idx;
	unsigned int curr_idx;
	struct asm_statement *curr_stmt;
	enum register_slot reg;

	curr_idx = 0;

	list_for_each_entry(curr_stmt, &head->stmt_list, stmt_list) {
		++curr_idx;

		/* Consider each basic block a new beginning... */
		if (curr_stmt->kind == INSN_TYPE_LABEL) {
			curr_idx = 0;

			__reset_available_registers();

			continue;
		}

		while ((curr_temp = __get_asm_temp(curr_stmt))) {
			reg = __get_next_available_register();

			last_changed_idx = __replace_temp_with_register_in_basic_block(curr_temp, reg, curr_stmt, curr_idx);
			__take_register(reg, last_changed_idx);
		}

		__adjust_available_registers(curr_idx);
	}
}
