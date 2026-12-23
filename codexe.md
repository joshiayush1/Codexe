### Codexe Implementation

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

# 1. Define the Codexe Language

- Define rules for Codexe.
- Define what are the rules of Codexe language.
- Like `int` is a keyword.
- `age` is an identifier.

# 2. Lexer (Lexical Analyzer)

`(KEYWORD, NUMBER, IDENTIFIER, OPERATOR, STRING)` is our token type.

- Create tokens in order to share it to parser.

The code first is received as text, character by character.

Then tokens are created using that text.

### Why Token?

Imagine if we give text to parser.

```text
int age = 18;
```

Parser will look it as `i n t a g e = 1 8 ;` (text) which makes no sense.

Rather we send:

```text
(int) Keyword
(age) Identifier
(=) Assignment
(18) Number
(;) Semicolon
```

This makes complete sense for further grammar analysis.

### Token Storage

Storing tokens in vector, for further processing.

# 3. Parser

It checks the grammar for Codexe language.

Grammar as in (Declaration, Expression, etc.).

It checks for the tokens that should be in proper manner, otherwise throws error.

## AST (Abstract Syntax Tree)

### Why AST?

An AST is a tree representation of Codexe source code (`.cod`).

It removes unnecessary syntax details and represents the meaningful structure of the program.

It makes the program easier to traverse and process during later compiler stages, such as semantic analysis and code generation.

It preserves the relationships between operators and operands, including operator precedence.

**For example:**

```text
int age = 5 + (9 * (4 - 1));
```

Tree goes like:

```text
       int
        |
       age
        |
        +
       / \
      5   *
         / \
        9   -
           / \
          4   1
```

The tree preserves the order of operations: first `(4-1=3)`, then `(9*3=27)`, and finally `(5+27=32)`.

### Note

- AST represents the expression.
- Calculation of these expressions will be in further stages.

# 4. Semantic Analysis

Semantic Analysis checks meaning of the program.

This makes sure that the code is not only syntactically correct but also meaningful.

## Symbol Table

Symbol table datastructure stores the information about identifiers.

### Why is there a need of Symbol Table?

- It tells us if the variable was created previously.
- It stores new variables and their type.

### Note

- It should not execute any part of the program while checking.

# 5. Intermediate Representation

Its a simple representation of program that sits between source AST and machine code.

## Why IR?

- Directly converting original AST to assembly is complicated.
- IR converts AST in simple instructions.
- Then that instructions are processed by assembly.

## Three-Address Code (TAC)

TAC is used for intermediate representation in which each instruction contains at most three addresses (one destination address and two operand addresses).

**For example:**

```codexe
declare age : int = 20 + 0 + 9 + 8 + 7;
```

**Output:**

```text
t1 = 20 + 0
t2 = t1 + 9
t3 = t2 + 8
t4 = t3 + 7
age = t4
```

### Note

Each arithmetic instruction has at most three addresses:

```text
destination = operand1 operator operand2
```

# 6. Code Optimization

Code Optimization is a phase of compilation that improves the generated Intermediate Representation (IR) to make program execution more efficient.

It aims to improve execution performance without changing the original behavior of the program.

### Why is Code Optimization Used?

- Reduce unnecessary instructions.
- Reduce execution time.
- Reduce memory usage.

### Optimization Techniques

1. Constant Propagation
2. Algebraic Simplification
3. Constant Folding
4. Control Flow Graph (CFG) Construction
5. USE and DEF Analysis
6. Live Variable Analysis
7. Dead Code Elimination
8. Executable Block Analysis
9. Unreachable Basic Block Removal
10. Control Flow Simplification

## 6.1 Constant Propagation

Replaces variables or temporary variables with their known constant values.

**Example:**

Before:

```text
a = 10
b = a
c = b + 5
```

After:

```text
a = 10
b = 10
c = 10 + 5
```

## 6.2 Algebraic Simplification

Simplifies expressions by applying mathematical identities involving values such as `0` and `1`.

**Examples:**

- `a + 0 = a`
- `a - 0 = a`
- `a * 1 = a`
- `a / 1 = a`
- `0 + a = a`
- `1 * a = a`

## 6.3 Constant Folding

Evaluates expressions whose operands are constants during compilation.

**Example:**

Before:

```text
t1 = 10 + 20
t2 = t1 - 10
```

After:

```text
t1 = 30
t2 = 20
```

## 6.4 Control Flow Graph (CFG) Construction

A Control Flow Graph represents the flow of execution within a program.

Codexe divides the generated IR into Basic Blocks. Each Basic Block is a sequence of instructions.

Each block has its successors so that flow of program is maintained.

### Why CFG is Needed?

- Understand program execution flow.
- Identify conditional branches and jumps.

## 6.5 USE and DEF Analysis

USE and DEF analysis identifies how variables are used and defined within each Basic Block.

- **USE:** Variables whose values are read before being defined within the block.
- **DEF:** Variables that are assigned values within the block.

## 6.6 Live Variable Analysis

Live Variable Analysis determines whether a variable's current value may be needed in the future.

### Codexe calculates two sets for each Basic Block:

