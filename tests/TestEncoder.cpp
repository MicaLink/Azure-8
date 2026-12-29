#include "../tools/assembler/Lexer/Lexer.h"
#include "../tools/assembler/Parser/Parser.h"
#include "../tools/assembler/Encoder/Encoder.h"

#include <cassert>
#include <iostream>

void TestEncoder()
{
    Lexer lexer;
    Parser parser;
    Encoder encoder;

    {
        auto tokens = lexer.Tokenize("NOP");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 1);
        assert(bytes[0] == 0x00);
    }

    {
        auto tokens = lexer.Tokenize("HLT");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 1);
        assert(bytes[0] == 0xFF);
    }

    {
        auto tokens = lexer.Tokenize("MOV A, B");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);
        assert(bytes[0] == 0x10);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x01);
    }

    {
        auto tokens = lexer.Tokenize("ADD A, B");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);
        assert(bytes[0] == 0x32);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x01);
    }

    {
        auto tokens = lexer.Tokenize("SUB A, B");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);
        assert(bytes[0] == 0x33);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x01);
    }

    {
        auto tokens = lexer.Tokenize("CMP A, B");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);
        assert(bytes[0] == 0x40);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x01);
    }

    {
        auto tokens = lexer.Tokenize("PUSH A");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 2);

        assert(bytes[0] == 0x20);
        assert(bytes[1] == 0x00);
    }

    {
        auto tokens = lexer.Tokenize("POP A");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 2);

        assert(bytes[0] == 0x21);
        assert(bytes[1] == 0x00);
    }

    {
        auto tokens = lexer.Tokenize("INC A");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 2);

        assert(bytes[0] == 0x30);
        assert(bytes[1] == 0x00);
    }

    {
        auto tokens = lexer.Tokenize("DEC A");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 2);

        assert(bytes[0] == 0x31);
        assert(bytes[1] == 0x00);
    }

    {
        auto tokens = lexer.Tokenize("LOAD A, 1000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 4);

        assert(bytes[0] == 0x11);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x00);
        assert(bytes[3] == 0x10);
    }

    {
        auto tokens = lexer.Tokenize("STORE A, 2000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 4);

        assert(bytes[0] == 0x12);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x00);
        assert(bytes[3] == 0x20);
    }

    {
        auto tokens = lexer.Tokenize("CALL 2000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);

        assert(bytes[0] == 0x22);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x20);
    }

    {
        auto tokens = lexer.Tokenize("JMP 4000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);

        assert(bytes[0] == 0x41);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x40);
    }

    {
        auto tokens = lexer.Tokenize("JZ 4000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);

        assert(bytes[0] == 0x42);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x40);
    }

    {
        auto tokens = lexer.Tokenize("JNZ 4000h");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 3);

        assert(bytes[0] == 0x43);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x40);
    }

    {
        auto tokens = lexer.Tokenize("RET");
        auto result = parser.Parse(tokens);

assert(result.success);

const auto& instructions = result.instructions;
        auto bytes = encoder.Encode(instructions);

        assert(bytes.size() == 1);

        assert(bytes[0] == 0x23);
    }

    std::cout << "[PASS] Encoder\n";
}