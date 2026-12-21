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
    string classifyInstruction(string instruction);

    void generateConstant(string instruction, ofstream &file);

    void generateAssembly();
};