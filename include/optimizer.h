#include "../include/headers.h"

struct BasicBlock
{
    int BlockId;
    vector<string> instructions;
    vector<int> successors;

    vector<string> USE; // Variables used before being defined within the block
    vector<string> DEF; // Variables defined within the block

    vector<string> IN;  // Variables live at the entry of the block
    vector<string> OUT; // Variables live at the exit of the block

    bool isExecutable = false; // Indicates whether the block is reachable during program execution
};

class Optimizer
{
private:
    vector<string> optimizedInstruction;
    vector<string> executableInstruction;
    vector<string> simplifiedInstruction;
    unordered_map<string, int> variableMap;
    vector<string> liveVariable;

    vector<int> leaders;
    vector<BasicBlock> blocks;
    queue<int> q;

public:
    // IR optimization
    bool isInteger(string operand);
    bool isVariable(string operand);
    
    void addToMap(string instruction);
    string constantPropagation(string instruction);     // replaces variable with their values
    string algebraicSimplification(string instruction); // simplifies if 0  and 1
    string constantFolding(string instruction);         // evaluates expressions

    // CFG
    void createBasicBlocks(); // create blocks for IR
    void printBasicBlocks();

    // Data-flow analysis
    void addUnique(vector<string> &variables, string variable);

    void calculateUseDef(); // creates use that stores var that are not defined till that instruction, def stores var that are defined
    void calculateInOut();  // in tells about which varibles are live while entering a block

    void printUseDef();
    void printInOut();

    // Conditinal analysis
    int evaluateCondition(string instruction);
    void markExecutableBlocks();
    void removeUnreachableBlocks();
    void simplifyControlFlow();

    // DCE
    void deadCodeElimination();

    //Print
    void printOptimizedInstruction();
    void printExecutableInstruction();
    void printSimplifiedInstruction();

    //Main Optimization
    void optimize(vector<string> instructions);
};