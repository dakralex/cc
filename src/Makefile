include ../Makefile.variables

SRC = ast.c ast_printer.c symtab.c scanner.c parser.tab.c \
      ir.c ir_generator.c ir_printer.c \
      targets/riscv/insn.c \
      targets/riscv/insn_selector.c \
      targets/riscv/asm_printer.c \
      targets/riscv/regalloc.c \
      targets/riscv/stack.c

.PHONY: all
all: $(EXECUTABLE)

.PHONY: debug
debug: FLEX_FLAGS += $(FLEX_DBG_FLAGS)
debug: BISON_FLAGS += $(BISON_DBG_FLAGS)
debug: $(DBG_EXECUTABLE)

$(EXECUTABLE): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -I. -o $@ $^

$(DBG_EXECUTABLE): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(CDBGFLAGS) -I. -o $@ $^

scanner.c: scanner.l parser.tab.c
	$(FLEX) $(FLEX_FLAGS) -o $@ $<

parser.tab.c: parser.y
	$(BISON) $(BISON_FLAGS) parser.y

.PHONY: test
test:
	$(MAKE) -C tests test

.PHONY: clean
clean:
	$(MAKE) -C tests clean
	rm -f *.o
	rm -f $(EXECUTABLE) $(DBG_EXECUTABLE)
	rm -f parser.output parser.tab.c parser.tab.h scanner.c
