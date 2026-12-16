# Zeid Compiler — Presentation Guide

Zeid is a small **6-stage compiler** written in C++17. It compiles `.zeid` source
files to C++, then builds and runs them with `g++`. This README walks your group
through building, running, and demonstrating every compiler stage for the
lecturer presentation.

---

## 0. Prerequisites

- `g++` (C++17)
- `make`

Check availability:

```bash
g++ --version
make --version
```

---

## 1. Build the Compiler

From the `zeid` project root:

```bash
make
```

This compiles all source files into object files and links them into a single
`zeid` executable.

| Target | Purpose |
|--------|---------|
| `make` (or `make all`) | Build the `zeid` compiler |
| `make run` | Build and run `examples/test.zeid` |
| `make clean` | Remove object files and the `zeid` binary |

Expected build output:

```
g++ -std=c++17 -O2 -Wall -I. -c main.cpp -o main.o
...
g++ -std=c++17 -O2 -Wall -I. -o zeid main.o lexer.o ... codegen.o
```

---

## 2. Run an Example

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

The compiler runs **all six stages**, printing a banner and diagnostics for each
one on `stderr`. The final program output appears on `stdout`.

---

## 3. The Six Compiler Stages (What to Show the Lecturer)

The pipeline is driven in `main.cpp`. Each stage prints its own section header.

### Stage 1 — Lexical Analysis (`lexer.cpp`)

**What it does:** Reads the raw source text and breaks it into tokens (keywords,
identifiers, literals, operators, punctuation). Also handles `//` line comments
and `""` / `''` strings.

**What to say:**
> "Stage 1 is the lexer. It reads the raw `.zeid` source file character by
> character and groups them into tokens — things like `var`, identifiers, numbers,
> strings, and operators. Each token carries its type, the actual text, and the
> line/column where it appeared so we can report useful errors later. Notice how
> `//` comments are skipped and strings like `"Sum of 1..10 is "` become a single
> STRING token instead of being split apart."

**What to demo:**
- Run `./zeid examples/test.zeid`
- Look at the `=== STAGE 1: LEXICAL ANALYSIS ===` section
- Show the token list: each line prints `[line:col] TYPE "lexeme"`

**To force a visible error:** Use an illegal character (e.g. `@`) in a `.zeid`
file — the lexer throws `unexpected character`.

---

### Stage 2 — Syntax Analysis / Parser (`parser.cpp`)

**What it does:** Consumes the token stream and builds an Abstract Syntax Tree
(AST). Handles `var` declarations, `print`, `if`/`else if`/`else`, `while`,
blocks `{}`, assignments, and expressions with precedence (binary ops, unary,
parentheses).

**What to say:**
> "Stage 2 is the parser. It takes the flat stream of tokens from Stage 1 and
> checks that they follow the grammar of the Zeid language — for example, that a
> `while` is followed by `( condition ) { body }`, and that expressions respect
> operator precedence (multiplication before addition, etc.). If the tokens don't
> match the grammar, it throws a parse error. On success it produces an AST: a
> tree where each node is a statement or expression. The indented dump you see
> shows that hierarchy — a `Program` contains statements, a `WhileStmt` contains
> a condition and a body, a `BinOp` has left and right operands, and so on."

**What to demo:**
- Look at the `=== STAGE 2: SYNTAX ANALYSIS (PARSER) ===` section
- It prints the statement count and dumps the full AST with indentation,
  showing node kinds (VarDecl, Assign, IfStmt, WhileStmt, PrintStmt, BinOp,
  Literal, Var, etc.) and their children.

**To force a visible error:** Remove a semicolon or a closing brace — the
parser throws `Parse error: expected ...`.

---

### Stage 3 — Semantic Analysis (`semantic.cpp`)

**What it does:** Walks the AST and tracks symbols in a symbol table. Checks
that variables are declared before use and initialized before being read.

