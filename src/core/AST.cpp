#include "AST.h"
#include "Spreadsheet.h"
#include "Exceptions.h"
#include <algorithm>
#include <climits>

long long NumberNode::evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const {
    return value;
}

struct RawAddr { int r, c; };
RawAddr parseToRaw(const std::string& addr, int myR, int myC) {
    size_t cPos = addr.find('C');
    if (cPos == std::string::npos) throw EvaluationException("Invalid address: " + addr);

    auto parseCoord = [](const std::string& p, int cur) {
        if (p.empty()) throw EvaluationException("Empty coordinate");
        if (p.front() == '[' && p.back() == ']')
            return cur + std::stoi(p.substr(1, p.length() - 2));
        return std::stoi(p);
    };

    return { parseCoord(addr.substr(1, cPos - 1), myR), parseCoord(addr.substr(cPos + 1), myC) };
}

long long BinaryOpNode::evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const {
    long long lVal = left->evaluate(engine, myRow, myCol);
    long long rVal = right->evaluate(engine, myRow, myCol);

    if (op == "+") return lVal + rVal;
    if (op == "-") return lVal - rVal;
    if (op == "*") return lVal * rVal;
    if (op == "/") {
        if (rVal == 0) throw EvaluationException("Division by zero");
        return lVal / rVal;
    }
    if (op == "%") {
        if (rVal == 0) throw EvaluationException("Modulo by zero");
        return lVal % rVal;
    }
    if (op == "==") return lVal == rVal ? 1 : 0;
    if (op == "!=") return lVal != rVal ? 1 : 0;
    if (op == "<") return lVal < rVal ? 1 : 0;
    if (op == ">") return lVal > rVal ? 1 : 0;
    throw EvaluationException("Unknown operator: " + op);
}

long long CellRefNode::evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const {
    RawAddr target = parseToRaw(address, myRow, myCol);
    auto& mutableEngine = const_cast<SpreadsheetEngine&>(engine);
    mutableEngine.registerDependency(myRow, myCol, target.r, target.c);
    return engine.getCellValue(target.r, target.c);
}

long long IfNode::evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const {
    if (condition->evaluate(engine, myRow, myCol) != 0) {
        return trueBranch->evaluate(engine, myRow, myCol);
    } else {
        return falseBranch->evaluate(engine, myRow, myCol);
    }
}

long long RangeFuncNode::evaluate(const SpreadsheetEngine& engine, int myRow, int myCol) const {
    RawAddr start = parseToRaw(startAddr, myRow, myCol);
    RawAddr end = parseToRaw(endAddr, myRow, myCol);

    int rMin = std::min(start.r, end.r), rMax = std::max(start.r, end.r);
    int cMin = std::min(start.c, end.c), cMax = std::max(start.c, end.c);

    long long sum = 0, count = 0, minV = LLONG_MAX, maxV = LLONG_MIN;
    auto& mutableEngine = const_cast<SpreadsheetEngine&>(engine);

    for (int r = rMin; r <= rMax; ++r) {
        for (int c = cMin; c <= cMax; ++c) {
            // Track every cell in the range so this one recalculates when any of them change.
            mutableEngine.registerDependency(myRow, myCol, r, c);
            if (!engine.getCellExpression(r, c).empty()) {
                long long val = engine.getCellValue(r, c);
                sum += val; count++;
                minV = std::min(minV, val); maxV = std::max(maxV, val);
            }
        }
    }

    if (funcName == "sum") return sum;
    if (funcName == "count") return count;
    if (count == 0) return 0;
    if (funcName == "min") return minV;
    if (funcName == "max") return maxV;
    if (funcName == "avg") return sum / count;
    return 0;
}