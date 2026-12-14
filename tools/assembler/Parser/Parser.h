#pragma once

#include <vector>

#include "../Lexer/Token.h"
#include "Instruction.h"

class Parser
{
public:
    std::vector<Instruction> Parse(const std::vector<Token>& tokens);
};