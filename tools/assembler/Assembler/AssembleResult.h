#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "../../../src/Core/Type.h"

struct AssembleResult
{
    bool success = false;

    std::vector<u8> bytes;

    std::string error;

    size_t line = 0;
    size_t column = 0;
};
