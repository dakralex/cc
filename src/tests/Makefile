include ../../Makefile.variables

TEST_SRC = symtab.c ../symtab.c

TEST_EXECUTABLE = cc_utests

.PHONY: test
test: LDFLAGS += -lcriterion
test: $(TEST_EXECUTABLE)
	./$(TEST_EXECUTABLE) --verbose=0

$(TEST_EXECUTABLE): $(TEST_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -I.. -o $@ $^

.PHONY: clean
clean:
	rm -f *.o $(TEST_EXECUTABLE)
