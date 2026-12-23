#include "../include/headers.h"

class Backend
{
private:
    vector<string> instructions;
    unordered_map<string, int> stackMap;

public:
    void setInstructions(vector<string> optimizedInstructions);
    void printInstructions();

    bool isNumber(string value);
    void allocateStack();

    // Classify type of instruction
    string classifyInstruction(string instruction);

    // Generate in assembly
    void generateConstant(string instruction, ofstream &file);
    void generateVariable(string instruction, ofstream &file);
    void generateArithmetic(string instruction, ofstream &file);
    void generateShow(string instruction, ofstream &file);

    void generateAssembly();
};