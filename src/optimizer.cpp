#include "../include/optimizer.h"

bool Optimizer::isVariable(string operand)
{
    if (operand.empty())
        return false;

    // Numbers are not variables
    if (isInteger(operand))
        return false;

    return true;
}

bool Optimizer::isInteger(string operand)
{
    if (operand.empty())
    {
        return false;
    }

    size_t pos1;

    try
    {
        stoi(operand, &pos1);
        return pos1 == operand.size();
    }
    catch (invalid_argument &)
    {
        return false;
    }
    catch (out_of_range &)
    {
        return false;
    }
}

void Optimizer::addToMap(string instruction)
{
    int equalIndex = string::npos;
    int n = instruction.size();

    equalIndex = instruction.find("=");

    string variable;
    string valueString;

    for (int i = 0; i < equalIndex; i++)
    {
        if (instruction[i] != ' ')
        {
            variable += instruction[i];
        }
    }
    for (int i = equalIndex + 1; i < n; i++)
    {
        if (instruction[i] != ' ')
        {
            valueString += instruction[i];
        }
    }

    if (isInteger(valueString))
    {
        int value = stoi(valueString);
        variableMap[variable] = value;
    }
    else
    {
        variableMap.erase(variable);
    }

    return;
}

void Optimizer::printOptimizedInstruction()
{
    cout << "\n";
    cout << "Optimized IR:" << endl;
    for (auto it : optimizedInstruction)
    {
        cout << it << endl;
    }
    return;
}

void Optimizer::printExecutableInstruction()
{
    cout << "\n";
    cout << "Executable IR:" << endl;
    for (auto it : executableInstruction)
    {
        cout << it << endl;
    }
    return;
}

void Optimizer::printSimplifiedInstruction()
{
    cout << "\n";
    cout << "Simplified IR:" << endl;
    for (auto it : simplifiedInstruction)
    {
        cout << it << endl;
    }
    return;
}

void Optimizer::addUnique(vector<string> &variables, string variable)
{
    if (find(variables.begin(), variables.end(), variable) == variables.end())
    {
        variables.push_back(variable);
    }
}

int Optimizer::evaluateCondition(string instruction)
{
    int ifIndex = string::npos;
    int gotoIndex = string::npos;
    int compOpIndex = string::npos;

    ifIndex = instruction.find("if");
    gotoIndex = instruction.find("goto");
    int operatorLength = 1;

    if (instruction.find("<=") != string::npos)
    {
        compOpIndex = instruction.find("<=");
        operatorLength = 2;
    }
    else if (instruction.find(">=") != string::npos)
    {
        compOpIndex = instruction.find(">=");
        operatorLength = 2;
    }
    else if (instruction.find("==") != string::npos)
    {
        compOpIndex = instruction.find("==");
        operatorLength = 2;
    }
    else if (instruction.find("!=") != string::npos)
    {
        compOpIndex = instruction.find("!=");
        operatorLength = 2;
    }
    else if (instruction.find("<") != string::npos)
    {
        compOpIndex = instruction.find("<");
    }
    else if (instruction.find(">") != string::npos)
    {
        compOpIndex = instruction.find(">");
    }

    string firstvariable;
    string secondVariable;

    for (int i = ifIndex + 2; i < compOpIndex; i++)
    {
        if (instruction[i] != ' ')
        {
            firstvariable += instruction[i];
        }
    }
    for (int i = compOpIndex + 2; i < gotoIndex; i++)
    {
        if (instruction[i] != ' ')
        {
            secondVariable += instruction[i];
        }
    }

    if (!isInteger(firstvariable) || !isInteger(secondVariable))
    {
        return -1;
    }

    int firstConstant;
    int secondConstant;

    firstConstant = stoi(firstvariable);
    secondConstant = stoi(secondVariable);

    string compOperator = instruction.substr(
        compOpIndex, operatorLength);

    if (compOperator == "<")
        return firstConstant < secondConstant;

    if (compOperator == ">")
        return firstConstant > secondConstant;

    if (compOperator == "<=")
        return firstConstant <= secondConstant;

    if (compOperator == ">=")
        return firstConstant >= secondConstant;

    if (compOperator == "==")
        return firstConstant == secondConstant;

    if (compOperator == "!=")
        return firstConstant != secondConstant;

    return -1;
}

