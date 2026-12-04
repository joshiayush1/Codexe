#include "../include/optimizer.h"

string Optimizer::constantPropagation(string instruction)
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

    string firstvariable;
    string secondVariable;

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
        size_t pos = equalIndex + 1;
        size_t len;

        if (operatorIndex == string::npos)
            len = instruction.size() - pos;
        else
            len = operatorIndex - pos;

        instruction.replace(pos, len, to_string(value));
    }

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

    return instruction;
}

string Optimizer::alegbraicSimplification(string instruction)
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

void Optimizer::deadCodeElimination()
{
    int n = optimizedInstruction.size();

    // loop for iterating instructions in optimizedInstruction
    for (int i = n - 1; i >= 0; i--)
    {
        string instruction = optimizedInstruction[i];
        int m = instruction.size();
        int variableIndex = string::npos;

        // variable from show
        int showIndex = string::npos;
        showIndex = instruction.find("show");

        if (showIndex != string::npos)
        {
            string temp;

            int leftOpen = instruction.find('(');
            int rightOpen = instruction.find(')');

            if (leftOpen != string::npos && rightOpen != string::npos)
            {
                leftOpen++;
                temp = instruction.substr(leftOpen, rightOpen - leftOpen);
            }
            else
            {
                for (int j = showIndex + 5; j < m; j++)
                {
                    if (instruction[j] != ' ')
                    {
                        temp += instruction[j];
                    }
                }
            }

            liveVariable.push_back(temp);
            continue;
        }
        // variable from assignment
        int equalIndex = string::npos;
        equalIndex = instruction.find('=');

        // variable from LHS
        string LHS;
        if (equalIndex != string::npos)
        {
            for (int j = 0; j < equalIndex; j++)
            {
                if (instruction[j] != ' ')
                {
                    LHS += instruction[j];
                }
            }
        }
        cout << endl;
        auto LHSIndex = find(liveVariable.begin(), liveVariable.end(), LHS);
        if (LHSIndex == liveVariable.end())
        {
            optimizedInstruction.erase(optimizedInstruction.begin() + i);
            continue;
        }
        else
        {
            liveVariable.erase(LHSIndex);
        }

        // variable from RHS
        string RHS;
        for (int j = equalIndex + 1; j < m; j++)
        {
            char ch = instruction[j];
            if (isalpha(ch) || isdigit(ch) || ch == '_')
            {
                RHS += ch;
            }
            else
            {
                if (!RHS.empty() && !isInteger(RHS))
                {
                    auto RHSIndex = find(liveVariable.begin(), liveVariable.end(), RHS);
                    if (RHSIndex == liveVariable.end())
                    {
                        liveVariable.push_back(RHS);
                    }
                }
                RHS = "";
            }
        }
        if (!RHS.empty() && !isInteger(RHS))
        {
            auto RHSIndex = find(liveVariable.begin(), liveVariable.end(), RHS);
            if (RHSIndex == liveVariable.end())
            {
                liveVariable.push_back(RHS);
            }
        }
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

void Optimizer::optimize(vector<string> instructions)
{
    for (string instruction : instructions)
    {
        int equalIndex = string::npos;
        int operatorIndex = string::npos;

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
        string resultInstruction = "";

        // Constant Propogation
        if (equalIndex != string::npos)
        {
            resultInstruction = constantPropagation(instruction);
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
        }

        // Algebraic Simplification
        if (equalIndex != string::npos && operatorIndex != string::npos)
        {
            resultInstruction = alegbraicSimplification(resultInstruction);
        }

        // Constant Folding
        if (equalIndex != string::npos && operatorIndex != string::npos)
        {
            resultInstruction = constantFolding(resultInstruction);
        }

        // Add to Map
        if (equalIndex != string::npos)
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

    deadCodeElimination();

    printOptimizedInstruction();
}
