#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenType {
    Number,
    CellRef,
    Operator,
    Function,
    ParenLeft,
    ParenRight,
    Comma,
    Colon,
    EndOfFile
};

struct Token {
    TokenType type;
    std::string value;

    Token(TokenType t, std::string v) : type(t), value(std::move(v)) {}
};

class Lexer {
public:
    static std::vector<Token> tokenize(const std::string& input);
};

#endif // LEXER_H