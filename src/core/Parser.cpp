#include "Parser.h"
#include "Exceptions.h"

Parser::Parser(const std::vector<Token>& tokenList) : tokens(tokenList), pos(0) {}

std::unique_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    Parser parser(tokens);
    auto result = parser.parseExpression();
    if (parser.current().type != TokenType::EndOfFile) {
        throw ParseException("Unexpected tokens after expression");
    }
    return result;
}

const Token& Parser::current() const {
    if (pos >= tokens.size()) return tokens.back();
    return tokens[pos];
}

void Parser::advance() {
    if (pos < tokens.size()) pos++;
}

void Parser::expect(TokenType type, const std::string& errorMsg) {
    if (current().type == type) {
        advance();
    } else {
        throw ParseException(errorMsg + " (Found: " + current().value + ")");
    }
}

std::unique_ptr<ASTNode> Parser::parseExpression() {
    return parseBoolean();
}

std::unique_ptr<ASTNode> Parser::parseBoolean() {
    auto left = parseTerm();
    while (current().type == TokenType::Operator &&
          (current().value == "==" || current().value == "!=" ||
           current().value == "<" || current().value == ">")) {
        std::string op = current().value;
        advance();
        auto right = parseTerm();
        left = std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ASTNode> Parser::parseTerm() {
    auto left = parseFactor();
    while (current().type == TokenType::Operator &&
          (current().value == "+" || current().value == "-")) {
        std::string op = current().value;
        advance();
        auto right = parseFactor();
        left = std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ASTNode> Parser::parseFactor() {
    auto left = parsePrimary();
    while (current().type == TokenType::Operator &&
          (current().value == "*" || current().value == "/" || current().value == "%")) {
        std::string op = current().value;
        advance();
        auto right = parsePrimary();
        left = std::make_unique<BinaryOpNode>(op, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ASTNode> Parser::parsePrimary() {
    Token token = current();

    if (token.type == TokenType::Function) {
        std::string name = token.value;
        advance();
        expect(TokenType::ParenLeft, "Expected '(' after function name");

        if (name == "if") {
            auto cond = parseExpression();
            expect(TokenType::Comma, "Expected ','");
            auto tB = parseExpression();
            expect(TokenType::Comma, "Expected ','");
            auto fB = parseExpression();
            expect(TokenType::ParenRight, "Expected ')'");
            return std::make_unique<IfNode>(std::move(cond), std::move(tB), std::move(fB));
        }
        Token start = current();
        expect(TokenType::CellRef, "Expected start address");
        expect(TokenType::Colon, "Expected ':'");
        Token end = current();
        expect(TokenType::CellRef, "Expected end address");
        expect(TokenType::ParenRight, "Expected ')'");
        return std::make_unique<RangeFuncNode>(name, start.value, end.value);
    }

    if (token.type == TokenType::Number) {
        advance();
        return std::make_unique<NumberNode>(std::stoll(token.value));
    }

    if (token.type == TokenType::CellRef) {
        advance();
        return std::make_unique<CellRefNode>(token.value);
    }

    if (token.type == TokenType::ParenLeft) {
        advance();
        auto expr = parseExpression();
        expect(TokenType::ParenRight, "Expected ')'");
        return expr;
    }

    throw ParseException("Unexpected token: " + token.value);
}