#ifndef AST_H
#define AST_H

#include <memory>
#include <string>
#include <vector>

class SpreadsheetEngine;

class ASTNode {
public:
    virtual ~ASTNode() = default;
    [[nodiscard]] virtual long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const = 0;
};

class NumberNode : public ASTNode {
    long long value;
public:
    explicit NumberNode(long long val) : value(val) {}
    [[nodiscard]] long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const override;
};

class BinaryOpNode : public ASTNode {
    std::string op;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
public:
    BinaryOpNode(std::string operation, std::unique_ptr<ASTNode> l, std::unique_ptr<ASTNode> r)
        : op(std::move(operation)), left(std::move(l)), right(std::move(r)) {}

    [[nodiscard]] long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const override;
};

class CellRefNode : public ASTNode {
    std::string address;
public:
    explicit CellRefNode(std::string addr) : address(std::move(addr)) {}
    [[nodiscard]] long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const override;
};

class IfNode : public ASTNode {
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> trueBranch;
    std::unique_ptr<ASTNode> falseBranch;
public:
    IfNode(std::unique_ptr<ASTNode> cond, std::unique_ptr<ASTNode> tB, std::unique_ptr<ASTNode> fB)
        : condition(std::move(cond)), trueBranch(std::move(tB)), falseBranch(std::move(fB)) {}

    [[nodiscard]] long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const override;
};

class RangeFuncNode : public ASTNode {
    std::string funcName;
    std::string startAddr;
    std::string endAddr;
public:
    RangeFuncNode(std::string name, std::string start, std::string end)
        : funcName(std::move(name)), startAddr(std::move(start)), endAddr(std::move(end)) {}

    [[nodiscard]] long long evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const override;
};

#endif