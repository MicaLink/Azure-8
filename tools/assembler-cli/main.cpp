#include "../assembler/Assembler/Assembler.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: azureasm <file.a8s>\n";

        return 1;
    }

    std::string input = argv[1];
    std::string output = input;
    std::size_t pos = output.find_last_of('.');

    if (pos != std::string::npos)
    {
        output = output.substr(0, pos);
    }

    output += ".az8";

    Assembler assembler;

    if (!assembler.AssembleFile(input, output))
    {
        std::cerr << "Assembly failed.\n";

        return 1;
    }
    
    std::cout << "Generated: " << output << '\n';

    return 0;
}