#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include "Lexer.h"
#include "AST.h"

class Parser {
    const std::vector<Token>& tokens;
    size_t pos;

    const Token& current() const;
    void advance();
    void expect(TokenType type, const std::string& errorMsg);

    std::unique_ptr<ASTNode> parseExpression();
    std::unique_ptr<ASTNode> parseBoolean();
    std::unique_ptr<ASTNode> parseTerm();
    std::unique_ptr<ASTNode> parseFactor();
    std::unique_ptr<ASTNode> parsePrimary();

public:
    explicit Parser(const std::vector<Token>& tokenList);

    static std::unique_ptr<ASTNode> parse(const std::vector<Token>& tokens);
};

#endif // PARSER_H