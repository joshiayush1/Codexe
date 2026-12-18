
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

    string constantPropagation(string instruction);
    string algebraicSimplification(string instruction);
    string constantFolding(string instruction);

    // CFG generation
    void createBasicBlocks();
    void printBasicBlocks();

    // Data-flow analysis
    void addUnique(vector<string> &variables, string variable);

    void calculateUseDef();
    void calculateInOut();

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
};