**What to say:**
> "Stage 3 is the semantic analyzer. Unlike the parser, which only checks syntax,
> this stage checks meaning. It walks the AST and maintains a symbol table with
> scopes. For every variable use, it verifies that the variable was declared and
> that it has been initialized before being read. If you try to `print` a variable
> that was never `var`-declared, or read one before assigning to it, Stage 3
> catches it and stops compilation with a clear error. On valid programs it
> reports `Semantic analysis: PASSED`."

**What to demo:**
- Look at the `=== STAGE 3: SEMANTIC ANALYSIS ===` section
- On success it prints `Semantic analysis: PASSED`

**To force a visible error:** Reference an undeclared variable (e.g. `print z;`
without `var z = ...`) — the analyzer throws an error and the compiler exits.

---

### Stage 4 — Intermediate Representation (`ir.cpp`)

**What it does:** Walks the AST and emits a flat list of three-address-style
instructions (`Instr { op, arg1, arg2, result }`) using opcodes such as
`LOAD, STORE, ADD, SUB, MUL, EQ, LT, PRINT, JMP, JMPF, LABEL, HALT`.

**What to say:**
> "Stage 4 is the IR builder. It walks the AST and lowers it into a flat,
> linear intermediate representation — basically three-address code. Each
> instruction has an opcode (like ADD, LOAD, JMPF for conditional jumps) and up
> to three operands. This IR is a middle ground: it's simpler than the AST but
> still independent of any target language, which makes optimization and code
> generation easier. You'll see instructions like loading a constant into a temp,
> storing a temp into a variable, and emitting jump labels for loops and ifs."

**What to demo:**
- Look at the `=== STAGE 4: INTERMEDIATE REPRESENTATION ===` section
- Prints `RAW IR instrs: N` and the first several instructions with their
  opcodes and operands.

---

### Stage 5 — Optimization (`optimizer.cpp`)

**What it does:** Runs optimization passes over the raw IR.

**What to say:**
> "Stage 5 is the optimizer. It takes the raw IR from Stage 4 and applies
> optimization passes to improve it — for example, removing redundant or dead
> instructions and simplifying the instruction stream. The goal is to produce a
> smaller, faster equivalent program before we generate target code. You can see
> it working by comparing the `RAW IR instrs` count from Stage 4 against the
> `OPTIMIZED IR instrs` count here. If they're equal on small examples, that's
> fine — it means there was nothing redundant to remove in that particular
> program."

**What to demo:**
- Look at the `=== STAGE 5: CODE OPTIMIZATION ===` section
- Prints `OPTIMIZED IR instrs: N`
- Compare raw vs. optimized instruction counts to show the optimizer in action.

---

### Stage 6 — Code Generation (`codegen.cpp`)

**What it does:** Translates the optimized IR into a C++ source file.

**What to say:**
> "Stage 6 is the code generator. It walks the optimized IR and emits a C++
> source file (`/tmp/zeid_out.cpp` by default). Each IR instruction becomes one
> or more lines of C++ — variables become C++ variables, loads/stores become
> assignments, jumps become `goto` or loop constructs, and `PRINT` becomes
> `std::cout`. The compiler then invokes `g++` to compile that generated C++
> into a native executable and runs it. This is why Zeid can run real programs:
> it leverages a mature C++ backend for the final machine code."

**What to demo:**
- Look at the `=== STAGE 6: CODE GENERATION ===` section
- Prints `Generated C++ code to /tmp/zeid_out.cpp` and the line count
- Open the generated file during the presentation:

```bash
cat /tmp/zeid_out.cpp
```

- The compiler then runs `g++ -std=c++17 -O2 -o /tmp/zeid_out /tmp/zeid_out.cpp`
  and executes the resulting binary, printing the program's output.

---

## 4. Example Programs

### `examples/test.zeid`
Variables, arithmetic, a counting `while` loop, a factorial `while` loop, and an
`if`/`else if`/`else` grade checker. Outputs numbers 1–100, `120`, `B`, `1`.

