# C++ Spreadsheet Engine

[![CI](https://github.com/DGeorchev/cpp-spreadsheet-engine/actions/workflows/ci.yml/badge.svg)](https://github.com/DGeorchev/cpp-spreadsheet-engine/actions/workflows/ci.yml)

A small spreadsheet that runs in the terminal, written in C++17 with no external libraries. You type formulas into cells, and when you change a cell everything that depends on it is recalculated.

The part I spent the most time on is the formula engine: a handwritten lexer and recursive descent parser that turn a string like `if(R1C1 > 5, sum(R2C1:R4C1), 0)` into a syntax tree, plus a dependency graph that decides what to recalculate.

## Try it

You need a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
./build/spreadsheet
```

Or without CMake: `g++ -std=c++17 -I include src/main.cpp src/core/*.cpp -o spreadsheet`

A short session:

```
Enter command > SET R1C1 10
[+] Cell R1C1 updated.
Enter command > SET R1C2 R1C1 * 2
[+] Cell R1C2 updated.
Enter command > PRINT VAL R1C2
Value: 20
Enter command > SET R1C1 7
[+] Cell R1C1 updated.
Enter command > PRINT VAL R1C2
Value: 14
```

Changing `R1C1` updated `R1C2` on its own. Other commands are `PRINT EXPR <cell>`, `PRINT ALL`, `SAVE <file.csv>` and `LOAD <file.csv>`.

## What formulas support

- Whole-number arithmetic: `+ - * / %`, with the usual precedence and parentheses.
- Comparisons: `== != < >`, which give 1 or 0.
- Cell references, either absolute (`R2C3`) or relative to the current cell (`R[-1]C[0]` is the cell directly above).
- `if(condition, then, else)`.
- `sum`, `count`, `min`, `max` and `avg` over a range like `R1C1:R5C1`. Empty cells are skipped.

## How it works

Setting a cell goes through four steps:

1. The lexer (`Lexer.cpp`) splits the text into tokens.
2. The parser (`Parser.cpp`) builds an abstract syntax tree, one node type per kind of expression.
3. The tree evaluates itself (`AST.cpp`). Whenever it reads another cell, it records that dependency.
4. The engine (`Spreadsheet.cpp`) stores the cell's value and then walks the cells that depend on it, recalculating each one.

Cells live in a sparse `unordered_map`, so a sheet with a value at `R1000C1000` costs the same as one at `R1C1`. Errors (bad syntax, division by zero) are thrown as exceptions and printed without losing the rest of the sheet.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

The tests cover the lexer, operator precedence, references and chained recalculation, `if`, all five range functions, and the error cases. They use a tiny hand-written runner in `tests/tests.cpp` instead of a framework. CI builds the project and runs them on every push.

## Things it doesn't do yet

- Only whole numbers, so `7 / 2` is 3.
- No circular reference detection. `R1C1 = R1C2` together with `R1C2 = R1C1` will crash it.
- Put spaces around minus signs. `R1C1-1` is read as one cell name, while `R1C1 - 1` works.
- `and`, `or` and `not` are recognised by the lexer but not implemented in the parser.

## License

MIT. See [LICENSE](LICENSE).
