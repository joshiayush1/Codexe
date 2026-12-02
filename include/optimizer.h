#include "../include/headers.h"

class Optimizer{
    private:
    vector<string> optimizedInstruction;
    unordered_map<string, int> variableMap;

    public:
    string constantFolding(string instruction, int equalIndex, int operatorIndex);
    string constantPropagation(string instruction);
    bool isInteger(string operand);
    void addToMap(string instruction);

    void optimize(vector<string> instructions);

    void printOptimizedInstruction();
};