### `examples/demo.zeid`
Summation loop (`1..10 = 55`), grade logic (`Grade: B`), and a boolean
expression (`true && (5 > 3)` → `1`).

---

## 5. Suggested Presentation Script

**1. Build (30 seconds)**
Run `make` and show it compiles all source files into `zeid`.
> "We built the compiler from source. It's one executable that contains all six stages."

**2. Stage 1 — Lexer (1–2 minutes)**
Run `./zeid examples/test.zeid`. Point to the token dump under
`=== STAGE 1: LEXICAL ANALYSIS ===`.
> "First, the lexer turns raw text into tokens. Each line shows line:column,
> the token type, and the lexeme. Comments are skipped; strings and operators
> are recognized as single tokens."

**3. Stage 2 — Parser (1–2 minutes)**
Still on the same run, scroll up to `=== STAGE 2: SYNTAX ANALYSIS (PARSER) ===`.
Point to the statement count and the indented AST.
> "Next, the parser checks the grammar and builds an AST. You can see the tree
> structure — Program holds statements, loops hold conditions and bodies, binary
> ops hold left and right children. Missing a semicolon or brace here would throw
> a parse error."

**4. Stage 3 — Semantic Analysis (1 minute)**
Point to `=== STAGE 3: SEMANTIC ANALYSIS ===` and the `PASSED` line.
> "The semantic analyzer checks meaning, not just syntax. It maintains a symbol
> table and ensures every variable is declared before use and initialized before
> it's read. On valid code it prints PASSED."

**Optional error demo (1 minute):**
Edit `examples/test.zeid`, add `print oops;` (undeclared variable), run again,
and show `Semantic analysis FAILED`. Then revert the file.

**5. Stage 4 — IR Generation (1–2 minutes)**
Point to `=== STAGE 4: INTERMEDIATE REPRESENTATION ===`.
> "The IR builder lowers the AST into flat three-address instructions — LOAD,
> STORE, ADD, JMPF, etc. Each instruction has opcodes and operands. This is our
> language-independent middle layer."

**6. Stage 5 — Optimization (1 minute)**
Point to `=== STAGE 5: CODE OPTIMIZATION ===`.
> "The optimizer runs passes over the raw IR to remove redundancy. Compare the
> RAW count from Stage 4 with the OPTIMIZED count here."

**7. Stage 6 — Code Generation (2–3 minutes)**
Point to `=== STAGE 6: CODE GENERATION ===`, then run:
```bash
cat /tmp/zeid_out.cpp
```
> "The code generator translates optimized IR into C++. Each IR instruction
> becomes C++ — assignments, loops, cout statements. We then compile that C++
> with g++ and run the resulting binary."

Show the program output (e.g. numbers 1–100, `120`, `B`, `1` for `test.zeid`).

**8. Wrap up**
Run `make clean` if you want to show a clean state.

---

## 6. Project Files

| File | Role |
|------|------|
| `main.cpp` | Compiler entry point; runs all 6 stages |
| `lexer.h / lexer.cpp` | Stage 1: tokenizer |
| `parser.h / parser.cpp` | Stage 2: parser → AST |
| `semantic.h / semantic.cpp` | Stage 3: type/symbol checking |
| `ir.h / ir.cpp` | Stage 4: IR builder |
| `optimizer.h / optimizer.cpp` | Stage 5: IR optimizer |
| `codegen.h / codegen.cpp` | Stage 6: C++ code generator |
| `ast.h` | AST node definitions |
| `Makefile` | Build rules |
| `examples/test.zeid` | Sample program 1 |
| `examples/demo.zeid` | Sample program 2 |
| `README.md` | This file |

---

## 7. Troubleshooting

- `make: Nothing to be done for 'all'.` — The binary is already built. Run
  `make clean && make` to force a rebuild.
- `./zeid: No such file or directory` — Run `make` first.
- `Parse error` / `Semantic analysis failed` — Check the source for missing
  semicolons, braces, or undeclared variables.
- `g++: command not found` — Install `g++`.
