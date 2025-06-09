include ../Makefile.variables

examples = test_IR_cntrl test_IR_expr factorial gcd


.PHONY: all
all: $(examples)

$(examples):
	@echo "Compile $@:"
	@echo "--- start: $@ ---"
	../src/$(EXECUTABLE) "$(basename $@).c"
	@echo "~~~ Generate AST for $@ ~~~"
	$(DOT) $(DOT_FLAGS) $(basename $@).dot -o $(basename $@).$(DOT_OUTPUT_EXT) > /dev/null 2>&1
	@echo "--- end: $@ ---"

.PHONY: clean
clean:
	rm -f $(examples) *.s *.ccir *.dot *.png *.jpg
