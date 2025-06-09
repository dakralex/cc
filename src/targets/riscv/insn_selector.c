#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "regs.h"
#include "insn_selector.h"
#include "list.h"

void emit_asm_statement(struct ccir_tuple *tuple, struct asm_statement *head)
{
	switch (tuple->kind) {
		case CCIR_NOP:
			break;
		case CCIR_ASSIGN:
			/* TODO Handle assignment tuples */
			break;
		case CCIR_LABEL:
			/* TODO Handle label tuples */
			break;
		case CCIR_GOTO:
			/* TODO Handle goto tuples */
			break;
		case CCIR_BRANCH:
			/* TODO Handle branch tuples */
			break;
		case CCIR_RETURN:
			/* TODO Handle return tuples */
			break;
		default:
			assert(false);
	}
}

struct asm_statement *emit_asm_from_ir(struct ccir_tuple *start)
{
	struct asm_statement *head;
	struct ccir_tuple *curr_tuple;

	if (list_empty(&start->tuple_list)) {
		printf("No CCIR generated, therefore there's no ASM to generate.\n");
		return NULL;
	}

	head = create_asm_label("main");

	list_for_each_entry(curr_tuple, &start->tuple_list, tuple_list) {
		emit_asm_statement(curr_tuple, head);
	}

	return head;
}
