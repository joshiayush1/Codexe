#include "../include/backend.h"

Backend backend;

void Backend::setInstructions(vector<string> simplifiedInstruction)
{
    instructions = simplifiedInstruction;
}

void Backend::printInstructions()
{
    cout << "\nBackend Received Instructions:\n";

    for (string instruction : instructions)
    {
        cout << instruction << endl;
    }
}

bool Backend::isNumber(string value)
{
    if (value.empty())
        return false;

    if (value[0] == '-')
    {
        if (value.size() == 1)
        {
            return false;
        }
        else
        {
            for (int i = 1; i < value.size(); i++)
            {
                if (!isdigit(value[i]))
                {
                    return false;
                }
            }
        }
    }
    else
    {
        for (char ch : value)
        {
            if (!isdigit(ch))
            {
                return false;
            }
        }
    }

    return true;
}

void Backend::allocateStack()
{
    int offset = 0;
    for (string instruction : instructions)
    {
        stringstream ss(instruction);
        string token;
        while (ss >> token)
        {
            if (token == "show" || token == "if" || token == "=")
            {
                continue;
            }

            if (isNumber(token))
            {
                continue;
            }

            if (stackMap.find(token) == stackMap.end())
            {
                offset -= 4;
                stackMap[token] = offset;
            }
        }
    }
    cout << "\nStack Mapping:\n";

    for (auto entry : stackMap)
    {
        cout << entry.first << " -> " << entry.second << endl;
    }
}

string Backend::classifyInstruction(string instruction)
{
    stringstream ss(instruction);

    string first, second, third, fourth, fifth; // tokens

    ss >> first;
    if (first == "show")
    {
        cout << "SHOW" << endl;
        return "SHOW";
    }
    if (first == "if")
    {
        cout << "IF" << endl;
        return "IF";
    }
    else
    {
        ss >> second >> third;

        if (ss >> fourth)
        {
            if (fourth == "+" || fourth == "-" ||
                fourth == "*" || fourth == "/")
            {
                cout << "ARITHMETIC" << endl;
                return "ARITHMETIC";
            }
            else
            {
                cout << "INVALID" << endl;
                return "INVALID";
            }
        }
        else
        {
            if (isNumber(third))
            {
                cout << "CONSTANT" << endl;
                return "CONSTANT";
            }
            else
            {
                cout << "VARIABLE" << endl;
                return "VARIABLE";
            }
        }
    }
}

void Backend::generateConstant(string instruction, ofstream &file)
{
    string result;

    stringstream ss(instruction);
    string first, second, third;

    ss >> first;

    auto it = stackMap.find(first);
    int offset;
    if (it != stackMap.end())
    {
        offset = it->second;
    }
    else
    {
        cout << "Error: Stack location not found for " << first << endl;
        return;
    }
    ss >> second;
    ss >> third;

    if (second == "=" && isNumber(third))
    {
        file << "mov DWORD [rbp" << offset << "], " << third << endl;
    }
    else
    {
        cout << "Invalid constant assignment" << endl;
    }
}

void Backend::generateAssembly()
{
    ofstream file("../output/output.asm");
    if (!file.is_open())
    {
        cout << "Error: Unable to create assembly file" << endl;
        return;
    }

    for (string instruction : instructions)
    {
        string type = classifyInstruction(instruction);

        if (type == "CONSTANT")
        {
            // Handle Constant Assignments
            generateConstant(instruction, file);
        }
    }
    file.close();
}