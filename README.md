# cc

This is the C99 parser from Daniel Kral <a11908284@unet.univie.ac.at> for the
university lecture "Program Optimisations and Runtime Systems".

## Building

The program is built by running `make` or `make all`. The executable `cc` is
then placed inside the `src/` directory. The default make target automatically
parses the example programs.

## Parse example programs

There are a few example programs in the `examples/` directory, which can
automatically be parsed and emit AST dumps by running `make all`. The `*.dot`
and `*.png` files will then be placed in `examples/` next to the source files.

## Running unit tests

I implemented some unit tests for the symbol table to make sure that everything
works correctly there since it's a quadratic probing hash table implementation.
It can be run with `make test`, but it needs the criterion library to be
installed on the system.
