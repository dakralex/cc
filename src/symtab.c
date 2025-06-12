#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symtab.h"
#include "ast.h"

static inline size_t __symtab_get_size_limit(struct symtab *table)
{
	return table->capacity * 0.75 + 0.5;
}

static inline bool __symtab_is_present(const struct symtab *table, size_t index)
{
	return table->entries[index].identifier != NULL;
}

static inline bool __symtab_is_equal(const struct symtab *table, size_t index, const char *identifier)
{
	const char *entry_identifier = table->entries[index].identifier;

	return __symtab_is_present(table, index) && strcmp(entry_identifier, identifier) == 0;
}

static inline void __symtab_put_at(struct symtab *table, size_t index, char *identifier)
{
	table->entries[index].identifier = identifier;
}

int symtab_init(struct symtab *table, size_t order)
{
	size_t capacity = 1 << order;

	memset(table, 0, sizeof(struct symtab));

	table->entries = (struct symbol *) calloc(capacity, sizeof(struct symbol));
	if (table->entries == NULL) {
		return -1;
	}

	table->capacity = capacity;
	table->size_limit = __symtab_get_size_limit(table);

	return 0;
}

void symtab_destroy(struct symtab *table)
{
	free(table->entries);
	table->entries = NULL;
}

size_t __symtab_djb2_hash(const char *str)
{
	int c;
	size_t hash = 5381;

	while ((c = *str++))
		hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

	return hash;
}

size_t __symtab_get_index(const struct symtab *table, const char *identifier)
{
	size_t key, last, i, step = 0;

	assert(table->entries != NULL);

	key = __symtab_djb2_hash(identifier);
	i = key & (table->capacity - 1);
	last = i;

	while (__symtab_is_present(table, i) && !__symtab_is_equal(table, i, identifier)) {
		i = (i + (++step)) & (table->capacity - 1);

		if (i == last)
			break;
	}

	return i;
}

static inline void __symtab_exchange(struct symtab *table, size_t index, char *identifier)
{
	char *prev_identifier = table->entries[index].identifier;

	__symtab_put_at(table, index, identifier);

	identifier = prev_identifier;
}

size_t __symtab_expand(struct symtab *table)
{
	struct symbol *new_entries;
	size_t old_capacity = table->capacity;
	size_t new_capacity = old_capacity << 1;
	size_t i;
	struct symbol *curr_entry;
	char *curr_identifier;
	size_t new_index;

	new_entries = (struct symbol *) realloc(table->entries, new_capacity * sizeof(struct symbol));
	if (new_entries == NULL)
		return 0;

	table->entries = new_entries;
	table->capacity = new_capacity;
	table->size_limit = __symtab_get_size_limit(table);
	memset(table->entries + old_capacity, 0, old_capacity * sizeof(struct symbol));

	for (i = 0; i < old_capacity; ++i) {
		if (__symtab_is_present(table, i)) {
			curr_entry = &table->entries[i];
			curr_identifier = curr_entry->identifier;
			curr_entry->identifier = NULL;

			do {
				new_index = __symtab_get_index(table, curr_identifier);

				if (new_index < old_capacity
				    && __symtab_is_present(table, new_index)) {
					__symtab_exchange(table, new_index, curr_identifier);

					curr_entry = &table->entries[new_index];
				} else {
					__symtab_put_at(table, new_index, curr_identifier);
					break;
				}
			} while(true);
		}
	}

	return 1;
}

struct symbol *symtab_get(const struct symtab *table, const char *identifier)
{
	int index = __symtab_get_index(table, identifier);

	if (!__symtab_is_equal(table, index, identifier))
		return NULL;

	return table->entries + index;
}

int symtab_put(struct symtab *table, char *identifier)
{
	int index;

	if (table->size >= table->size_limit)
		__symtab_expand(table);

	index = __symtab_get_index(table, identifier);

	if (__symtab_is_equal(table, index, identifier))
		return 0;

	__symtab_put_at(table, index, identifier);
	++table->size;

	return 1;
}

int symtab_tput(struct symtab *table, char *identifier, struct ast_declaration *decl)
{
	struct symbol *symbol;

	if (!symtab_put(table, identifier))
		return 0;

	symbol = symtab_get(table, identifier);

	symbol->decl = decl;

	return 1;
}

char *get_ctype_signedness(struct ast_type *type)
{
	if (type->f_unsigned)
		return "unsigned ";
	else
		return "";
}

char *get_ctype_name(struct ast_type *type)
{
	switch (type->ctype) {
		case AST_CTYPE_CHAR:
			return "char";
		case AST_CTYPE_SHORT_INT:
			return "short";
		case AST_CTYPE_INT:
			return "int";
		case AST_CTYPE_LONG_INT:
			return "long";
		case AST_CTYPE_LONG_LONG_INT:
			return "long long";
		case AST_CTYPE_FLOAT:
			return "float";
		case AST_CTYPE_DOUBLE:
			return "double";
		case AST_CTYPE_LONG_DOUBLE:
			return "long double";
		case AST_CTYPE_BOOL:
			return "_Bool";
		case AST_CTYPE_FLOAT_COMPLEX:
			return "float _Complex";
		case AST_CTYPE_DOUBLE_COMPLEX:
			return "double _Complex";
		case AST_CTYPE_LONG_DOUBLE_COMPLEX:
			return "long double _Complex";
		case AST_CTYPE_UNKNOWN:
		default:
			return "unknown";
	}
}

void __symtab_dump(struct symtab *table)
{
	size_t i;
	struct ast_declaration *curr_decl;

	printf("symtab %p {\n\t.size = %zu,\n\t.capacity = %zu,\n\t.size_limit = %zu,\n",
		(void *) table,
		table->size,
		table->capacity,
		table->size_limit);

	printf("\t.entries = {\n");

	for (i = 0; i < table->capacity; ++i) {
		printf("\t\t[%zu] = { .identifier = \"%s\" }\n", i, table->entries[i].identifier);
		curr_decl = table->entries[i].decl;
		if (curr_decl != NULL) {
			printf("\t\t\t +- decl { .used = \"%d\", .type = \"%s%s\" }\n",
				curr_decl->f_used,
				get_ctype_signedness(curr_decl->type),
				get_ctype_name(curr_decl->type));
		}
	}

	printf("\t}\n}\n");
}
