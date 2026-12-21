
#include "../include/headers.h"

struct LoopInfo
{
    int start;
    int end;
    vector<string> modifiedVariables;
};

struct BasicBlock
{
    int BlockId;

    vector<string> instructions;
    vector<int> successors;
    vector<int> predecessors;

    // Live variable analysis
    vector<string> USE;
    vector<string> DEF;
    vector<string> IN;
    vector<string> OUT;

    // Conditional analysis
    bool isExecutable = false;
};

class Optimizer
{
private:
    // IR instructions
    vector<string> optimizedInstruction;
    vector<string> executableInstruction;
    vector<string> simplifiedInstruction;

    // Constant propagation
    unordered_map<string, int> variableMap;

    // Dead code elimination
    vector<string> liveVariable;

    // CFG
    vector<int> leaders;
    vector<BasicBlock> blocks;
    queue<int> q;

public:
    // Basic utilities
    bool isInteger(string operand);
    bool isVariable(string operand);

    // IR optimization
    void addToMap(string instruction);

    string constantPropagation(string instruction);     // Replaces variables or temporary variables with their known constant values
    string algebraicSimplification(string instruction); // Simplifies expressions by applying mathematical identities involving values such as `0` and `1`
    string constantFolding(string instruction);         // Evaluates expressions whose operands are constants during compilation

    // CFG generation
    void createBasicBlocks();
    void printBasicBlocks();

    // Data-flow analysis
    void addUnique(vector<string> &variables, string variable);

    void calculateUseDef(); // USE - variables that are used in BasicBlock before assigning.(RHS)
                            // DEF - variables that are assigned in a BasicBlock.(LHS)
    void calculateInOut();  // IN - variables that are live at begining of BasicBlock.
                            // OUT - variables that are live after BasicBlock.

    void printUseDef();
    void printInOut();

    // Conditional analysis
    int evaluateCondition(string instruction);

    void markExecutableBlocks();
    void removeUnreachableBlocks();
    void simplifyControlFlow();

    // Dead code elimination
    void deadCodeElimination();

    // Print functions
    void printOptimizedInstruction();
    void printExecutableInstruction();
    void printSimplifiedInstruction();

    // Main optimization
    void optimize(vector<string> instructions);

    // Return Simplified instructions
    vector<string> getSimplifiedInstructions();
};
