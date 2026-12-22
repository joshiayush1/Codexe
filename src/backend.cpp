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

    // check for destination variable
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

    // generate assembly
    if (second == "=" && isNumber(third))
    {
        file << "mov DWORD [rbp" << offset << "], " << third << endl;
    }
    else
    {
        cout << "Invalid constant assignment" << endl;
    }
}

void Backend::generateVariable(string instruction, ofstream &file)
{
    string result;

    stringstream ss(instruction);
    string first, second, third;

    ss >> first;
    ss >> second;
    ss >> third;

    // check for destination variable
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

    // check for source variable
    auto it2 = stackMap.find(third);
    int offset2;
    if (it2 != stackMap.end())
    {
        offset2 = it2->second;
    }
    else
    {
        cout << "Error: Stack location not found for " << third << endl;
        return;
    }

    // generate assembly
    if (second == "=" && !isNumber(third))
    {
        file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
        file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
    }
    else
    {
        cout << "Invalid variable assignment" << endl;
    }
}

void Backend::generateArithmetic(string instruction, ofstream &file)
{
    string result;

    stringstream ss(instruction);
    string first, second, third, fourth, fifth;

    ss >> first;
    ss >> second;
    ss >> third;
    ss >> fourth;
    ss >> fifth;

    auto it = stackMap.find(first);
    int offset;

    // check for destination variable
    if (it != stackMap.end())
    {
        offset = it->second;
    }
    else
    {
        cout << "Error: Stack location not found for " << first << endl;
        return;
    }
    // check for first source variable
    auto it2 = stackMap.find(third);
    int offset2;
    if (it2 != stackMap.end())
    {
        offset2 = it2->second;
    }
    else
    {
        cout << "Error: Stack location not found for " << third << endl;
        return;
    }
    // check for second source variable
    auto it3 = stackMap.find(fifth);
    int offset3;
    if (it3 != stackMap.end())
    {
        offset3 = it3->second;
    }
    else
    {
        cout << "Error: Stack location not found for " << fifth << endl;
        return;
    }

    // generate assembly
    if (second == "=")
    {
        if(fourth == "+"){
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "add eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if(fourth == "-"){
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "sub eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if(fourth == "*"){
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "imul eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if(fourth == "/"){
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "cdq" << endl;
            file << "idiv DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
    }
    else
    {
        cout << "Invalid arithmetc assignment" << endl;
    }
}

void Backend::generateAssembly()
{
    printInstructions();
    allocateStack();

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
        else if (type == "VARIABLE")
        {
            // Handle Variable Assignments
            generateConstant(instruction, file);
        }
        else if (type == "ARITHMETIC")
        {
            // Handle Arithmetic Assignments
            generateConstant(instruction, file);
        }
    }
    file.close();
}
