#include "Encoder.h"

static u8 EncoderRegister(TokenType type)
{
    switch (type)
    {
        case TokenType::REGISTER_A:
            return 0X00;
        case TokenType::REGISTER_B:
            return 0x01;
        case TokenType::REGISTER_C:
            return 0x02;
        case TokenType::REGISTER_D:
            return 0x03;
    
        default:
            return 0x00;
    }
}

std::vector<u8> Encoder::Encode(const std::vector<Instruction>& instructions)
{
    std::vector<u8> bytes;

    for (const auto& instruction : instructions)
    {
        u8 opcode = 0x00;

        switch (instruction.opcode)
        {
            case TokenType::NOP:
                bytes.push_back(0x00);
                break;
            case TokenType::HLT:
                bytes.push_back(0xFF);
                break;
            case TokenType::RET:
                bytes.push_back(0x23);
                break;

            case TokenType::MOV:
            case TokenType::ADD:
            case TokenType::SUB:
            case TokenType::CMP:
            {
                switch (instruction.opcode)
                {
                case TokenType::MOV:
                    opcode = 0x10;
                    break;
                case TokenType::ADD:
                    opcode = 0x32;
                    break;
                case TokenType::SUB:
                    opcode = 0x33;
                    break;
                case TokenType::CMP:
                    opcode = 0x40;
                    break;
                
                default:
                    break;
                }
                bytes.push_back(opcode);

                bytes.push_back(EncoderRegister(instruction.operands[0].type));
                bytes.push_back(EncoderRegister(instruction.operands[1].type));

                break;
            }

            case TokenType::PUSH:
            case TokenType::POP:
            case TokenType::INC:
            case TokenType::DEC:
            {
                switch (instruction.opcode)
                {
                case TokenType::PUSH:
                    opcode = 0x20;
                    break;
                case TokenType::POP:
                    opcode = 0x21;
                    break;
                case TokenType::INC:
                    opcode = 0x30;
                    break;
                case TokenType::DEC:
                    opcode = 0x31;
                    break;

                default:
                    break;
                }

                bytes.push_back(opcode);

                bytes.push_back(EncoderRegister(instruction.operands[0].type));

                break;
            }

            case TokenType::LOAD:
            case TokenType::STORE:
            {
                switch (instruction.opcode)
                {
                    case TokenType::LOAD:
                        opcode = 0X11;
                        break;
                    case TokenType::STORE:
                        opcode = 0x12;
                        break;
                
                    default:
                        break;
                }

                bytes.push_back(opcode);

                bytes.push_back(EncoderRegister(instruction.operands[0].type));

                const u16 address = instruction.operands[1].value;

                const u8 low = static_cast<u8>(address & 0xFF);
                const u8 high = static_cast<u8>((address >> 8) & 0xFF);

                bytes.push_back(low);
                bytes.push_back(high);

                break;
            }

            case TokenType::CALL:
            case TokenType::JMP:
            case TokenType::JZ:
            case TokenType::JNZ:
            {
                switch (instruction.opcode)
                {
                    case TokenType::CALL:
                        opcode = 0x22;
                        break;
                    case TokenType::JMP:
                        opcode = 0x41;
                        break;
                    case TokenType::JZ:
                        opcode = 0x42;
                        break;
                    case TokenType::JNZ:
                        opcode = 0x43;
                        break;
                
                    default:
                        break;
                }

                bytes.push_back(opcode);

                const u16 address = instruction.operands[0].value;

                const u8 low = static_cast<u8>(address & 0xFF);
                const u8 high = static_cast<u8>((address >> 8) & 0xFF);

                bytes.push_back(low);
                bytes.push_back(high);

                break;
            }

            default:
                break;
        }
    }

    return bytes;
}