void Optimizer::markExecutableBlocks()
{
    if (blocks.empty())
    {
        return;
    }
    while (!q.empty())
    {
        q.pop();
    }
    for (auto &block : blocks)
    {
        block.isExecutable = false;
    }

    blocks[0].isExecutable = true;
    q.push(0);

    while (!q.empty())
    {

        int blockIndex = q.front();
        q.pop();

        BasicBlock &block = blocks[blockIndex];

        // Stop processing if this block has no successors
        if (block.successors.empty())
        {
            continue;
        }

        // for conditionals
        string lastInstruction = block.instructions.back();

        int ifIndex = lastInstruction.find("if");
        int gotoIndex = lastInstruction.find("goto");

        // Conditional block
        if (ifIndex != string::npos &&
            gotoIndex != string::npos)
        {
            int condition = evaluateCondition(lastInstruction);

            if (condition == 1)
            {
                int successorIndex = block.successors[0] - 1;

                if (!blocks[successorIndex].isExecutable)
                {
                    blocks[successorIndex].isExecutable = true;
                    q.push(successorIndex);
                }
            }
            else if (condition == 0)
            {
                int successorIndex = block.successors[1] - 1;

                if (!blocks[successorIndex].isExecutable)
                {
                    blocks[successorIndex].isExecutable = true;
                    q.push(successorIndex);
                }
            }
            else // Both branches are executable
            {
                for (int successor : block.successors)
                {
                    int successorIndex = successor - 1;

                    if (!blocks[successorIndex].isExecutable)
                    {
                        blocks[successorIndex].isExecutable = true;
                        q.push(successorIndex);
                    }
                }
            }
        }
        else
        {
            int successorIndex = block.successors[0] - 1;

            if (!blocks[successorIndex].isExecutable)
            {
                blocks[successorIndex].isExecutable = true;
                q.push(successorIndex);
            }
        }
    }
}

void Optimizer::removeUnreachableBlocks()
{
    executableInstruction.clear();
    for (auto &block : blocks)
    {
        if (block.isExecutable == true)
        {
            for (auto &instruction : block.instructions)
            {
                executableInstruction.push_back(instruction);
            }
        }
    }
}

void Optimizer::simplifyControlFlow()
{
    simplifiedInstruction.clear();

    // Step 1: Simplify conditional and unconditional jumps
    for (int i = 0; i < executableInstruction.size(); i++)
    {
        string instruction = executableInstruction[i];

        // Handle conditional jump
        if (instruction.find("if") != string::npos)
        {
            int condition = evaluateCondition(instruction);

            // False condition: remove conditional jump
            if (condition == 0)
            {
                continue;
            }

            // True condition: convert conditional jump to goto
            if (condition == 1)
            {
                int gotoIndex = instruction.find("goto");

                string jumpInstruction = instruction.substr(gotoIndex);

                string targetLabel = jumpInstruction.substr(4);

                targetLabel.erase(
                    remove(targetLabel.begin(), targetLabel.end(), ' '),
                    targetLabel.end());

                // If the target is the next instruction,
                // the jump is unnecessary.
                if (i + 1 < executableInstruction.size())
                {
                    string nextInstruction = executableInstruction[i + 1];

                    if (nextInstruction == targetLabel + ":")
                    {
                        continue;
                    }
                }

                simplifiedInstruction.push_back(jumpInstruction);
                continue;
            }
        }

        // Handle unconditional goto
        if (instruction.find("goto") != string::npos)
        {
            int gotoIndex = instruction.find("goto");

            string targetLabel = instruction.substr(gotoIndex + 4);

            targetLabel.erase(
                remove(targetLabel.begin(), targetLabel.end(), ' '),
                targetLabel.end());

            // Remove goto if the target is the next instruction.
            if (i + 1 < executableInstruction.size())
            {
                string nextInstruction = executableInstruction[i + 1];

                if (nextInstruction == targetLabel + ":")
                {
                    continue;
                }
            }
        }

        simplifiedInstruction.push_back(instruction);
    }

    // Step 2: Find labels that are still referenced by jumps
    vector<string> usedLabels;

    for (const string &instruction : simplifiedInstruction)
    {
        int gotoIndex = instruction.find("goto");

        if (gotoIndex != string::npos)
        {
            string targetLabel = instruction.substr(gotoIndex + 4);

            targetLabel.erase(
                remove(targetLabel.begin(), targetLabel.end(), ' '),
                targetLabel.end());

            addUnique(usedLabels, targetLabel);
        }
    }

    // Step 3: Remove labels that are no longer referenced
    vector<string> cleanedInstructions;

    for (const string &instruction : simplifiedInstruction)
    {
        // Check whether this instruction is a label
        if (instruction.find("_Label") == 0 &&
            instruction.back() == ':')
        {
            string label = instruction.substr(0, instruction.size() - 1);

            // Keep only labels referenced by a remaining jump
            if (find(usedLabels.begin(), usedLabels.end(), label) == usedLabels.end())
            {
                continue;
            }
        }

        cleanedInstructions.push_back(instruction);
    }

    simplifiedInstruction = cleanedInstructions;

    // Step 4: Propagate constants into show instructions.
    // Do this only when no jumps or conditional branches remain.
    bool hasControlFlow = false;

    for (const string &instruction : simplifiedInstruction)
    {
        if (instruction.find("goto") != string::npos ||
            instruction.find("if") != string::npos)
        {
            hasControlFlow = true;
            break;
        }
    }

    if (hasControlFlow)
    {
        return;
    }

    unordered_map<string, string> constants;

    for (string &instruction : simplifiedInstruction)
    {
        // Handle assignments
        int equalIndex = instruction.find("=");

        if (equalIndex != string::npos)
        {
            string variable = instruction.substr(0, equalIndex);
            string value = instruction.substr(equalIndex + 1);

            // Remove spaces
            variable.erase(
                remove(variable.begin(), variable.end(), ' '),
                variable.end());

            value.erase(
                remove(value.begin(), value.end(), ' '),
                value.end());

            if (isInteger(value))
            {
                constants[variable] = value;
            }
            else if (constants.find(value) != constants.end())
            {
                constants[variable] = constants[value];
            }
            else
            {
                constants.erase(variable);
            }
        }

        // Handle show
        int showIndex = instruction.find("show");

        if (showIndex != string::npos)
        {
            size_t pos = showIndex + 4;

            while (pos < instruction.size() &&
                   (instruction[pos] == ' ' || instruction[pos] == '('))
            {
                pos++;
            }

            size_t end = pos;

            while (end < instruction.size() &&
                   instruction[end] != ')' &&
                   instruction[end] != ' ')
            {
                end++;
            }

            string variable = instruction.substr(pos, end - pos);

            if (constants.find(variable) != constants.end())
            {
                instruction.replace(
                    pos,
                    end - pos,
                    constants[variable]);
            }
        }
    }
}

