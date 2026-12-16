#include "Lexer.h"

#include <sstream>
#include <algorithm>
#include <cctype>

std::vector<Token> Lexer::Tokenize(const std::string& source)
{
    std::vector<Token> tokens;

    std::stringstream input(source);
    std::string line;
    std::string normalized;

    // ========================================
    // Prétraitement du code source
    // ========================================

    while (std::getline(input, line))
    {
        // Supprimer les commentaires de la ligne courante
        size_t commentPos = line.find(';');

        if (commentPos != std::string::npos)
            line = line.substr(0, commentPos);

        // Normaliser les virgules
        for (char c : line)
        {
            if (c == ',')
                normalized += " , ";
            else
                normalized += c;
        }

        // Preserve separation between lines
        normalized += '\n';
    }

    // ========================================
    // Tokenization
    // ========================================

    std::stringstream stream(normalized);
    std::string word;

    while (stream >> word)
    {
        tokens.push_back(ParseWord(word));
    }
    
    // ========================================
    // End of file
    // ========================================

    tokens.push_back({ TokenType::EOF_TOKEN, "EOF", 0 });

    return tokens;
}

bool Lexer::IsNumber(const std::string& word)
{
    if (word.empty())
        return false;

    // Hexadécimal : xxxxh
    if (word.back() == 'h' || word.back() == 'H')
    {
        if (word.size() == 1)
            return false;
        
        return std::all_of(
            word.begin(),
            word.end() - 1,
            [](unsigned char c)
            {
                return std::isxdigit(c);
            }
        );
    }

    // Décimal
    return std::all_of(
        word.begin(),
        word.end(),
        [](unsigned char c)
        {
            return std::isdigit(c);
        }
    );
}

uint16_t Lexer::ParseNumber(const std::string& word)
{
    if (word.back() == 'h' || word.back() == 'H')
        return static_cast<uint16_t>(std::stoul(word.substr(0, word.size() - 1), nullptr, 16));
    
    return static_cast<uint16_t>(std::stoul(word));
}

Token Lexer::ParseWord(const std::string& word)
{
    std::string upper = word;

    std::transform(
        upper.begin(),
        upper.end(),
        upper.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        }
    );

    if (upper == "NOP")
        return { TokenType::NOP, word };
    if (upper == "HLT")
        return { TokenType::HLT, word };
    
    if (upper == "MOV")
        return { TokenType::MOV, word };
    if (upper == "LOAD")
        return { TokenType::LOAD, word };
    if (upper == "STORE")
        return { TokenType::STORE, word };

    if (upper == "PUSH")
        return { TokenType::PUSH, word };
    if (upper == "POP")
        return { TokenType::POP, word };
    if (upper == "CALL")
        return { TokenType::CALL, word };
    if (upper == "RET")
        return { TokenType::RET, word };

    if (upper == "INC")
        return { TokenType::INC, word };
    if (upper == "DEC")
        return { TokenType::DEC, word };
    if (upper == "ADD")
        return { TokenType::ADD, word };
    if (upper == "SUB")
        return { TokenType::SUB, word };

    if (upper == "CMP")
        return { TokenType::CMP, word };

    if (upper == "JMP")
        return { TokenType::JMP, word };
    if (upper == "JZ")
        return { TokenType::JZ, word };
    if (upper == "JNZ")
        return { TokenType::JNZ, word };

    if (word == ",")
        return { TokenType::COMMA, word };

    if (upper == "A")
        return { TokenType::REGISTER_A, word };
    if (upper == "B")
        return { TokenType::REGISTER_B, word };
    if (upper == "C")
        return { TokenType::REGISTER_C, word };
    if (upper == "D")
        return { TokenType::REGISTER_D, word };

    if (IsNumber(word))
    {
        return
        {
            TokenType::NUMBER,
            word,
            ParseNumber(word)
        };
    }

    return { TokenType::UNKNOWN, word };
}