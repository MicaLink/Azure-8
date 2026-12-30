#include "Lexer.h"

#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>

std::vector<Token> Lexer::Tokenize(const std::string& source)
{
    std::vector<Token> tokens;
    std::stringstream input(source);
    std::string line;
    size_t lineNumber = 0;

    // Parcourir les lignes sans modifier les positions du texte d'origine.
    while (std::getline(input, line))
    {
        lineNumber++;

        // Ignorer les commentaires à partir du premier point-virgule.
        const size_t commentPos = line.find(';');
        const size_t limit = (commentPos == std::string::npos) ? line.size() : commentPos;

        size_t pos = 0;

        while (pos < limit)
        {
            const unsigned char c = static_cast<unsigned char>(line[pos]);

            if (std::isspace(c))
            {
                pos++;
                continue;
            }

            // Isoler la virgule en conservant sa colonne d'origine.
            if (line[pos] == ',')
            {
                Token token = ParseWord(",");
                token.line = lineNumber;
                token.column = pos + 1;
                tokens.push_back(token);
                pos++;
                continue;
            }

            const size_t begin = pos;

            while (pos < limit && !std::isspace(static_cast<unsigned char>(line[pos])) && line[pos] != ',')
            {
                pos++;
            }
            
            Token token = ParseWord(line.substr(begin, pos - begin));
            token.line = lineNumber;
            token.column = begin + 1;
            tokens.push_back(token);
        }
    }

    // Convention : les positions commencent à 1 ; EOF pointe après le source.
    const bool endsWithNewline = !source.empty() && source.back() == '\n';
    const size_t eofLine = lineNumber + (endsWithNewline ? 1 : 0);
    const size_t eofColumn = endsWithNewline || lineNumber == 0 ? 1 : line.size() + 1;

    tokens.push_back({ TokenType::EOF_TOKEN, "EOF", 0, eofLine == 0 ? 1 : eofLine, eofColumn });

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
        try
        {
            const bool hexadecimal = word.back() == 'h' || word.back() == 'H';

            const std::string digits = hexadecimal ? word.substr(0, word.size() - 1) : word;

            const unsigned long value = std::stoul(digits, nullptr, hexadecimal ? 16 : 10);

            // Refuser toute valeur dépassant 16 bits.
            if (value > std::numeric_limits<uint16_t>::max())
                return { TokenType::NUMBER_OUT_OF_RANGE, word };

            return
            {
                TokenType::NUMBER,
                word,
                static_cast<uint16_t>(value)
            };
        }
        catch (const std::invalid_argument&)
        {
            return { TokenType::INVALID_NUMBER, word };
        }
        catch (const std::out_of_range&)
        {
            return { TokenType::NUMBER_OUT_OF_RANGE, word };
        }     
    }

    // Détecter un littéral numérique malformé.
    // Les instructions et registres ont déjà été reconnus.
    if (!word.empty() && std::isdigit(static_cast<unsigned char>(word.front())))
        return { TokenType::INVALID_NUMBER, word };

    return { TokenType::UNKNOWN, word };
}