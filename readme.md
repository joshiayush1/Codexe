# Codexe – Custom Programming Language & Compiler

Codexe is a custom programming language and compiler developed using **C++**. It converts programs written in the `.cod` language into executable Windows programs through a complete compiler pipeline.

The project demonstrates the fundamental concepts of compiler construction, from lexical analysis to executable generation.

## Features

- Custom programming language syntax (`.cod`).
- Lexical Analysis and Token Generation.
- Syntax Analysis and Abstract Syntax Tree (AST).
- Semantic Analysis and Symbol Table Management.
- Intermediate Representation (IR) using Three-Address Code (TAC).
- Control Flow Graph (CFG) Construction.
- Data-Flow Analysis.
- Code Optimization:
  - Constant Propagation
  - Constant Folding
  - Algebraic Simplification
  - Live Variable Analysis
  - Dead Code Elimination
  - Control Flow Simplification
  - Unreachable Basic Block Removal
- x86-64 Assembly Generation.
- Object File Generation using NASM.
- Executable Generation using GCC Linker.
- Program Execution.

## Codexe Syntax

```codexe
// Variable Declaration
declare age : int = 25;

// Assignment
age = 30;

// Printing
show age;

// If Statement
if age >= 18:
    show age;

// If-Else Statement
if age >= 18:
    show age;
else:
    show 0;
```

## Compiler Architecture

```text
        Codexe Source (.cod)
                 |
                 v
          Lexer / Tokenizer
                 |
                 v
               Parser
                 |
                 v
         Semantic Analyzer
                 |
                 v
          Intermediate IR
                 |
                 v
             Optimizer
                 |
                 v
            Simplified IR
                 |
                 v
              Backend
                 |
                 v
          Assembly (.asm)
                 |
                 v
               NASM
                 |
                 v
          Object (.obj)
                 |
                 v
           GCC Linker
                 |
                 v
          Executable (.exe)
                 |
                 v
           Program Output
```

## Technologies Used

| Technology      | Purpose                          |
| --------------- | -------------------------------- |
| C++             | Compiler Development             |
| GCC (MinGW-w64) | Compiler Compilation and Linking |
| NASM            | Assembly to Object File          |
| x86-64          | Target Architecture              |
| Windows         | Target Operating System          |

## Project Structure

```text
Codexe/
│
├── include/          # Header Files
│
├── src/              # Compiler Source Files
│
├── output/           # Generated Assembly, Object and Executable Files
│
├── README.md         # Project Overview
└── codexe.md         # Detailed Project Documentation
```

## Installation & Execution

### Prerequisites

- GCC (MinGW-w64 / MSYS2 UCRT64)
- NASM
- Windows x86-64

### 1. Clone the Repository

```bash
git clone https://github.com/joshiayush1/Codexe.git
cd Codexe
```

### 2. Compile the Compiler

Navigate to the `src` directory:

```bash
cd src
```

Compile using GCC:

```bash
g++ main.cpp lexer.cpp parser.cpp semantic.cpp symbol_table.cpp ir.cpp optimizer.cpp backend.cpp compiler.cpp -o main
```

### 3. Run Codexe

```bash
./main
```

The compiler processes the source program, generates assembly, creates an object file, links the executable, and executes it through the compilation pipeline.

## Compilation Pipeline

| Stage             | Responsibility               | Output        |
| ----------------- | ---------------------------- | ------------- |
| Lexer             | Token Generation             | Tokens        |
| Parser            | Grammar Analysis             | AST           |
| Semantic Analyzer | Meaning Validation           | Validated AST |
| IR Generator      | Intermediate Code Generation | IR            |
| Optimizer         | Code Optimization            | Simplified IR |
| Backend           | Assembly Generation          | `.asm`        |
| NASM              | Assembly                     | `.obj`        |
| GCC Linker        | Linking                      | `.exe`        |
| Execute           | Program Execution            | Output        |

## Documentation

For detailed explanations of the compiler phases, optimization techniques, backend implementation, and compilation process, see:

[Codexe Detailed Documentation](codexe.md)

## Author

**Ayush Joshi**

- GitHub: [joshiayush1](https://github.com/joshiayush1)

---

*Codexe is an educational compiler project focused on understanding compiler design, intermediate representations, code optimization, and low-level code generation.*
