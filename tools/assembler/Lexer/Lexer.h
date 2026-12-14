#pragma once

#include <vector>
#include <string>

#include "Token.h"

class Lexer
{
public:
    std::vector<Token> Tokenize(const std::string& source);
private:
    Token ParseWord(const std::string& word);

    bool IsRegister(const std::string& word);
    bool IsNumber(const std::string& word);

    uint16_t ParseNumber(const std::string& word);
};