string Optimizer::constantPropagation(string instruction)
{
    int equalIndex = string::npos;
    int operatorIndex = string::npos;
    int ifIndex = string::npos;
    int compOpIndex = string::npos;
    int gotoIndex = string::npos;
    int n = instruction.size();

    equalIndex = instruction.find("=");
    ifIndex = instruction.find("if");
    gotoIndex = instruction.find("goto");

    if (equalIndex != string::npos && ifIndex == string::npos)
    {
        if (instruction.find("+") != string::npos)
        {
            operatorIndex = instruction.find("+");
        }
        else if (instruction.find("*") != string::npos)
        {
            operatorIndex = instruction.find("*");
        }
        else if (instruction.find("-") != string::npos)
        {
            operatorIndex = instruction.find("-");
        }
        else if (instruction.find("/") != string::npos)
        {
            operatorIndex = instruction.find("/");
        }

        string firstvariable;
        string secondVariable;

        // assignment propogation
        if (operatorIndex == string::npos)
        {
            for (int i = equalIndex + 1; i < n; i++)
            {
                if (instruction[i] != ' ')
                {
                    firstvariable += instruction[i];
                }
            }
        }
        else
        {
            for (int i = equalIndex + 1; i < operatorIndex; i++)
            {
                if (instruction[i] != ' ')
                {
                    firstvariable += instruction[i];
                }
            }
            for (int i = operatorIndex + 1; i < n; i++)
            {
                if (instruction[i] != ' ')
                {
                    secondVariable += instruction[i];
                }
            }
        }

        if (variableMap.find(firstvariable) != variableMap.end())
        {
            int value = variableMap[firstvariable];
            size_t pos = equalIndex + 2;
            size_t len;

            if (operatorIndex == string::npos)
                len = instruction.size() - pos;
            else
                len = operatorIndex - pos - 1;

            instruction.replace(pos, len, to_string(value));
        }

        // replacing first variable might change operator's index
        if (instruction.find("+") != string::npos)
        {
            operatorIndex = instruction.find("+");
        }
        else if (instruction.find("*") != string::npos)
        {
            operatorIndex = instruction.find("*");
        }
        else if (instruction.find("-") != string::npos)
        {
            operatorIndex = instruction.find("-");
        }
        else if (instruction.find("/") != string::npos)
        {
            operatorIndex = instruction.find("/");
        }
        if (operatorIndex != string::npos)
        {
            if (variableMap.find(secondVariable) != variableMap.end())
            {
                int value = variableMap[secondVariable];
                size_t pos = operatorIndex + 1;
                size_t len = instruction.size() - pos;

                instruction.replace(pos, len, to_string(value));
            }
        }
    }

    // if propogation
    if (ifIndex != string::npos)
    {
        if (instruction.find("<=") != string::npos)
        {
            compOpIndex = instruction.find("<=");
        }
        else if (instruction.find(">=") != string::npos)
        {
            compOpIndex = instruction.find(">=");
        }
        else if (instruction.find("==") != string::npos)
        {
            compOpIndex = instruction.find("==");
        }
        else if (instruction.find("!=") != string::npos)
        {
            compOpIndex = instruction.find("!=");
        }
        else if (instruction.find("<") != string::npos)
        {
            compOpIndex = instruction.find("<");
        }
        else if (instruction.find(">") != string::npos)
        {
            compOpIndex = instruction.find(">");
        }

        string firstvariable;
        string secondVariable;

        if (compOpIndex != string::npos)
        {
            for (int i = ifIndex + 2; i < compOpIndex; i++)
            {
                if (instruction[i] != ' ')
                {
                    firstvariable += instruction[i];
                }
            }
            size_t operatorLength = 1;

            if (instruction.substr(compOpIndex, 2) == "<=" ||
                instruction.substr(compOpIndex, 2) == ">=" ||
                instruction.substr(compOpIndex, 2) == "!=" ||
                instruction.substr(compOpIndex, 2) == "==")
            {
                operatorLength = 2;
            }
            for (int i = compOpIndex + operatorLength; i < gotoIndex; i++)
            {
                if (instruction[i] != ' ')
                {
                    secondVariable += instruction[i];
                }
            }
        }

        if (variableMap.find(firstvariable) != variableMap.end())
        {
            int value = variableMap[firstvariable];

            size_t pos = ifIndex + 2;

            while (pos < instruction.size() && instruction[pos] == ' ')
            {
                pos++;
            }

            size_t len = 0;

            while (pos + len < instruction.size() && instruction[pos + len] != ' ')
            {
                len++;
            }

            instruction.replace(pos, len, to_string(value));
        }

        // replacing first variable might change operator's index
        if (instruction.find("<=") != string::npos)
        {
            compOpIndex = instruction.find("<=");
        }
        else if (instruction.find(">=") != string::npos)
        {
            compOpIndex = instruction.find(">=");
        }
        else if (instruction.find("==") != string::npos)
        {
            compOpIndex = instruction.find("==");
        }
        else if (instruction.find("!=") != string::npos)
        {
            compOpIndex = instruction.find("!=");
        }
        else if (instruction.find("<") != string::npos)
        {
            compOpIndex = instruction.find("<");
        }
        else if (instruction.find(">") != string::npos)
        {
            compOpIndex = instruction.find(">");
        }

        gotoIndex = instruction.find("goto");

        if (compOpIndex != string::npos)
        {
            if (variableMap.find(secondVariable) != variableMap.end())
            {
                size_t operatorLength = 1;

                if (instruction.substr(compOpIndex, 2) == "<=" ||
                    instruction.substr(compOpIndex, 2) == ">=" ||
                    instruction.substr(compOpIndex, 2) == "!=" ||
                    instruction.substr(compOpIndex, 2) == "==")
                {
                    operatorLength = 2;
                }
                int value = variableMap[secondVariable];

                size_t pos = compOpIndex + operatorLength;

                while (pos < instruction.size() && instruction[pos] == ' ')
                {
                    pos++;
                }

                size_t len = 0;

                while (pos + len < instruction.size() && instruction[pos + len] != ' ')
                {
                    len++;
                }

                instruction.replace(pos, len, to_string(value));
            }
        }
    }

    return instruction;
}

