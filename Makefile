include Makefile.variables

.PHONY: all
all:
	$(MAKE) -C src all
	$(MAKE) -C examples all

.PHONY: test
test:
	$(MAKE) -C src test

.PHONY: clean
clean:
	$(MAKE) -C src clean
	$(MAKE) -C examples clean
