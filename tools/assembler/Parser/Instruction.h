#pragma once

#include <vector>

#include "../Lexer/Token.h"

struct Instruction
{
    TokenType opcode;
    std::vector<Token> operands;
};