string Optimizer::algebraicSimplification(string instruction)
{
    string result;
    bool simplified = false;

    int n = instruction.size();
    int equalIndex = instruction.find("=");
    int operatorIndex = string::npos;

    if (instruction.find("+") != string::npos)
    {
        operatorIndex = instruction.find("+");
    }
    else if (instruction.find("*") != string::npos)
    {
        operatorIndex = instruction.find("*");
    }
    else if (instruction.find("-") != string::npos)
    {
        operatorIndex = instruction.find("-");
    }
    else if (instruction.find("/") != string::npos)
    {
        operatorIndex = instruction.find("/");
    }

    if (equalIndex == string::npos || operatorIndex == string::npos)
    {
        return instruction;
    }

    string leftOperand;
    string rightOperand;
    for (int i = equalIndex + 1; i < operatorIndex; i++)
    {
        if (instruction[i] != ' ')
        {
            leftOperand += instruction[i];
        }
    }
    for (int i = operatorIndex + 1; i < n; i++)
    {
        if (instruction[i] != ' ')
        {
            rightOperand += instruction[i];
        }
    }

    for (int i = 0; i <= equalIndex; i++)
    {
        result += instruction[i];
    }

    if (instruction[operatorIndex] == '+')
    {
        if (leftOperand == "0")
        {
            result += rightOperand;
            simplified = true;
        }
        else if (rightOperand == "0")
        {
            result += leftOperand;
            simplified = true;
        }
    }
    else if (instruction[operatorIndex] == '-')
    {
        if (rightOperand == "0")
        {
            result += leftOperand;
            simplified = true;
        }
    }
    else if (instruction[operatorIndex] == '*')
    {
        if (leftOperand == "1")
        {
            result += rightOperand;
            simplified = true;
        }
        else if (rightOperand == "1")
        {
            result += leftOperand;
            simplified = true;
        }
    }
    else if (instruction[operatorIndex] == '/')
    {
        if (rightOperand == "1")
        {
            result += leftOperand;
            simplified = true;
        }
    }

    if (simplified == true)
    {
        return result;
    }
    return instruction;
}

