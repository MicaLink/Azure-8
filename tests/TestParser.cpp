#include "../tools/assembler/Lexer/Lexer.h"
#include "../tools/assembler/Parser/Parser.h"

#include <cassert>
#include <iostream>

// ========================================
// Instructions sans opérande
// ========================================

static void TestParserNoOperands()
{
    Lexer lexer;
    Parser parser;

    {
        auto tokens = lexer.Tokenize("NOP");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::NOP);
    }

    {
        auto tokens = lexer.Tokenize("HLT");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::HLT);
    }

    {
        auto tokens = lexer.Tokenize("RET");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);
        assert(instructions[0].opcode == TokenType::RET);
    }
}

// ========================================
// Instructions registre / registre
// ========================================

static void TestParserRegisterRegister()
{
    Lexer lexer;
    Parser parser;

    {
        auto tokens = lexer.Tokenize("MOV A, B");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::MOV);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("ADD A, B");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::ADD);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("SUB A, B");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::SUB);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }

    {
        auto tokens = lexer.Tokenize("CMP A, B");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::CMP);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].type == TokenType::REGISTER_B);
    }
}

// ========================================
// Instructions à registre unique
// ========================================

static void TestParserSingleRegister()
{
    Lexer lexer;
    Parser parser;

    {
        auto tokens = lexer.Tokenize("PUSH A");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::PUSH);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("POP A");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::POP);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("INC A");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::INC);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }

    {
        auto tokens = lexer.Tokenize("DEC A");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::DEC);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
    }
}

// ========================================
// Instructions registre / adresse
// ========================================

static void TestParserRegisterAddress()
{
    Lexer lexer;
    Parser parser;

    {
        auto tokens = lexer.Tokenize("LOAD A, 1000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::LOAD);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].value == 0x1000);
    }

    {
        auto tokens = lexer.Tokenize("STORE A, 2000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::STORE);

        assert(instructions[0].operands.size() == 2);

        assert(instructions[0].operands[0].type == TokenType::REGISTER_A);
        assert(instructions[0].operands[1].value == 0x2000);
    }
}

// ========================================
// Instructions à adresse unique
// ========================================

static void TestParserAddress()
{
    Lexer lexer;
    Parser parser;

    {
        auto tokens = lexer.Tokenize("CALL 2000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::CALL);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x2000);
    }

    {
        auto tokens = lexer.Tokenize("JMP 4000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JMP);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }

    {
        auto tokens = lexer.Tokenize("JZ 4000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JZ);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }

    {
        auto tokens = lexer.Tokenize("JNZ 4000h");

        auto result = parser.Parse(tokens);

        assert(result.success);

        const auto& instructions = result.instructions;

        assert(instructions.size() == 1);

        assert(instructions[0].opcode == TokenType::JNZ);

        assert(instructions[0].operands.size() == 1);

        assert(instructions[0].operands[0].value == 0x4000);
    }
}

// ========================================
// Test : operande manquant
// ========================================

static void TestParserMissingOperand()
{
    Lexer lexer;
    Parser parser;

    auto tokens = lexer.Tokenize(
        "NOP\n"
        "MOV A\n"
        "HLT\n"
    );
    auto result = parser.Parse(tokens);

    assert(!result.success);
    assert(result.instructions.empty());
    assert(result.line == 2);
    assert(result.column == 1);
}

// ========================================
// Tests de non-regression des diagnostics
// ========================================

static void TestParserSyntaxDiagnostics()
{
    Lexer lexer;
    Parser parser;

    struct TestCase
    {
        const char* source;
        const char* expectedError;
        size_t expectedLine;
        size_t expectedColumn;
    };

    const TestCase cases[] =
    {
        { "ADD A",             "Invalid operand count",    1, 1 },
        { "MOV A,",            "Invalid operand count",    1, 1 },
        { "LOAD A,",           "Invalid operand count",    1, 1 },
        { "MOV A B",           "Expected comma",           1, 7 },
        { "MULT A, B",         "Unknown instruction",      1, 1 },
        { "MOV E, A",          "Invalid register",         1, 5 },
        { "MOV A, E",          "Invalid register",         1, 8 },
        { "CALL 10000h",       "Address out of range",     1, 6 },
        { "CALL 12Gh",         "Invalid number",           1, 6 },
        { "CALL A",            "Expected address",         1, 6 },
        { "RET A",             "Unexpected extra operand", 1, 5 },
        { "JMP DEBUT",         "Invalid address: DEBUT",   1, 5 },
        { "NOP\nHLT\nMOV A B", "Expected comma",           3, 7 }
    };

    for (const auto& test : cases)
    {
        const auto tokens = lexer.Tokenize(test.source);
        const auto result = parser.Parse(tokens);

        assert(!result.success);
        assert(result.instructions.empty());
        assert(result.error == test.expectedError);
        assert(result.line == test.expectedLine);
        assert(result.column == test.expectedColumn);
    }
}

// ========================================
// Suite des tests du Parser
// ========================================

void TestParser()
{
    TestParserNoOperands();
    TestParserRegisterRegister();
    TestParserSingleRegister();
    TestParserRegisterAddress();
    TestParserAddress();
    TestParserMissingOperand();
    TestParserSyntaxDiagnostics();
    
    std::cout << "[PASS] Parser\n";
}
