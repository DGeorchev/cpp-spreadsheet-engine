#include "Lexer.h"
#include "Exceptions.h"
#include <cctype>

std::vector<Token> Lexer::tokenize(const std::string& input) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < input.length()) {
        char c = input[i];

        if (std::isspace(c)) {
            i++;
            continue;
        }

        if (std::isdigit(c)) {
            std::string numStr;
            while (i < input.length() && std::isdigit(input[i])) {
                numStr += input[i];
                i++;
            }
            tokens.emplace_back(TokenType::Number, numStr);
            continue;
        }

        if (std::isalpha(c)) {
            std::string idStr;
            while (i < input.length() && (std::isalnum(input[i]) || input[i] == '[' || input[i] == ']' || input[i] == '-')) {
                idStr += input[i];
                i++;
            }
            if (idStr == "if" || idStr == "sum" || idStr == "count" || 
                idStr == "min" || idStr == "max" || idStr == "avg" ||
                idStr == "not" || idStr == "and" || idStr == "or") {
                tokens.emplace_back(TokenType::Function, idStr);
            } else {
                tokens.emplace_back(TokenType::CellRef, idStr);
            }
            continue;
        }

        if (i + 1 < input.length()) {
            std::string twoCharOp = input.substr(i, 2);
            if (twoCharOp == "==" || twoCharOp == "!=") {
                tokens.emplace_back(TokenType::Operator, twoCharOp);
                i += 2;
                continue;
            }
        }

        switch (c) {
            case '+': case '-': case '*': case '/': case '%':
            case '<': case '>':
                tokens.emplace_back(TokenType::Operator, std::string(1, c));
                break;
            case '(':
                tokens.emplace_back(TokenType::ParenLeft, "(");
                break;
            case ')':
                tokens.emplace_back(TokenType::ParenRight, ")");
                break;
            case ',':
                tokens.emplace_back(TokenType::Comma, ",");
                break;
            case ':':
                tokens.emplace_back(TokenType::Colon, ":");
                break;
            default:
                throw ParseException(std::string("Unexpected character '") + c + "' at position " + std::to_string(i));
        }
        i++;
    }

    tokens.emplace_back(TokenType::EndOfFile, "EOF");
    return tokens;
}