string Optimizer::constantFolding(string instruction)
{
    int equalIndex = string::npos;
    int operatorIndex = string::npos;
    int n = instruction.size();

    equalIndex = instruction.find("=");
    if (instruction.find("+") != string::npos)
    {
        operatorIndex = instruction.find("+");
    }
    else if (instruction.find("*") != string::npos)
    {
        operatorIndex = instruction.find("*");
    }
    else if (instruction.find("-") != string::npos)
    {
        operatorIndex = instruction.find("-");
    }
    else if (instruction.find("/") != string::npos)
    {
        operatorIndex = instruction.find("/");
    }

    if (equalIndex == string::npos || operatorIndex == string::npos)
    {
        return instruction;
    }

    string leftOperand;
    string rightOperand;
    string result;

    for (int i = equalIndex + 1; i < operatorIndex; i++)
    {
        if (instruction[i] != ' ')
        {
            leftOperand += instruction[i];
        }
    }
    for (int i = operatorIndex + 1; i < n; i++)
    {
        if (instruction[i] != ' ')
        {
            rightOperand += instruction[i];
        }
    }

    long long leftConstant;
    long long rightConstant;

    if (!isInteger(leftOperand) || !isInteger(rightOperand))
    {
        return instruction;
    }

    leftConstant = stoll(leftOperand);
    rightConstant = stoll(rightOperand);

    int operatorValue = instruction[operatorIndex];
    long long ans = 0;

    if (operatorValue == '/' && rightConstant == 0)
    {
        cout << "Error: Division by zero. Skipping constant folding" << endl;
        return instruction;
    }

    // cout << leftConstant << " " << operatorValue << " " << rightConstant << endl;

    if (operatorValue == '+')
    {
        ans = leftConstant + rightConstant;
        if (ans > INT_MAX || ans < INT_MIN)
        {
            cout << "Error: Arithmetic overflow. Skipping constant folding." << endl;
            return instruction;
        }
    }
    else if (operatorValue == '-')
    {
        ans = leftConstant - rightConstant;
        if (ans > INT_MAX || ans < INT_MIN)
        {
            cout << "Error: Arithmetic overflow. Skipping constant folding." << endl;
            return instruction;
        }
    }
    else if (operatorValue == '*')
    {
        ans = leftConstant * rightConstant;
        if (ans > INT_MAX || ans < INT_MIN)
        {
            cout << "Error: Arithmetic overflow. Skipping constant folding." << endl;
            return instruction;
        }
    }
    else if (operatorValue == '/')
    {
        ans = leftConstant / rightConstant;
        if (ans > INT_MAX || ans < INT_MIN)
        {
            cout << "Error: Arithmetic overflow. Skipping constant folding." << endl;
            return instruction;
        }
    }

    for (int i = 0; i <= equalIndex; i++)
    {
        result.push_back(instruction[i]);
    }

    result.push_back(' ');

    string ansString = to_string(ans);
    for (int i = 0; i < ansString.size(); i++)
    {
        result.push_back(ansString[i]);
    }

    // cout << result << endl;
    return result;
}

void Optimizer::createBasicBlocks()
{
    if (!blocks.empty())
    {
        blocks[0].isExecutable = true;
    }
    int n = optimizedInstruction.size();

    leaders.clear();
    blocks.clear();

    if (n == 0)
        return;

    // Finding leaders
    // Rule 1: First instruction is always a leader
    leaders.push_back(0);

    for (int i = 0; i < n; i++)
    {
        string instruction = optimizedInstruction[i];

        // Rule 2: Jump Target (label)
        int labelIndex = string::npos;
        labelIndex = instruction.find("_Label");

        int colonIndex = string::npos;
        colonIndex = instruction.find(":");

        if (labelIndex != string::npos && colonIndex != string::npos)
        {
            leaders.push_back(i);
        }

        // Rule 3: Instruction immediately after a jump
        int gotoIndex = instruction.find("goto");

        if (gotoIndex != string::npos && i + 1 < n)
        {
            leaders.push_back(i + 1);
        }
    }
    // Sort and remove duplicate leaders
    sort(leaders.begin(), leaders.end());
    leaders.erase(
        unique(leaders.begin(), leaders.end()),
        leaders.end());

    // Creating blocks
    for (int i = 0; i < leaders.size(); i++)
    {
        BasicBlock block;

        // stroing block id
        block.BlockId = i + 1;

        int start = leaders[i];
        int end;

        if (i + 1 < leaders.size())
        {
            end = leaders[i + 1] - 1;
        }
        else
        {
            end = n - 1;
        }

        // storing instructions
        for (int j = start; j <= end; j++)
        {
            block.instructions.push_back(optimizedInstruction[j]);
        }

        blocks.push_back(block);
    }

    // Finding sucessors for blocks

    // One thing to remember: A conditional jump has two possible successors,
    // and unconditional jump has one,
    // and a normal block has the next block as its successor (if one exists)

    for (int i = 0; i < blocks.size(); i++)
    {
        blocks[i].successors.clear();

        int s = blocks[i].instructions.size();

        if (s == 0)
            continue;

        string lastInstruction = blocks[i].instructions[s - 1];

        int m = lastInstruction.size();

        // // First: target label (TRUE branch)
        int ifIndex = string::npos;
        ifIndex = lastInstruction.find("if");

        int gotoIndex = string::npos;
        gotoIndex = lastInstruction.find("goto");

        string label;

        if (gotoIndex != string::npos && ifIndex != string::npos)
        {
            for (int j = gotoIndex + 4; j < m; j++)
            {

                if (lastInstruction[j] != ' ')
                {
                    label.push_back(lastInstruction[j]);
                }
            }

            // possible successor for block containing goto and if
            if (label != "")
            {
                for (int j = 0; j < blocks.size(); j++)
                {
                    string firstInstruction = blocks[j].instructions[0];
                    if (firstInstruction.find(":") != string::npos)
                    {
                        string blockLabel = firstInstruction.substr(
                            0, firstInstruction.find(":"));

                        if (blockLabel == label)
                        {
                            blocks[i].successors.push_back(blocks[j].BlockId);
                        }
                    }
                }
            }
            // possible successor for block containing condtional goto
            if (i + 1 < blocks.size())
            {
                blocks[i].successors.push_back(blocks[i + 1].BlockId);
            }
        }

        // for unconditional goto

        else if (gotoIndex != string::npos && ifIndex == string::npos)
        {
            for (int j = gotoIndex + 4; j < m; j++)
            {
                if (lastInstruction[j] != ' ')
                {
                    label.push_back(lastInstruction[j]);
                }
            }

            // only successor for block containing goto
            if (label != "")
            {
                for (int j = 0; j < blocks.size(); j++)
                {
                    string firstInstruction = blocks[j].instructions[0];

                    if (firstInstruction.find(":") != string::npos)
                    {
                        string blockLabel = firstInstruction.substr(
                            0, firstInstruction.find(":"));

                        if (blockLabel == label)
                        {
                            blocks[i].successors.push_back(blocks[j].BlockId);
                        }
                    }
                }
            }
        }
        else
        {
            // Second: fall-through (FALSE branch)
            if (i + 1 < blocks.size())
            {
                blocks[i].successors.push_back(blocks[i + 1].BlockId);
            }
        }
    }

    printBasicBlocks();
}

