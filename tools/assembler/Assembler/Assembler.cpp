#include "Assembler.h"

#include "../Lexer/Lexer.h"
#include "../Parser/Parser.h"
#include "../Encoder/Encoder.h"

#include <fstream>
#include <sstream>

std::vector<u8> Assembler::Assemble(const std::string& source)
{
    Lexer lexer;
    Parser parser;
    Encoder encoder;

    auto tokens = lexer.Tokenize(source);
    auto instructions = parser.Parse(tokens);

    return encoder.Encode(instructions);
}

std::vector<u8> Assembler::AssembleFile(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file)
        return {};

    std::stringstream buffer;

    buffer << file.rdbuf();

    return Assemble(buffer.str());
}

bool Assembler::AssembleFile(const std::string& input, const std::string& output)
{
    auto rom = AssembleFile(input);

    if (rom.empty())
        return false;

    std::ofstream file(output, std::ios::binary);

    if (!file)
        return false;

    file.write(reinterpret_cast<const char*>(rom.data()), static_cast<std::streamsize>(rom.size()));

    return file.good();
}