#pragma once

#include <vector>

#include "../Lexer/Token.h"
#include "ParseResult.h"

class Parser
{
public:
    ParseResult Parse(const std::vector<Token>& tokens);
};