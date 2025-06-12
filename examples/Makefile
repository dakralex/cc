include ../Makefile.variables

examples = test_IR_cntrl test_IR_expr factorial


.PHONY: all
all: $(examples)

$(examples):
	@echo "Compile $@:"
	@echo "--- start: $@ ---"
	../src/$(EXECUTABLE) "$(basename $@).c"
	$(RISCV_AS) $(basename $@).s -o $(basename $@).o
	$(RISCV_LD) $(RISCV_LD_FLAGS) -o $(basename $@) $(RISCV_LD_FILES) $(RISCV_LD_LIBPATHS) $(basename $@).o $(RISCV_LD_LIBINCS)
	@echo "~~~ Generate AST for $@ ~~~"
	$(DOT) $(DOT_FLAGS) $(basename $@).dot -o $(basename $@).$(DOT_OUTPUT_EXT) > /dev/null 2>&1
	@echo "--- end: $@ ---"

.PHONY: clean
clean:
	rm -f $(examples) *.o *.s *.ccir *.dot *.png *.jpg
