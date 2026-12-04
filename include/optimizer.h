#include "../include/headers.h"

class Optimizer{
    private:
    vector<string> optimizedInstruction;
    unordered_map<string, int> variableMap;
    vector<string> liveVariable;
    
    public:
    string constantFolding(string instruction);
    string constantPropagation(string instruction);
    string alegbraicSimplification(string instruction);
    void deadCodeElimination();

    bool isInteger(string operand);
    void addToMap(string instruction);
    void printOptimizedInstruction();

    void optimize(vector<string> instructions);
};