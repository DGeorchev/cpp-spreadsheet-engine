#include "Spreadsheet.h"
#include "Exceptions.h"
#include "Lexer.h"
#include "Parser.h"
#include <iostream>

void SpreadsheetEngine::setCell(int row, int col, const std::string& formula) {
    CellAddress addr{row, col};

    if (grid.count(addr)) {
        for (const auto& dep : grid[addr]->dependencies) {
            dependentsOf[dep].erase(addr);
        }
    }

    auto newCell = std::make_unique<Cell>(formula);

    if (!formula.empty()) {
        auto tokens = Lexer::tokenize(formula);
        newCell->expressionTree = Parser::parse(tokens);
        newCell->cachedValue = newCell->expressionTree->evaluate(*this, row, col);
        newCell->isEvaluated = true;
    }

    grid[addr] = std::move(newCell);
    updateDependents(addr);
}

void SpreadsheetEngine::registerDependency(int sourceRow, int sourceCol, int depRow, int depCol) {
    CellAddress source{sourceRow, sourceCol};
    CellAddress dep{depRow, depCol};

    if (grid.count(source)) {
        grid[source]->dependencies.insert(dep);
    }
    dependentsOf[dep].insert(source);
}

void SpreadsheetEngine::updateDependents(const CellAddress& addr) {
    if (dependentsOf.count(addr)) {
        auto dependents = dependentsOf[addr];
        for (const auto& dependentAddr : dependents) {
            reevaluateCell(dependentAddr);
            updateDependents(dependentAddr);
        }
    }
}

void SpreadsheetEngine::reevaluateCell(const CellAddress& addr) {
    auto it = grid.find(addr);
    if (it != grid.end() && it->second->expressionTree) {
        it->second->cachedValue = it->second->expressionTree->evaluate(*this, addr.row, addr.col);
    }
}

long long SpreadsheetEngine::getCellValue(int row, int col) const {
    auto it = grid.find({row, col});
    return (it == grid.end()) ? 0 : it->second->cachedValue;
}

std::string SpreadsheetEngine::getCellExpression(int row, int col) const {
    auto it = grid.find({row, col});
    return (it == grid.end()) ? "" : it->second->rawFormula;
}