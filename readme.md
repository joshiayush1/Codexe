Compiler using C++!

Codexe

*For declaration - 

Syntax:
declare age : int = 25

For understanding:
(declare age variable : that is of integer datatype = which is 25)

# 1. Define the codexe language

- Define rules for codexe
Define what are the rules of codexe language
Like int is a keyword
     age is a identifier



# 2. Lexer (Lexical Analyzer)
(KEYWORD, NUMBER, IDENTIFIER, OPERATOR, STRING) is our token type.

- Create tokens in order to share it to parser.

The code first is received as text, charcter by charcter.
Then tokens are created using that text.

-Why token?
Imagine if we give text to parser.

int age = 18;

Parser will look it as i n t a g e = 1 8 ;(text) which makes no sense
Rather we send (int)Keyword (age)Identifier (=)Assignment (18)Number (;) semicolon 
This makes complete sense for further grammar analysis.

- Token Storage
Storing tokens in vector, for further processing



# 3. Parser
Its checks the grammar for codexe language 
Grammar as in (Declarataion, Expression, etc)

It checks for the tokens that should be in proper manner, otherwise throws error.

- AST(Abstract Syntax tree)
-Why AST?
An AST is a tree representation of Codexe source code(.cod).

It removes unnecessary syntax details and represents the meaningful structure of the program.

It makes the program easier to traverse and process during later compiler stages, such as semantic analysis and code generation.

It preserves the relationships between operators and operands, including operator precedence.

For ex:
int age = 5 + (9 * (4 - 1));

Tree goes like - 
                  int
          age            +
                    5         *
                          9        -
                                 4   1

The tree preserves the order of operations: first (4-1=3), then (9*3=27), and finally (5+27=32).

- Note:
. AST represents the expression
. Calculation of these expressions will be in further stages 



# 4. Semantic Analysis
Semantic Analysis checks meaning of the program.
This makes sure that the code is not only syntactically correct but also meaningful.

- Symbol Table
Symbol table datastructure stores the information about identifiers.

- Why is there a need of symbol table?
. It tells us if the variable was created previously
. It stores new variables and their type

- Note:
. It should not execute any part of the program while checking



# 5. Intermediate Representaion
Its a simple represntation of program that sits between source AST and machine code.

-Why IR
. Directly converting orignal AST to assemly is complicated
. IR coverts AST in simple instructions.
. Than that instructions are processed by assembly

- Three-Address Code(TAC)
TAC is used for intermediate representation in which each instruction contains at most three addresses(one destination address and two operand addresses).

For ex:
declare age : int = 20 + 0 + 9 + 8 + 7;

Output:
t1 = 20 + 0
t2 = t1 + 9
t3 = t2 + 8
t4 = t3 + 7
age = t4

 - Note:
Each arithmetic instruction has at most three addresses:
destination = operand1 operator operand2



# 6. Code Optimization

Code Optimization is a phase of compilation that improves the generated Intermediate Representation (IR) to make program execution more efficient.

It aims to improve execution performance without changing the original behavior of the program.

**Why is Code Optimization used?**
- Reduce unnecessary instructions.
- Reduce execution time.
- Reduce memory usage.

**Optimization Techniques:**
1. Constant Propagation
2. Algebraic Simplification
3. Constant Folding
4. Control Flow Graph (CFG) Construction
6. USE and DEF Analysis
7. Live Variable Analysis
8. Dead Code Elimination
9. Executable Block Analysis 
10. Unreachable Basic Block Removal
11. Control Flow Simplification

6.1 Constant Propagation
Replaces variables or temporary variables with their known constant values.

Example:
Before:

a = 10
b = a
c = b + 5

After:

a = 10
b = 10
c = 10 + 5

6.2 Algebraic Simplification
Simplifies expressions by applying mathematical identities involving values such as `0` and `1`.

Examples:
- a + 0 = a
- a - 0 = a
- a * 1 = a
- a / 1 = a
- 0 + a = a
- 1 * a = a

6.3 Constant Folding
Evaluates expressions whose operands are constants during compilation.

Example:
Before:

t1 = 10 + 20
t2 = t1 * 2

After:

t1 = 30
t2 = 60

6.4 Control Flow Graph (CFG) Construction
A Control Flow Graph represents the flow of execution within a program.

Codexe divides the generated IR into Basic Blocks. Each Basic Block is a sequence of instructions.
Each block has its successors so that flow of program is maintained.

**Why CFG is needed?**
- Understand program execution flow.
- Identify conditional branches and jumps.

6.5 USE and DEF Analysis
USE and DEF analysis identifies how variables are used and defined within each Basic Block.

- USE: Variables whose values are read before being defined within the block.
- DEF: Variables that are assigned values within the block.

6.6 Live Variable Analysis
Live Variable Analysis determines whether a variable's current value may be needed in the future.

Codexe calculates two sets for each Basic Block:

- IN: Variables that are live when entering the block.
- OUT: Variables that are live when leaving the block.

- Note:
The analysis uses the following equations:

OUT[B] = Union of IN sets of all successors

IN[B] = USE[B] ∪ (OUT[B] - DEF[B])

6.7 Dead Code Elimination (DCE)
Dead Code Elimination removes assignments whose results are never used in the future.
It helps reduce unnecessary instructions and makes the optimized IR smaller.

Example:

Before:

a = 10
b = 20
c = 30
show a

After:

a = 10
show a

6.8 Executable Block Analysis
Executable Block Analysis identifies Basic Blocks that can actually be reached during program execution.

It evaluates conditional branches when their conditions are known constants and determines which execution paths are possible.

6.9 Unreachable Basic Block Removal
After identifying executable blocks, Codexe removes Basic Blocks that cannot be reached during execution.

This eliminates unnecessary instructions belonging to impossible execution paths.

6.10 Control Flow Simplification
Control Flow Simplification removes unnecessary jumps and labels and simplifies the remaining execution flow.

It helps produce cleaner and more efficient optimized IR.

- Note:
After completing these optimization stages, Codexe produces an optimized Intermediate Representation that contains fewer unnecessary instructions and a simplified control flow structure.

This optimized IR is then passed to the Backend for assembly code generation.