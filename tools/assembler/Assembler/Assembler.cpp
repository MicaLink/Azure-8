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

    ParseResult result = parser.Parse(tokens);

    if (!result.success)
        return {};

    return encoder.Encode(result.instructions);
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

AssembleResult Assembler::AssembleDetailed(const std::string& source)
{
    AssembleResult result;

    Lexer lexer;
    Parser parser;
    Encoder encoder;

    auto tokens = lexer.Tokenize(source);
    ParseResult parseResult = parser.Parse(tokens);

    if (!parseResult.success)
    {
        result.error = parseResult.error;
        result.line = parseResult.line;
        result.column = parseResult.column;

        return result;
    }

    result.bytes = encoder.Encode(parseResult.instructions);

    result.success = true;

    return result;
}

AssembleResult Assembler::AssembleFileDetailed(const std::string& filename)
{
    AssembleResult result;

    std::ifstream file(filename, std::ios::binary);

    if (!file)
    {
        result.error = "Unable to open source file";
        return result;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    if (file.bad())
    {
        result.error = "Unable to read source file";
        return result;
    }

    return AssembleDetailed(buffer.str());
}

// ========================================
// Assemblage d'un fichier avec chemin Unicode
// ========================================

AssembleResult Assembler::AssembleFileDetailed(const std::wstring& filename)
{
    AssembleResult result;

    std::ifstream file(filename, std::ios::binary);

    if (!file)
    {
        result.error = "Unable to open source file";
        return result;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    if (file.bad() || buffer.bad())
    {
        result.error = "Unable to read source file";
        return result;
    }

    return AssembleDetailed(buffer.str());
}