void Optimizer::printBasicBlocks()
{
    cout << "\n========== BASIC BLOCKS ==========\n";

    for (int i = 0; i < blocks.size(); i++)
    {
        cout << "\nB" << blocks[i].BlockId << ":\n";

        // Print instructions
        for (int j = 0; j < blocks[i].instructions.size(); j++)
        {
            cout << "    " << blocks[i].instructions[j] << endl;
        }

        // Print successors
        cout << "    Successors: ";

        if (blocks[i].successors.empty())
        {
            cout << "None";
        }
        else
        {
            for (int j = 0; j < blocks[i].successors.size(); j++)
            {
                cout << "B" << blocks[i].successors[j];

                if (j != blocks[i].successors.size() - 1)
                {
                    cout << ", ";
                }
            }
        }

        cout << endl;
    }

    cout << "\n==================================\n";
}

void Optimizer::calculateUseDef()
{
    for (int i = 0; i < blocks.size(); i++)
    {
        blocks[i].USE.clear();
        blocks[i].DEF.clear();
        vector<string> instructions = blocks[i].instructions;
        int m = instructions.size();

        for (int j = 0; j < m; j++)
        {
            string instruction = instructions[j];

            int equalIndex = string::npos;
            int operatorIndex = string::npos;
            int ifIndex = string::npos;
            int showIndex = string::npos;
            int gotoIndex = string::npos;

            equalIndex = instruction.find("=");
            ifIndex = instruction.find("if");
            showIndex = instruction.find("show");
            gotoIndex = instruction.find("goto");
            if (instruction.find("+") != string::npos)
            {
                operatorIndex = instruction.find("+");
            }
            else if (instruction.find("*") != string::npos)
            {
                operatorIndex = instruction.find("*");
            }
            else if (instruction.find("-") != string::npos)
            {
                operatorIndex = instruction.find("-");
            }
            else if (instruction.find("/") != string::npos)
            {
                operatorIndex = instruction.find("/");
            }

            // variables in assignment with operator IR
            if (equalIndex != string::npos && operatorIndex != string::npos)
            {
                string firstVar;
                string opLeftVar;
                string opRightVar;

                for (int k = 0; k < equalIndex; k++)
                {
                    if (instruction[k] != ' ')
                    {
                        firstVar += instruction[k];
                    }
                }

                for (int k = equalIndex + 1; k < operatorIndex; k++)
                {
                    if (instruction[k] != ' ')
                    {
                        opLeftVar += instruction[k];
                    }
                }

                for (int k = operatorIndex + 1; k < instruction.size(); k++)
                {
                    if (instruction[k] != ' ')
                    {
                        opRightVar += instruction[k];
                    }
                }

                if (isVariable(firstVar))
                {
                    blocks[i].DEF.push_back(firstVar);
                }
                if (isVariable(opLeftVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (opLeftVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), opLeftVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(opLeftVar);
                    }
                }
                if (isVariable(opRightVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (opRightVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), opRightVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(opRightVar);
                    }
                }
            }
            // variables in assignment with no operator and no if IR
            else if (equalIndex != string::npos && operatorIndex == string::npos && ifIndex == string::npos)
            {
                string leftVar;
                string rightVar;

                for (int k = 0; k < equalIndex; k++)
                {
                    if (instruction[k] != ' ')
                    {
                        leftVar += instruction[k];
                    }
                }

                for (int k = equalIndex + 1; k < instruction.size(); k++)
                {
                    if (instruction[k] != ' ')
                    {
                        rightVar += instruction[k];
                    }
                }

                if (isVariable(leftVar))
                {
                    blocks[i].DEF.push_back(leftVar);
                }

                if (isVariable(rightVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (rightVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), rightVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(rightVar);
                    }
                }
            }

            // for variables in if
            else if (ifIndex != string::npos)
            {
                int conditionalOp = string::npos;

                if (instruction.find("<=") != string::npos)
                {
                    conditionalOp = instruction.find("<=");
                }
                else if (instruction.find(">=") != string::npos)
                {
                    conditionalOp = instruction.find(">=");
                }
                else if (instruction.find("!=") != string::npos)
                {
                    conditionalOp = instruction.find("!=");
                }
                else if (instruction.find("==") != string::npos)
                {
                    conditionalOp = instruction.find("==");
                }
                else if (instruction.find("<") != string::npos)
                {
                    conditionalOp = instruction.find("<");
                }
                else if (instruction.find(">") != string::npos)
                {
                    conditionalOp = instruction.find(">");
                }

                string leftVar;
                string rightVar;

                for (int k = ifIndex + 2; k < conditionalOp; k++)
                {
                    if (instruction[k] != ' ' && instruction[k] != '=' &&
                        instruction[k] != '<' && instruction[k] != '>' &&
                        instruction[k] != '!')
                    {
                        leftVar += instruction[k];
                    }
                }
                for (int k = conditionalOp + 1; k < gotoIndex; k++)
                {
                    if (instruction[k] != ' ' && instruction[k] != '=' &&
                        instruction[k] != '<' && instruction[k] != '>' &&
                        instruction[k] != '!')
                    {
                        rightVar += instruction[k];
                    }
                }

                if (isVariable(leftVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (leftVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), leftVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(leftVar);
                    }
                }

                if (isVariable(rightVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (rightVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), rightVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(rightVar);
                    }
                }
            }

            // variable in show
            else if (showIndex != string::npos)
            {
                string showVar;
                for (int k = showIndex + 4; k < instruction.size(); k++)
                {
                    if (instruction[k] != ' ' && instruction[k] != '(' && instruction[k] != ')')
                    {
                        showVar += instruction[k];
                    }
                }
                if (isVariable(showVar))
                {
                    bool found = false;
                    for (int k = 0; k < blocks[i].DEF.size(); k++)
                    {
                        // variable not defined
                        if (showVar == blocks[i].DEF[k])
                        {
                            found = true;
                        }
                    }
                    if (found == false &&
                        find(blocks[i].USE.begin(), blocks[i].USE.end(), showVar) == blocks[i].USE.end())
                    {
                        blocks[i].USE.push_back(showVar);
                    }
                }
            }
        }
    }
    printUseDef();
}

