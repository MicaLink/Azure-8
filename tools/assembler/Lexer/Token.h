#pragma once

#include <cstdint>
#include <string>
#include <cstddef>

enum class TokenType
{
    NOP,
    HLT,

    MOV,
    LOAD,
    STORE,

    PUSH,
    POP,
    CALL,
    RET,

    INC,
    DEC,
    ADD,
    SUB,

    CMP,

    JMP,
    JZ,
    JNZ,

    REGISTER_A,
    REGISTER_B,
    REGISTER_C,
    REGISTER_D,

    NUMBER,

    COMMA,
    COLON,

    EOL,
    EOF_TOKEN,

    UNKNOWN,
    INVALID_NUMBER,
    NUMBER_OUT_OF_RANGE
};

struct Token
{
    TokenType type;

    std::string lexeme;

    uint16_t value = 0;

    size_t line = 0;
    size_t column = 0;
};
