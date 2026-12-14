#include "../tools/assembler/Lexer/Lexer.h"
#include "../tools/assembler/Parser/Parser.h"

#include <cassert>
#include <iostream>

void TestParser()
{
    Lexer lexer;
    Parser parser;
    {
        auto tokens = lexer.Tokenize("NOP");

        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::NOP);
    }

    {
        auto tokens = lexer.Tokenize("HLT");

        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::HLT);
    }

    {
        auto tokens = lexer.Tokenize("RET");

        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::RET);
    }

    {
        auto tokens = lexer.Tokenize("MOV A, B");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::MOV);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("ADD A, B");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::ADD);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("SUB A, B");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::SUB);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("CMP A, B");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::CMP);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("PUSH A");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::PUSH);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("POP A");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::POP);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("INC A");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::INC);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("DEC A");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::DEC);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("LOAD A, 1000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::LOAD);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].value == 0x1000);
    }

    {
        auto tokens = lexer.Tokenize("STORE A, 2000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::STORE);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].value == 0x2000);
    }

    {
        auto tokens = lexer.Tokenize("CALL 2000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::CALL);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x2000);
    }

    {
        auto tokens = lexer.Tokenize("JMP 4000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JMP);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }

    {
        auto tokens = lexer.Tokenize("JZ 4000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JZ);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }

    {
        auto tokens = lexer.Tokenize("JNZ 4000h");
        
        auto instructions = parser.Parse(tokens);

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JNZ);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }

    std::cout << "[PASS] Parser\n";
}