void Optimizer::printUseDef()
{
    cout << "\n========== USE AND DEF ==========\n";

    for (int i = 0; i < blocks.size(); i++)
    {
        cout << "\nB" << blocks[i].BlockId << ":\n";

        cout << "    USE: { ";
        for (int j = 0; j < blocks[i].USE.size(); j++)
        {
            cout << blocks[i].USE[j];

            if (j < blocks[i].USE.size() - 1)
            {
                cout << ", ";
            }
        }
        cout << " }\n";

        cout << "    DEF: { ";
        for (int j = 0; j < blocks[i].DEF.size(); j++)
        {
            cout << blocks[i].DEF[j];

            if (j < blocks[i].DEF.size() - 1)
            {
                cout << ", ";
            }
        }
        cout << " }\n";
    }
}

void Optimizer::calculateInOut()
{
    bool changed = true;
    while (changed)
    {
        changed = false;

        // Calculate Out
        // OUT[B] = U IN[Successors(B)]
        // OUT[B] = Union of all successors of the block

        for (auto &block : blocks)
        {
            // temporary vectors
            vector<string> newOut;
            vector<string> newIn;
            for (const auto &successor : block.successors)
            {
                for (auto &var : blocks[successor - 1].IN)
                {
                    addUnique(newOut, var);
                }
            }

            // Calculate In
            // IN[B] = USE[B] U (OUT[B] - DEF[B])

            newIn = block.USE;

            for (auto &var : newOut)
            {
                if (find(block.DEF.begin(), block.DEF.end(), var) == block.DEF.end())
                {
                    addUnique(newIn, var);
                }
            }

            if (newIn != block.IN || newOut != block.OUT)
            {
                changed = true;
            }

            block.IN = newIn;
            block.OUT = newOut;
        }
    }

    printInOut();
}

void Optimizer::printInOut()
{
    cout << "\n========== LIVE VARIABLE ANALYSIS ==========\n";

    for (const auto &block : blocks)
    {
        cout << "\nB" << block.BlockId << ":\n";

        cout << "USE: { ";
        for (const auto &var : block.USE)
        {
            cout << var << " ";
        }
        cout << "}\n";

        cout << "DEF: { ";
        for (const auto &var : block.DEF)
        {
            cout << var << " ";
        }
        cout << "}\n";

        cout << "IN:  { ";
        for (const auto &var : block.IN)
        {
            cout << var << " ";
        }
        cout << "}\n";

        cout << "OUT: { ";
        for (const auto &var : block.OUT)
        {
            cout << var << " ";
        }
        cout << "}\n";
    }

    cout << "\n============================================\n";
}

