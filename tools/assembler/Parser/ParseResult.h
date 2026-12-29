#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "Instruction.h"

struct ParseResult
{
    bool success = false;

    std::vector<Instruction> instructions;

    std::string error;

    size_t line = 0;
    size_t column = 0;
};
