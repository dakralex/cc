#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#include "ast.h"
#include "list.h"
#include "targets/riscv/stack.h"

struct asm_stack *create_asm_stack(struct symtab *table)
{
	struct symbol *curr_symbol;
	size_t i;
	unsigned long size;
	struct asm_stack *result;

	result = (struct asm_stack *) calloc(1, sizeof(struct asm_stack));

	/* TODO Also store arguments into stack */
	/* TODO Also store caller/callee-save registers into stack */

	size = 0;

	/* Always allocate the return address and frame pointer in s0 */
	size += 8;

	/* TODO Introduce a symtab helper to iterate over entries */
	for (i = 0; i < table->capacity; ++i) {
		curr_symbol = &table->entries[i];

		/* Skip empty entries */
		if (curr_symbol->identifier == NULL)
			continue;

		/* Skip unused entries */
		if (curr_symbol->decl == NULL || !curr_symbol->decl->f_used)
			continue;

		curr_symbol->stack_offset = size;

		/* Allocate 4 bytes */
		/* TODO Check types when allocating local variables on stack */
		size += 4;
	}

	/* Align stack size to 16-byte boundary */
	result->size = (size + (16 - 1)) & -16;

	return result;
}

void __append_stack_allocate_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_SP);
	source1 = dest;
	immediate = - stack->size;

	append_asm_stmt(create_asm_instruction(INSN_ADDI, dest, source1, NULL, immediate), head);
}

void __append_return_address_save_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_SP);
	source1 = create_asm_reg_op(REG_RA);
	immediate = stack->size - 4;

	append_asm_stmt(create_asm_instruction(INSN_SW, dest, source1, NULL, immediate), head);
}

void __append_frame_pointer_save_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_SP);
	source1 = create_asm_reg_op(REG_S0);
	immediate = stack->size - 8;

	append_asm_stmt(create_asm_instruction(INSN_SW, dest, source1, NULL, immediate), head);
}

void __append_frame_pointer_setup_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_S0);
	source1 = create_asm_reg_op(REG_SP);
	immediate = stack->size;

	append_asm_stmt(create_asm_instruction(INSN_ADDI, dest, source1, NULL, immediate), head);
}

void prepend_prologue(struct asm_stack *stack, struct asm_statement *head)
{
	__append_frame_pointer_setup_stmt(stack, head);
	__append_frame_pointer_save_stmt(stack, head);
	__append_return_address_save_stmt(stack, head);
	__append_stack_allocate_stmt(stack, head);
}

void __place_stack_refs_in_asm_stmt(struct symtab *table, struct asm_stack *stack,
				    struct asm_statement *stmt)
{
	struct symbol *symbol;

	/* Only asm instructions can hold symbols */
	if (stmt->kind != INSN_TYPE_INSN)
		return;

	switch (stmt->insn->opcode) {
		case INSN_LB:
		case INSN_LBU:
		case INSN_LH:
		case INSN_LHU:
		case INSN_LW:
			if (stmt->insn->source1->kind != ASMOP_TYPE_SYMBOL)
				return;

			symbol = symtab_get(table, stmt->insn->source1->name);

			stmt->insn->source1 = create_asm_reg_op(REG_S0);
			stmt->insn->immediate = symbol->stack_offset - stack->size;
			break;
		case INSN_SB:
		case INSN_SH:
		case INSN_SW:
			if (stmt->insn->dest->kind != ASMOP_TYPE_SYMBOL)
				return;

			symbol = symtab_get(table, stmt->insn->dest->name);

			stmt->insn->dest = create_asm_reg_op(REG_S0);
			stmt->insn->immediate = symbol->stack_offset - stack->size;
			break;
	}
}

void place_stack_refs_in_asm_stmts(struct symtab *table,
				   struct asm_stack *stack,
				   struct asm_statement *head)
{
	struct asm_statement *curr_stmt;

	list_for_each_entry(curr_stmt, &head->stmt_list, stmt_list) {
		__place_stack_refs_in_asm_stmt(table, stack, curr_stmt);
	}
}

void __append_return_address_restore_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_RA);
	source1 = create_asm_reg_op(REG_SP);
	immediate = stack->size - 4;

	prepend_asm_stmt(create_asm_instruction(INSN_LW, dest, source1, NULL, immediate), head);
}

void __append_frame_pointer_restore_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_S0);
	source1 = create_asm_reg_op(REG_SP);
	immediate = stack->size - 8;

	prepend_asm_stmt(create_asm_instruction(INSN_LW, dest, source1, NULL, immediate), head);
}

void __append_stack_pointer_restore_stmt(struct asm_stack *stack, struct asm_statement *head)
{
	long long immediate;
	struct asm_operator *source1;
	struct asm_operator *dest;

	dest = create_asm_reg_op(REG_SP);
	source1 = dest;
	immediate = stack->size;

	prepend_asm_stmt(create_asm_instruction(INSN_ADDI, dest, source1, NULL, immediate), head);
}

void append_epilogue(struct asm_stack *stack, struct asm_statement *head)
{
	struct asm_statement *ret_stmt;

	list_for_each_entry_reverse(ret_stmt, &head->stmt_list, stmt_list) {
		if (ret_stmt->kind == INSN_TYPE_INSN
			&& ret_stmt->insn->opcode == INSN_RET)
			break;
	}

	__append_return_address_restore_stmt(stack, ret_stmt);
	__append_frame_pointer_restore_stmt(stack, ret_stmt);
	__append_stack_pointer_restore_stmt(stack, ret_stmt);
}