void Optimizer::deadCodeElimination()
{
    // Clear previous optimized output
    optimizedInstruction.clear();

    // Process every basic block
    for (auto &block : blocks)
    {
        // Start with variables that are live at the block's exit
        vector<string> live = block.OUT;

        // Store instructions that survive DCE
        vector<string> newInstructions;

        // Process instructions backwards
        for (int i = block.instructions.size() - 1; i >= 0; i--)
        {
            string instruction = block.instructions[i];

            // Check for assignment operator
            size_t equalIndex = instruction.find('=');

            bool isAssignment = false;

            if (equalIndex != string::npos)
            {
                // Make sure this is a genuine assignment,
                // not ==, >=, <= or !=
                bool leftOperator =
                    (equalIndex > 0 &&
                     (instruction[equalIndex - 1] == '=' ||
                      instruction[equalIndex - 1] == '>' ||
                      instruction[equalIndex - 1] == '<' ||
                      instruction[equalIndex - 1] == '!'));

                bool rightOperator =
                    (equalIndex + 1 < instruction.size() &&
                     instruction[equalIndex + 1] == '=');

                if (!leftOperator && !rightOperator)
                {
                    isAssignment = true;
                }
            }

            // Handle genuine assignments
            if (isAssignment)
            {
                // Extract LHS
                string LHS = instruction.substr(0, equalIndex);

                // Remove spaces from LHS
                LHS.erase(
                    remove_if(LHS.begin(), LHS.end(),
                              [](unsigned char ch)
                              {
                                  return isspace(ch);
                              }),
                    LHS.end());

                // Check whether LHS is live
                auto LHSIndex = find(live.begin(), live.end(), LHS);

                // Dead assignment: remove it
                if (LHSIndex == live.end())
                {
                    continue;
                }

                // Live assignment: its old value is overwritten
                live.erase(LHSIndex);

                // Extract RHS
                string RHS = instruction.substr(equalIndex + 1);

                // Extract variables from RHS
                string variable;

                auto addVariable = [&](const string &var)
                {
                    if (var.empty() || isInteger(var))
                        return;

                    if (find(live.begin(), live.end(), var) == live.end())
                    {
                        live.push_back(var);
                    }
                };

                for (int j = 0; j < RHS.size(); j++)
                {
                    char ch = RHS[j];

                    if (isalnum(static_cast<unsigned char>(ch)) || ch == '_')
                    {
                        variable += ch;
                    }
                    else
                    {
                        addVariable(variable);
                        variable.clear();
                    }
                }

                // Handle the last variable
                addVariable(variable);

                // Keep the assignment
                newInstructions.push_back(instruction);
            }
            else
            {
                // Preserve non-assignment instructions
                newInstructions.push_back(instruction);

                // Extract variable uses from instructions
                // such as show(x) and if x > y goto _Label1
                string variable;

                auto addVariable = [&](const string &var)
                {
                    if (var.empty() || isInteger(var))
                        return;

                    // Ignore control-flow keywords and label targets
                    if (var == "if" || var == "goto" ||
                        var.rfind("_Label", 0) == 0)
                    {
                        return;
                    }

                    if (find(live.begin(), live.end(), var) == live.end())
                    {
                        live.push_back(var);
                    }
                };

                for (int j = 0; j < instruction.size(); j++)
                {
                    char ch = instruction[j];

                    if (isalnum(static_cast<unsigned char>(ch)) || ch == '_')
                    {
                        variable += ch;
                    }
                    else
                    {
                        addVariable(variable);
                        variable.clear();
                    }
                }

                addVariable(variable);
            }
        }

        // Instructions were processed backwards.
        // Restore their original order.
        reverse(newInstructions.begin(), newInstructions.end());

        // Update the basic block
        block.instructions = newInstructions;

        // Append the optimized block to final IR
        for (const string &instruction : block.instructions)
        {
            optimizedInstruction.push_back(instruction);
        }
    }
}

void Optimizer::optimize(vector<string> instructions)
{
    for (string instruction : instructions)
    {
        string resultInstruction = "";

        // Constant Propogation
        resultInstruction = constantPropagation(instruction);
        cout << "After Constant Prpogation: " << resultInstruction << endl;

        int equalIndex = string::npos;
        int ifIndex = string::npos;
        int operatorIndex = string::npos;

        equalIndex = resultInstruction.find("=");
        ifIndex = resultInstruction.find("if");

        if (resultInstruction.find("+") != string::npos)
        {
            operatorIndex = resultInstruction.find("+");
        }
        else if (resultInstruction.find("*") != string::npos)
        {
            operatorIndex = resultInstruction.find("*");
        }
        else if (resultInstruction.find("-") != string::npos)
        {
            operatorIndex = resultInstruction.find("-");
        }
        else if (resultInstruction.find("/") != string::npos)
        {
            operatorIndex = resultInstruction.find("/");
        }

        // Algebraic Simplification
        if (equalIndex != string::npos && operatorIndex != string::npos && ifIndex == string::npos)
        {
            resultInstruction = algebraicSimplification(resultInstruction);
        }
        cout << "After Algebraic Simplification: " << resultInstruction << endl;

        // Constant Folding
        if (equalIndex != string::npos && operatorIndex != string::npos && ifIndex == string::npos)
        {
            resultInstruction = constantFolding(resultInstruction);
        }
        cout << "After Constant Folding: " << resultInstruction << endl;

        // Add to Map
        if (equalIndex != string::npos && ifIndex == string::npos)
        {
            addToMap(resultInstruction);
        }

        if (resultInstruction.empty())
        {
            optimizedInstruction.push_back(instruction);
        }
        else
        {
            optimizedInstruction.push_back(resultInstruction);
        }
    }

    createBasicBlocks();
    calculateUseDef();
    calculateInOut();

    deadCodeElimination();

    markExecutableBlocks();
    removeUnreachableBlocks();
    simplifyControlFlow();

    printOptimizedInstruction();
    printExecutableInstruction();
    printSimplifiedInstruction();
}

vector<string> Optimizer::getSimplifiedInstructions()
{
    return simplifiedInstruction;
}