- **IN:** Variables that are live when entering the block.
- **OUT:** Variables that are live when leaving the block.

### Note

The analysis uses the following equations:

```text
OUT[B] = Union of IN sets of all successors

IN[B] = USE[B] ∪ (OUT[B] - DEF[B])
```

## 6.7 Dead Code Elimination (DCE)

Dead Code Elimination removes assignments whose results are never used in the future.

It helps reduce unnecessary instructions and makes the optimized IR smaller.

**Example:**

Before:

```text
a = 10
b = 20
c = 30
show a
```

After:

```text
a = 10
show a
```

## 6.8 Executable Block Analysis

Executable Block Analysis identifies Basic Blocks that can actually be reached during program execution.

It evaluates conditional branches when their conditions are known constants and determines which execution paths are possible.

## 6.9 Unreachable Basic Block Removal

After identifying executable blocks, Codexe removes Basic Blocks that cannot be reached during execution.

This eliminates unnecessary instructions belonging to impossible execution paths.

## 6.10 Control Flow Simplification

Control Flow Simplification removes unnecessary jumps and labels and simplifies the remaining execution flow.

It helps produce cleaner and more efficient optimized IR.

### Note

After completing these optimization stages, Codexe produces an optimized Intermediate Representation that contains fewer unnecessary instructions and a simplified control flow structure.

This optimized IR is then passed to the Backend for assembly code generation.

# 7. Backend

The Backend is responsible for converting Codexe's Simplified Intermediate Representation (IR) into x86-64 assembly code.

### Backend Tasks

1. Classify Instructions
2. Stack Allocation
3. Assembly File Generation

## 7.1 Classify Instructions

The Backend receives Simplified IR from the Optimizer and identifies the type of each instruction.

**For example:**

```text
a = 10
b = 20
c = a + b
show c
```

Codexe classifies these instructions into categories:

| Instruction | Category |
|---|---|
| `a = 10` | Constant Assignment |
| `b = a` | Variable Assignment |
| `c = a + b` | Arithmetic Assignment |
| `show c` | Print |

## 7.2 Stack Allocation

Stack Allocation assigns memory locations to Codexe variables.

### Why Codexe Needs Stack Memory?

- A CPU register is a very small, extremely fast storage location inside the CPU.
- The CPU registers can temporarily hold values while performing calculations, but they are limited in number.
- Therefore, we use stack memory to give each variable its own storage location.

### Note

- Stack memory and CPU registers work together.

**For example:**

```text
a = 10
b = a
c = a + b
```

StackMap stores:

| Variable | Memory Location (Offset) |
|---|---|
| `a` | `[rbp-4]` |
| `b` | `[rbp-8]` |
| `c` | `[rbp-12]` |

```cpp
stackMap["a"] = -4;
stackMap["b"] = -8;
stackMap["c"] = -12;
```

## 7.3 Assembly File Generation

Assembly File Generation is the process of converting Codexe's Simplified Intermediate Representation (IR) into x86-64 assembly instructions and saving them into an `.asm` file.

### Why is Assembly File Generation Needed?

- Converts optimized IR into assembly instructions.
- Produces assembly code that NASM can understand.
- Creates an assembly file that can later be converted into an object file.

**Example**

Simplified IR:

```text
a = 10
show a
```

Generated Assembly:

```asm
section .data
format db "%d", 10, 0

extern printf

section .text
global main

main:
    push rbp
    mov rbp, rsp
    sub rsp, 16

    mov DWORD [rbp-4], 10

    sub rsp, 32
    lea rcx, [rel format]
    mov edx, 10
    call printf
    add rsp, 32

    mov eax, 0
    mov rsp, rbp
    pop rbp
    ret
```

**Output File:**

```text
output.asm
```

### Note

The generated assembly file is passed to NASM, which converts it into an object file. The linker then produces the final executable.

# 8. NASM (Netwide Assembler)

The Backend is responsible for converting Codexe's Simplified Intermediate Representation (IR) into x86-64 assembly code.

### Why Does Codexe Need NASM?

- Converts x86-64 assembly instructions into machine code.
- Generates an object file (`.obj`).
- Prepares the compiled code for the linking stage.

**Input:**

```text
output.asm
```

**Command:**

```bash
nasm -f win64 output/output.asm -o output/output.obj
```

# 9. GCC Linker

The GCC toolchain provides the linker used to combine the object file with the required libraries and runtime components to generate the final executable.

### Why Does Codexe Need a Linker?

- Links the generated object file with required libraries.
- Resolves external function references such as `printf`.
- Produces a Windows executable (`.exe`).

**Input:**

```text
output.obj
```

**Command:**

```bash
g++ output/output.obj -o output/output.exe
```

# 10. Execute

Execution is the final stage of the Codexe compilation pipeline. It runs the Windows executable (`.exe`) generated by the GCC Linker.

### Why Does Codexe Need Execution?

- Runs the generated executable.
- Displays the output of the Codexe program in the terminal.
- Checks whether the program executes successfully.

**Input:**

```text
output.exe
```

**Output:**

The output generated by the Codexe program is displayed in the terminal.

### Note

- Compile function calls assemble, link, execute.