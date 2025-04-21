#include <string.h>
#include <stdio.h>
#include <criterion/criterion.h>

#include "symtab.h"

Test(symbol_table, init_zero) {
	size_t ret;
	struct symtab table;

	ret = symtab_init(&table, 0);
	if (ret != 0) {
		cr_assert_fail("Symbol table could not be initialized.");
	}

	cr_assert(table.size == 0, "Expected new symbol table to have a size of 0.");
	cr_assert(table.capacity == 1, "Expected symbol table of order 0 to have a capacity of 1.");
	cr_assert(table.size_limit > 0, "Expected symbol table of order 0 to have a non-zero size limit.");
	cr_assert(table.entries != NULL, "Expected new symbol table to have a valid entries address.");

	symtab_destroy(&table);

	cr_assert(table.entries == NULL, "Expected destroyed symbol table to have a null entries address.");
}

#define TEST_ENTRIES_SIZE	11

static char *TEST_ENTRIES[TEST_ENTRIES_SIZE] = {
	"Chidubem",
	"Aruna",
	"Takara",
	"Ming",
	"Frankie",
	"Giang",
	"Gul",
	"Jian",
	"Vanna",
	"Jantje",
	"Johnie",
};

Test(symbol_table, basic_entries) {
	size_t ret;
	size_t i = 0;
	struct symtab table;
	struct symbol *entry;
	char *identifier;

	ret = symtab_init(&table, 4);
	if (ret != 0) {
		cr_assert_fail("Symbol table could not be initialized.");
	}

	cr_assert(table.size == 0, "Expected new symbol table to have a size of 0.");
	cr_assert(table.capacity == 16, "Expected new symbol table of order 4 to have a capacity of 16.");
	cr_expect(table.size_limit >= 12, "Expected symbol table of order 4 to have a size limit of 12 or more.");

	for (i = 0; i < TEST_ENTRIES_SIZE; ++i) {
		identifier = TEST_ENTRIES[i];

		entry = symtab_get(&table, identifier);
		cr_assert(entry == NULL, "Expected to not find the not present identifier '%s'.", identifier);

		ret = symtab_put(&table, identifier);
		cr_assert(ret == 1, "Expected that new identifier '%s' is added.", identifier);
	}

	cr_assert(table.size == i, "Expected new symbol table to have size of %zu.", i);
	cr_expect(table.capacity == 16, "Expected symbol table to still have a capacity of 16.");

	for (i = 0; i < TEST_ENTRIES_SIZE; ++i) {
		identifier = TEST_ENTRIES[i];

		entry = symtab_get(&table, identifier);
		cr_assert(entry != NULL, "Expected to find the already present identifier '%s'.", identifier);
		cr_assert(strcmp(entry->identifier, identifier) == 0,
			"Expected that found entry contains the identifier '%s'.", identifier);

		ret = symtab_put(&table, identifier);
		cr_assert(ret == 0, "Expected already present identifier '%s' is not added.", identifier);
	}

	cr_assert(table.size == i, "Expected new symbol table to have size of %zu.", i);
	cr_expect(table.capacity == 16, "Expected symbol table to still have a capacity of 16.");

	symtab_destroy(&table);
}

Test(symbol_table, basic_entries_expand) {
	size_t ret;
	size_t i = 0;
	struct symtab table;
	struct symbol *entry;
	char *identifier;

	ret = symtab_init(&table, 0);
	if (ret != 0) {
		cr_assert_fail("Symbol table could not be initialized.");
	}

	cr_assert(table.size == 0, "Expected new symbol table to have a size of 0.");
	cr_assert(table.capacity == 1, "Expected new symbol table of order 0 to have a capacity of 1.");
	cr_expect(table.size_limit == 1, "Expected symbol table of order 0 to have a size limit of 1.");

	for (i = 0; i < TEST_ENTRIES_SIZE; ++i) {
		identifier = TEST_ENTRIES[i];

		entry = symtab_get(&table, identifier);
		cr_assert(entry == NULL, "Expected to not find the not present identifier '%s'.", identifier);

		ret = symtab_put(&table, identifier);
		cr_assert(ret == 1, "Expected that new identifier '%s' is added.", identifier);
	}

	cr_assert(table.size == i, "Expected new symbol table to have size of %zu.", i);
	cr_expect(table.capacity == 16, "Expected symbol table to still have a capacity of 16.");

	for (i = 0; i < TEST_ENTRIES_SIZE; ++i) {
		identifier = TEST_ENTRIES[i];

		entry = symtab_get(&table, identifier);
		cr_assert(entry != NULL, "Expected to find the already present identifier '%s'.", identifier);
		cr_assert(strcmp(entry->identifier, identifier) == 0,
			"Expected that found entry contains the identifier '%s'.", identifier);
	}

	symtab_destroy(&table);
}
