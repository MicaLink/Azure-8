#pragma once

#include <string>
#include <vector>

#include "../../../src/Core/Type.h"

class Assembler
{
public:
    std::vector<u8> Assemble(const std::string& source);
    std::vector<u8> AssembleFile(const std::string& filename);

    bool AssembleFile(const std::string& input, const std::string& output);
};