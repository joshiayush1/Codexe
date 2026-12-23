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
            if (token == "show" || token == "if" || token == "=" || 
                token == "+" || token == "-" || token == "*" || token == "/")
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
        if (fourth == "+")
        {
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "add eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if (fourth == "-")
        {
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "sub eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if (fourth == "*")
        {
            file << "mov eax, DWORD [rbp" << offset2 << "] " << endl;
            file << "imul eax, DWORD [rbp" << offset3 << "] " << endl;
            file << "mov DWORD [rbp" << offset << "], " << "eax" << endl;
        }
        else if (fourth == "/")
        {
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

void Backend::generateShow(string instruction, ofstream &file)
{
    string result;

    stringstream ss(instruction);
    string first, second;

    ss >> first;
    ss >> second;

    // check for source variable
    auto it = stackMap.find(second);
    int offset;
    if (!isNumber(second))
    {
        if (it != stackMap.end())
        {
            offset = it->second;
        }
        else
        {
            cout << "Error: Stack location not found for " << second << endl;
            return;
        }
    }

    // generate assembly
    if (first == "show" && isNumber(second))
    {
        file << endl; 
        
        file << "sub rsp, 32" << endl; // shadaow spacing - reduce the stack pointer by 32 bytes
        
        file << "lea rcx, [rel format]" << endl;
        file << "mov edx, " << second << endl;
        
        file << "call printf" << endl;
        
        file << "add rsp, 32" << endl; // restores the stack pointer
    }
    else if (first == "show" && !isNumber(second))
    {
        file << endl; 

        file << "sub rsp, 32" << endl;

        file << "lea rcx, [rel format]" << endl;
        file << "mov edx, DWORD [rbp" << offset << "] " << endl;

        file << "call printf" << endl;

        file << "add rsp, 32" << endl;
    }
    else
    {
        cout << "Invalid show" << endl;
    }
}

void Backend::generateAssembly()
{
    // Step 1: Display and prepare instructions
    printInstructions();

    stackMap.clear();
    allocateStack();

    // Step 2: Calculate variable memory
    int stackSize = static_cast<int>(stackMap.size()) * 4;

    // Round variable memory to a multiple of 16
    int frameSize = ((stackSize + 15) / 16) * 16;

    // Step 3: Create assembly file
    ofstream file("../output/output.asm");

    if (!file.is_open())
    {
        cout << "Error: Unable to create assembly file" << endl;
        return;
    }

    // Step 4: Data section
    file << "section .data" << endl;
    file << "format db \"%d\", 10, 0" << endl;
    file << endl;

    // Step 5: External function
    file << "extern printf" << endl;
    file << endl;

    // Step 6: Text section
    file << "section .text" << endl;
    file << "global main" << endl;
    file << endl;

    // Step 7: Main function
    file << "main:" << endl;

    // Save previous frame information
    file << "push rbp" << endl;
    file << "mov rbp, rsp" << endl;

    // Step 8: Reserve variable memory
    if (frameSize > 0)
    {
        file << "sub rsp, " << frameSize << endl;
    }

    // Step 9: Generate Codexe instructions
    for (string instruction : instructions)
    {
        string type = classifyInstruction(instruction);

        if (type == "CONSTANT")
        {
            generateConstant(instruction, file);
        }
        else if (type == "VARIABLE")
        {
            generateVariable(instruction, file);
        }
        else if (type == "ARITHMETIC")
        {
            generateArithmetic(instruction, file);
        }
        else if (type == "SHOW")
        {
            generateShow(instruction, file);
        }
    }

    // Step 10: Finish main function
    file << endl;
    file << "mov eax, 0" << endl;

    // Restore previous stack position
    file << "mov rsp, rbp" << endl;
    file << "pop rbp" << endl;

    // Return to Windows
    file << "ret" << endl;

    // Step 11: Close file
    file.close();

    cout << "\nAssembly file generated successfully!" << endl;
}
