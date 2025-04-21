#ifndef _SYMTAB_H
#define _SYMTAB_H

struct symbol {
	char *identifier;
};

struct symtab {
	size_t		size;
	size_t		capacity;
	size_t		size_limit;
	struct symbol	*entries;
};

int symtab_init(struct symtab *table, size_t order);

void symtab_destroy(struct symtab *table);

struct symbol *symtab_get(const struct symtab *table, const char *identifier);

int symtab_put(struct symtab *table, char *identifier);

void __symtab_dump(struct symtab *table);

#endif /* _SYMTAB_H */
