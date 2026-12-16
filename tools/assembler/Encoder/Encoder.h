#pragma once

#include <vector>

#include "../Parser/Parser.h"
#include "../../../src/Core/Type.h"

class Encoder
{
public:
    std::vector<u8> Encode(const std::vector<Instruction>& instruction);
};