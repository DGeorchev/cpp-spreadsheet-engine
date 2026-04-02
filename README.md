# C++ Terminal Spreadsheet Engine 

A lightweight, reactive spreadsheet engine built entirely from scratch in C++. This project implements a custom programming language interpreter (Lexer & Parser) and a reactive state machine to evaluate formulas, track cell dependencies, and automatically update values in a terminal-based grid.

##  Features
* **Custom Formula Parsing:** Uses a handwritten Lexer and Recursive Descent Parser to translate raw strings into an Abstract Syntax Tree (AST).
* **Mathematical & Logical Operations:** Supports standard arithmetic (`+`, `-`, `*`, `/`, `%`) and boolean logic (`==`, `!=`, `<`, `>`).
* **Advanced Addressing:** Supports both absolute cell references (e.g., `R1C1`) and relative cell references (e.g., `R[-1]C[0]`).
* **Built-in Functions:** Includes conditional branching (`if`) and range aggregations (`sum`, `count`, `min`, `max`, `avg`).
* **Reactive Dependency Graph:** Automatically triggers a chain reaction of recalculations when a parent cell is modified.
* **Persistent Storage:** Save and load your spreadsheet states to/from `.csv` files.

##  Architecture Overview
The engine processes user input through four distinct phases:
1. **Lexer (`Lexer.cpp`):** Tokenizes raw string inputs into meaningful symbols (Numbers, Operators, CellRefs).
2. **Parser (`Parser.cpp`):** Organizes tokens into an Abstract Syntax Tree using standard mathematical order of operations.
3. **AST Evaluation (`AST.cpp`):** Recursively evaluates the logic tree to calculate the final integer value of a formula.
4. **The Engine (`Spreadsheet.cpp`):** Manages a sparse grid using an `std::unordered_map` and maintains a dependency graph to automatically trigger updates across dependent cells.

## Getting Started

### Compilation
To compile the engine, open your terminal in the project directory and run:
```bash
g++ -std=c++14 src/core/*.cpp src/main.cpp -I include -o spreadsheet_engine
