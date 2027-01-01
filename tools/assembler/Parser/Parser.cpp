#include "Parser.h"

#include <string>

// ========================================
// Vérification des registres
// ========================================

static bool IsRegister(TokenType type)
{
    return type == TokenType::REGISTER_A ||
           type == TokenType::REGISTER_B ||
           type == TokenType::REGISTER_C ||
           type == TokenType::REGISTER_D;
}

// ========================================
// Analyse des instructions
// ========================================

ParseResult Parser::Parse(
    const std::vector<Token>& tokens)
{
    ParseResult result;

    size_t i = 0;

    // Signaler une erreur et abandonner les instructions partielles.
    auto fail = [&](const Token& token, const std::string& message) -> ParseResult
    {
        result.success = false;
        result.instructions.clear();
        result.error = message;
        result.line = token.line;
        result.column = token.column;

        return result;
    };

    while (i < tokens.size())
    {
        const Token& token = tokens[i];

        if (token.type == TokenType::EOF_TOKEN)
        {
            result.success = true;
            return result;
        }

        // Vérifier qu'un opérande appartient
        // à la même ligne que son instruction.
        auto hasOperand = [&](size_t offset) -> bool
        {
            return offset < tokens.size() - i &&
                   tokens[i + offset].type != TokenType::EOF_TOKEN &&
                   tokens[i + offset].line == token.line;
        };

        size_t operandCount = 0;

        enum class OperandFormat
        {
            None,
            Register,
            RegisterRegister,
            RegisterAddress,
            Address
        };

        OperandFormat format;

        switch (token.type)
        {
            case TokenType::NOP:
            case TokenType::HLT:
            case TokenType::RET:
                format = OperandFormat::None;
                break;

            case TokenType::PUSH:
            case TokenType::POP:
            case TokenType::INC:
            case TokenType::DEC:
                format = OperandFormat::Register;
                break;

            case TokenType::MOV:
            case TokenType::ADD:
            case TokenType::SUB:
            case TokenType::CMP:
                format = OperandFormat::RegisterRegister;
                break;

            case TokenType::LOAD:
            case TokenType::STORE:
                format = OperandFormat::RegisterAddress;
                break;

            case TokenType::CALL:
            case TokenType::JMP:
            case TokenType::JZ:
            case TokenType::JNZ:
                format = OperandFormat::Address;
                break;

            default:
                if (token.type == TokenType::UNKNOWN)
                    return fail(token, "Unknown instruction");

                return fail(token, "Unexpected token: " + token.lexeme);
        }

        switch (format)
        {
            case OperandFormat::None:
                operandCount = 0;
                break;

            case OperandFormat::Register:
            case OperandFormat::Address:
                operandCount = 1;
                break;

            case OperandFormat::RegisterRegister:
            case OperandFormat::RegisterAddress:
                operandCount = 3;
                break;
        }

        // Vérifier la virgule avant le contrôle complet
        // du nombre d'opérandes.*
        if (format == OperandFormat::RegisterRegister || format == OperandFormat::RegisterAddress)
        {
            if (hasOperand(1) && hasOperand(2))
            {
                if (tokens[i + 2].type != TokenType::COMMA)
                    return fail(tokens[i + 2], "Expected comma");
            }
        }
        

        // Vérifier que tous les éléments attendus
        // sont présents sur la ligne courante.
        for (size_t n = 1; n <= operandCount; ++n)
        {
            if (!hasOperand(n))
            {
                if (format == OperandFormat::RegisterRegister || format == OperandFormat::RegisterAddress)
                {
                    if (n == 2 && hasOperand(1))
                        return fail(token, "Invalid operand count");
                    
                    if (n == 3 && hasOperand(1) && tokens[i + 2].type != TokenType::COMMA)
                        return fail(token, "Expected comma");

                    return fail(token, "Invalid operand count");
                }
                return fail(token, "Missing or incomplete operand for " + token.lexeme);
            }
        }

        // Vérifier les types d'opérandes.
        if (format == OperandFormat::Register)
        {
            const Token& operand = tokens[i + 1];

            if (operand.type == TokenType::UNKNOWN)
                return fail(operand, "Invalid register");

            if (!IsRegister(operand.type))
                return fail(operand, "Expected register");
        }
        else if (format == OperandFormat::Address)
        {
            const Token& operand = tokens[i + 1];

            if (operand.type == TokenType::NUMBER_OUT_OF_RANGE)
                return fail(operand, "Address out of range");

            if (operand.type == TokenType::INVALID_NUMBER)
                return fail(operand, "Invalid number");

            if (operand.type == TokenType::UNKNOWN)
                return fail(operand, "Invalid address: " + operand.lexeme);
            
            if (operand.type != TokenType::NUMBER)
                return fail(operand, "Expected address");
        }
        else if (format == OperandFormat::RegisterRegister ||
                 format == OperandFormat::RegisterAddress)
        {
            // Vérifier le premier registre.
            const Token& firstOperand = tokens[i + 1];

            if (firstOperand.type == TokenType::UNKNOWN)
                return fail(firstOperand, "Invalid register");
            
            if (!IsRegister(firstOperand.type))
                return fail(firstOperand, "Expected register");

            // Vérifier la virgule.
            if (tokens[i + 2].type != TokenType::COMMA)
                return fail(tokens[i + 2], "Expected comma");

            // Vérifier le deuxième opérande selon le format.
            const Token& operand = tokens[i + 3];

            if (format == OperandFormat::RegisterRegister)
            {
                if (operand.type == TokenType::UNKNOWN)
                    return fail(operand, "Invalid register");

                if (!IsRegister(operand.type))
                    return fail(operand, "Expected register");
            }
            else
            {
                // Distinguer les erreurs numériques des erreurs de type.
                if (operand.type == TokenType::NUMBER_OUT_OF_RANGE)
                    return fail(operand, "Address out of range");

                if (operand.type == TokenType::INVALID_NUMBER)
                    return fail(operand, "Invalid number");

                if (operand.type == TokenType::UNKNOWN)
                    return fail(operand, "Invalid address: " + operand.lexeme);

                if (operand.type != TokenType::NUMBER)
                    return fail(operand, "Expected address");
            }
        }

        // Refuser les opérandes supplémentaires.
        if (hasOperand(operandCount + 1))
        {
            return fail(
                tokens[i + operandCount + 1],
                "Unexpected extra operand"
            );
        }

        Instruction instruction;
        instruction.opcode = token.type;

        if (operandCount == 1)
        {
            instruction.operands.push_back(tokens[i + 1]);
        }
        else if (operandCount == 3)
        {
            instruction.operands.push_back(tokens[i + 1]);
            instruction.operands.push_back(tokens[i + 3]);
        }

        result.instructions.push_back(instruction);

        i += operandCount + 1;
    }

    result.success = true;
    return result;
}