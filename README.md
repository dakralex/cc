# cc

This is the C99 compiler from Daniel Kral <a11908284@unet.univie.ac.at> for the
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

## Compiling and running programs

To compile programs, you need to have the the cross-compiling toolchain for
`riscv64-linux-gnu` installed with at least `riscv64-linux-gnu-as`,
`riscv64-linux-gnu-ld`, and the libraries of `riscv64-linux-gnu-gcc` and the
glibc and/or C runtime. For most distributions that should be in a package like
`riscv64-linux-gnu-binutils`, `riscv64-linux-gnu-gcc`, and
`riscv64-linux-gnu-glibc`.

To run the compiled programs on another architecture than RV32IM itself, the
program can be run inside a Linux RV32IM* virtual machine or with the QEMU user
mode emulation. The programs need to be statically linked for the latter, so
make sure that you link programs statically like the example programs.

To run the program, e.g., the example program `./examples/factorial`, run:

```
$ qemu-riscv64-static ./examples/factorial
```

Since there is no support for function calls implemented as of now, the only way
to verify correct execution is to look at the return value. Luckily, QEMU
provides us with that, and it can be retrieved easily in most shells with
`echo $?` after executing the above command.
