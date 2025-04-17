include Makefile.variables

.PHONY: all
all:
	$(MAKE) -C src all

.PHONY: clean
clean:
	$(MAKE) -C src clean
