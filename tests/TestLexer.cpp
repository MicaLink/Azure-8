#include "../tools/assembler/Lexer/Lexer.h"

#include <cassert>
#include <iostream>

void TestLexer()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize(
        "NOP HLT MOV LOAD STORE "
        "PUSH POP CALL RET "
        "INC DEC ADD SUB CMP "
        "JMP JZ JNZ"
    );

    assert(tokens.size() == 18);

    assert(tokens[0].type  == TokenType::NOP);
    assert(tokens[1].type  == TokenType::HLT);
    
    assert(tokens[2].type  == TokenType::MOV);
    assert(tokens[3].type  == TokenType::LOAD);
    assert(tokens[4].type  == TokenType::STORE);

    assert(tokens[5].type  == TokenType::PUSH);
    assert(tokens[6].type  == TokenType::POP);
    assert(tokens[7].type  == TokenType::CALL);
    assert(tokens[8].type  == TokenType::RET);

    assert(tokens[9].type  == TokenType::INC);
    assert(tokens[10].type == TokenType::DEC);
    assert(tokens[11].type == TokenType::ADD);
    assert(tokens[12].type == TokenType::SUB);

    assert(tokens[13].type == TokenType::CMP);

    assert(tokens[14].type == TokenType::JMP);
    assert(tokens[15].type == TokenType::JZ);
    assert(tokens[16].type == TokenType::JNZ);

    assert(tokens[17].type == TokenType::EOF_TOKEN);

    auto registers = lexer.Tokenize("A B C D");

    assert(registers.size() == 5);

    assert(registers[0].type == TokenType::REGISTER_A);
    assert(registers[1].type == TokenType::REGISTER_B);
    assert(registers[2].type == TokenType::REGISTER_C);
    assert(registers[3].type == TokenType::REGISTER_D);

    assert(registers[4].type == TokenType::EOF_TOKEN);

    auto numbers = lexer.Tokenize("0 1 42 255");

    assert(numbers.size() == 5);

    assert(numbers[0].type == TokenType::NUMBER);
    assert(numbers[0].value == 0);

    assert(numbers[1].type == TokenType::NUMBER);
    assert(numbers[1].value == 1);

    assert(numbers[2].type == TokenType::NUMBER);
    assert(numbers[2].value == 42);

    assert(numbers[3].type == TokenType::NUMBER);
    assert(numbers[3].value == 255);

    assert(numbers[4].type == TokenType::EOF_TOKEN);

    auto comma = lexer.Tokenize("MOV A, B");

    assert(comma.size() == 5);

    assert(comma[0].type == TokenType::MOV);
    assert(comma[1].type == TokenType::REGISTER_A);
    assert(comma[2].type == TokenType::COMMA);
    assert(comma[3].type == TokenType::REGISTER_B);
    assert(comma[4].type == TokenType::EOF_TOKEN);

    auto comments = lexer.Tokenize(
        "MOV A, B ; commentaire"
    );

    assert(comments.size() == 5);

    assert(comments[0].type == TokenType::MOV);
    assert(comments[1].type == TokenType::REGISTER_A);
    assert(comments[2].type == TokenType::COMMA);
    assert(comments[3].type == TokenType::REGISTER_B);
    assert(comments[4].type == TokenType::EOF_TOKEN);

    auto hex = lexer.Tokenize("1000h FFFFh");

    assert(hex.size() == 3);

    assert(hex[0].type == TokenType::NUMBER);
    assert(hex[0].value == 0x1000);

    assert(hex[1].type == TokenType::NUMBER);
    assert(hex[1].value == 0xFFFF);

    assert(hex[2].type == TokenType::EOF_TOKEN);

    std::cout << "[PASS] Lexer\n";

    auto lower = lexer.Tokenize("mov a, b");

    assert(lower[0].type == TokenType::MOV);
    assert(lower[1].type == TokenType::REGISTER_A);
    assert(lower[3].type == TokenType::REGISTER_B);

    auto mixed = lexer.Tokenize("LoAd A, 1000h");

    assert(mixed[0].type == TokenType::LOAD);
    assert(mixed[1].type == TokenType::REGISTER_A);
    assert(mixed[3].type == TokenType::NUMBER);
    assert(mixed[3].value == 0x1000);
}