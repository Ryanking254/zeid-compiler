# Zeid Compiler

Zeid is a small C++ compiler for the Zeid language. It compiles `.zeid` source files
to C++, then builds and runs them with `g++`.

## Prerequisites

- `g++` (C++17 support)
- `make`

## Build

From the `zeid` directory:

```bash
make
```

This compiles the lexer, parser, semantic analyzer, IR builder, optimizer, and
code generator into a single `zeid` executable.

## Run an example

```bash
./zeid examples/test.zeid
./zeid examples/demo.zeid
```

Usage:

```bash
./zeid <source.zeid> [output.cpp]
```

- `<source.zeid>` — input Zeid source file (required)
- `[output.cpp]` — optional path for generated C++ (defaults to `/tmp/zeid_out.cpp`)

The compiler:
1. Lexes the source into tokens
2. Parses tokens into an AST
3. Runs semantic analysis
4. Generates intermediate representation (IR)
5. Optimizes the IR
6. Generates C++ code
7. Compiles the C++ with `g++`
8. Runs the resulting executable

Example output for `examples/test.zeid`:

```
30
195
1
2
...
120
B
1
```

## Clean

Remove object files and the `zeid` binary:

```bash
make clean
```

## Available targets

| Target | Description |
|--------|-------------|
| `make` | Build the `zeid` compiler |
| `make run` | Build and run `examples/test.zeid` |
| `make clean` | Remove build artifacts |

## Files

- `main.cpp` — compiler entry point / pipeline driver
- `lexer.cpp/h` — lexical analysis (tokenizer)
- `parser.cpp/h` — syntax analysis (parser → AST)
- `semantic.cpp/h` — semantic analysis
- `ir.cpp/h` — intermediate representation builder
- `optimizer.cpp/h` — IR optimizer
- `codegen.cpp/h` — C++ code generation
- `ast.h` — AST node definitions
- `Makefile` — build rules
- `examples/` — sample `.zeid` programs
