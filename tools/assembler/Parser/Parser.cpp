#include "Parser.h"

std::vector<Instruction> Parser::Parse(const std::vector<Token>& tokens)
{
    std::vector<Instruction> instructions;

    for (size_t i = 0; i < tokens.size(); i++)
    {
        const Token& token = tokens[i];
        switch (token.type)
        {
            case TokenType::NOP:
            case TokenType::HLT:
            case TokenType::RET:
            {
                Instruction instruction;
                
                instruction.opcode = token.type;

                instructions.push_back(instruction);

                break;
            }

            case TokenType::MOV:
            case TokenType::ADD:
            case TokenType::SUB:
            case TokenType::CMP:
            {
                Instruction instruction;

                instruction.opcode = token.type;

                if (i + 3 < tokens.size())
                {
                    instruction.operands.push_back(tokens[i + 1]);
                    instruction.operands.push_back(tokens[i + 3]);
                }
                
                instructions.push_back(instruction);

                break;
            }

            case TokenType::PUSH:
            case TokenType::POP:
            case TokenType::INC:
            case TokenType::DEC:
            {
                Instruction instruction;

                instruction.opcode = token.type;

                if (i + 1 < tokens.size())
                    instruction.operands.push_back(tokens[i + 1]);

                instructions.push_back(instruction);

                break;
            }

            case TokenType::LOAD:
            case TokenType::STORE:
            {
                Instruction instruction;
                
                instruction.opcode = token.type;

                if (i + 3 < tokens.size())
                {
                    instruction.operands.push_back(tokens[i + 1]);
                    instruction.operands.push_back(tokens[i + 3]);
                }

                instructions.push_back(instruction);

                break;
            }

            case TokenType::CALL:
            case TokenType::JMP:
            case TokenType::JZ:
            case TokenType::JNZ:
            {
                Instruction instruction;
                
                instruction.opcode = token.type;

                if (i + 1 < tokens.size())
                    instruction.operands.push_back(tokens[i + 1]);

                instructions.push_back(instruction);

                break;
            }
        
            default:
                break;
        }
    }

    return instructions;
}