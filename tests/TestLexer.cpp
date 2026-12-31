#include "../tools/assembler/Lexer/Lexer.h"

#include <cassert>
#include <iostream>

// ========================================
// Mnemonics
// ========================================

static void TestLexerMnemonics()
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
}

// ========================================
// Registers
// ========================================

static void TestLexerRegisters()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize("A B C D");

    assert(tokens.size() == 5);

    assert(tokens[0].type == TokenType::REGISTER_A);
    assert(tokens[1].type == TokenType::REGISTER_B);
    assert(tokens[2].type == TokenType::REGISTER_C);
    assert(tokens[3].type == TokenType::REGISTER_D);
    assert(tokens[4].type == TokenType::EOF_TOKEN);
}

// ========================================
// Decimal numbers
// ========================================

static void TestLexerDecimalNumbers()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize("0 1 42 255");

    assert(tokens.size() == 5);

    assert(tokens[0].type == TokenType::NUMBER);
    assert(tokens[0].value == 0);

    assert(tokens[1].type == TokenType::NUMBER);
    assert(tokens[1].value == 1);

    assert(tokens[2].type == TokenType::NUMBER);
    assert(tokens[2].value == 42);

    assert(tokens[3].type == TokenType::NUMBER);
    assert(tokens[3].value == 255);

    assert(tokens[4].type == TokenType::EOF_TOKEN);
}

// ========================================
// Hexadecimal numbers
// ========================================

static void TestLexerHexNumbers()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize("1000h FFFFh");

    assert(tokens.size() == 3);

    assert(tokens[0].type == TokenType::NUMBER);
    assert(tokens[0].value == 0x1000);

    assert(tokens[1].type == TokenType::NUMBER);
    assert(tokens[1].value == 0xFFFF);

    assert(tokens[2].type == TokenType::EOF_TOKEN);
}

// ========================================
// Comma
// ========================================

static void TestLexerComma()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize("MOV A, B");

    assert(tokens.size() == 5);

    assert(tokens[0].type == TokenType::MOV);
    assert(tokens[1].type == TokenType::REGISTER_A);
    assert(tokens[2].type == TokenType::COMMA);
    assert(tokens[3].type == TokenType::REGISTER_B);
    assert(tokens[4].type == TokenType::EOF_TOKEN);
}

// ========================================
// Comments
// ========================================

static void TestLexerComments()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize(
        "MOV A, B ; commentaire"
    );

    assert(tokens.size() == 5);

    assert(tokens[0].type == TokenType::MOV);
    assert(tokens[1].type == TokenType::REGISTER_A);
    assert(tokens[2].type == TokenType::COMMA);
    assert(tokens[3].type == TokenType::REGISTER_B);
    assert(tokens[4].type == TokenType::EOF_TOKEN);
}

// ========================================
// Case insensitive
// ========================================

static void TestLexerCaseInsensitive()
{
    Lexer lexer;

    auto lower = lexer.Tokenize("mov a, b");

    assert(lower.size() == 5);

    assert(lower[0].type == TokenType::MOV);
    assert(lower[1].type == TokenType::REGISTER_A);
    assert(lower[2].type == TokenType::COMMA);
    assert(lower[3].type == TokenType::REGISTER_B);
    assert(lower[4].type == TokenType::EOF_TOKEN);

    auto mixed = lexer.Tokenize("LoAd A, 1000h");

    assert(mixed.size() == 5);

    assert(mixed[0].type == TokenType::LOAD);
    assert(mixed[1].type == TokenType::REGISTER_A);
    assert(mixed[2].type == TokenType::COMMA);
    assert(mixed[3].type == TokenType::NUMBER);
    assert(mixed[3].value == 0x1000);
    assert(mixed[4].type == TokenType::EOF_TOKEN);
}

// ========================================
// Multiline comments
// ========================================

static void TestLexerMultilineComments()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize(
        "; Initialisation\n"
        "MOV A, B\n"
        "\n"
        "; Calcul\n"
        "ADD A, B\n"
        "\n"
        "HLT ; Fin du programme\n"
    );

    assert(tokens.size() == 10);

    assert(tokens[0].type == TokenType::MOV);
    assert(tokens[1].type == TokenType::REGISTER_A);
    assert(tokens[2].type == TokenType::COMMA);
    assert(tokens[3].type == TokenType::REGISTER_B);

    assert(tokens[4].type == TokenType::ADD);
    assert(tokens[5].type == TokenType::REGISTER_A);
    assert(tokens[6].type == TokenType::COMMA);
    assert(tokens[7].type == TokenType::REGISTER_B);

    assert(tokens[8].type == TokenType::HLT);
    assert(tokens[9].type == TokenType::EOF_TOKEN);
}

// ========================================
// Vérification des positions des tokens
// ========================================

static void TestLexerPositions()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize(
        "; Initialisation\n"
        "MOV A, B\n"
        "HLT\n"
    );

    assert(tokens.size() == 6);

    assert(tokens[0].line == 2);
    assert(tokens[0].column == 1);

    assert(tokens[1].line == 2);
    assert(tokens[1].column == 5);

    assert(tokens[2].line == 2);
    assert(tokens[2].column == 6);

    assert(tokens[3].line == 2);
    assert(tokens[3].column == 8);

    assert(tokens[4].line == 3);
    assert(tokens[4].column == 1);

    assert(tokens[5].type == TokenType::EOF_TOKEN);
}

// ========================================
// Test : dépassement d'une adresse 16 bits
// ========================================

static void TestLexerAddressOverflow()
{
    Lexer lexer;

    auto tokens = lexer.Tokenize(
        "JMP 10000h\n"
    );

    assert(tokens.size() == 3);

    assert(tokens[0].type == TokenType::JMP);

    // Une adresse dépassant 16 bits ne doit
    // jamais être acceptée comme nombre valide.
    assert(tokens[1].type == TokenType::NUMBER_OUT_OF_RANGE);
}

// ========================================
// Vérifier la classification d'un nombre malformé.
// ========================================

static void TestLexerInvalidNumber()
{
    Lexer lexer;

    const auto tokens = lexer.Tokenize("JMP 12Gh\n");

    assert(tokens.size() == 3);
    assert(tokens[0].type == TokenType::JMP);
    assert(tokens[1].type == TokenType::INVALID_NUMBER);
    assert(tokens[1].line == 1);
    assert(tokens[1].column == 5);
}

// ========================================
// Vérifier la classification d'un registre inconnu.
// ========================================

static void TestLexerUnknownRegister()
{
    Lexer lexer;

    const auto tokens = lexer.Tokenize("MOV E, A\n");

    assert(tokens.size() == 5);
    assert(tokens[1].type == TokenType::UNKNOWN);
    assert(tokens[1].lexeme == "E");
    assert(tokens[1].line == 1);
    assert(tokens[1].column == 5);
}

// ========================================
// Lexer test suite
// ========================================

void TestLexer()
{
    TestLexerMnemonics();
    TestLexerRegisters();
    TestLexerDecimalNumbers();
    TestLexerHexNumbers();
    TestLexerComma();
    TestLexerComments();
    TestLexerCaseInsensitive();
    TestLexerMultilineComments();
    TestLexerPositions();
    TestLexerAddressOverflow();
    TestLexerInvalidNumber();
    TestLexerUnknownRegister();

    std::cout << "[PASS] Lexer\n";
}