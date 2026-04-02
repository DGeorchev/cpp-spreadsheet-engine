#ifndef SPREADSHEET_H
#define SPREADSHEET_H

#include <unordered_map>
#include <string>
#include <memory>
#include <vector>
#include <set>
#include "AST.h"

struct CellAddress {
    int row;
    int col;

    bool operator==(const CellAddress& other) const noexcept {
        return row == other.row && col == other.col;
    }
    bool operator<(const CellAddress& other) const noexcept {
        if (row != other.row) return row < other.row;
        return col < other.col;
    }
};

struct CellAddressHash {
    std::size_t operator()(const CellAddress& addr) const noexcept {
        return std::hash<int>()(addr.row) ^ (std::hash<int>()(addr.col) << 1);
    }
};

class Cell {
public:
    std::string rawFormula;
    std::unique_ptr<ASTNode> expressionTree;
    long long cachedValue = 0;
    bool isEvaluated = false;
    std::set<CellAddress> dependencies;

    explicit Cell(std::string formula) noexcept : rawFormula(std::move(formula)) {}
};

class SpreadsheetEngine {
    std::unordered_map<CellAddress, std::unique_ptr<Cell>, CellAddressHash> grid;
    std::unordered_map<CellAddress, std::set<CellAddress>, CellAddressHash> dependentsOf;

    void updateDependents(const CellAddress& addr);
    void reevaluateCell(const CellAddress& addr);

public:
    SpreadsheetEngine() = default;

    void setCell(int row, int col, const std::string& formula);
    [[nodiscard]] long long getCellValue(int row, int col) const;
    [[nodiscard]] std::string getCellExpression(int row, int col) const;

    const std::unordered_map<CellAddress, std::unique_ptr<Cell>, CellAddressHash>& getAllCells() const {
        return grid;
    }

    void registerDependency(int sourceRow, int sourceCol, int depRow, int depCol);
};

#endif