#include "../include/compiler.h"

bool Compiler::assemble()
{
    int result = system("nasm -f win64 ..\\output\\output.asm -o ..\\output\\output.obj");

    if (result != 0)
    {
        cout << "NASM Assembly Failed!" << endl;
        return false;
    }

    cout << "NASM Assembly Successful!" << endl;
    return true;
}

bool Compiler::link()
{
    int result = system("g++ ..\\output\\output.obj -o ..\\output\\output.exe");

    if (result != 0)
    {
        cout << "Linking Failed!" << endl;
        return false;
    }

    cout << "Linking Successful!" << endl;
    return true;
}

bool Compiler::execute()
{
    int result = system("..\\output\\output.exe");

    if (result != 0)
    {
        cout << "Execution Failed!" << endl;
        return false;
    }

    return true;
}

bool Compiler::compile()
{
    if (!assemble())
    {
        return false;
    }

    if (!link())
    {
        return false;
    }

    if (!execute())
    {
        return false;
    }

    return true;
}