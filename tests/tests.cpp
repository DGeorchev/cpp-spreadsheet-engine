// Small hand-rolled test runner, so the project has no dependencies.
// Build with CMake and run `ctest`, or just run the `tests` binary.

#include "Exceptions.h"
#include "Lexer.h"
#include "Parser.h"
#include "Spreadsheet.h"

#include <iostream>
#include <string>

static int failures = 0;
static int checks = 0;

#define CHECK_EQ(actual, expected)                                                   \
    do {                                                                             \
        ++checks;                                                                    \
        auto a = (actual);                                                           \
        auto e = (expected);                                                         \
        if (!(a == e)) {                                                             \
            ++failures;                                                              \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  " << #actual   \
                      << " was " << a << ", expected " << e << "\n";                 \
        }                                                                            \
    } while (0)

#define CHECK_THROWS(ExceptionType, statement)                                       \
    do {                                                                             \
        ++checks;                                                                    \
        bool threw = false;                                                          \
        try { statement; } catch (const ExceptionType&) { threw = true; }            \
        if (!threw) {                                                                \
            ++failures;                                                              \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "              \
                      << #statement << " did not throw " << #ExceptionType << "\n";  \
        }                                                                            \
    } while (0)

void testLexer() {
    auto tokens = Lexer::tokenize("sum(R1C1:R3C1) + 42");
    // sum ( R1C1 : R3C1 ) + 42 EOF
    CHECK_EQ(tokens.size(), size_t(9));
    CHECK_EQ(static_cast<int>(tokens[0].type), static_cast<int>(TokenType::Function));
    CHECK_EQ(static_cast<int>(tokens[2].type), static_cast<int>(TokenType::CellRef));
    CHECK_EQ(tokens[2].value, std::string("R1C1"));
    CHECK_EQ(tokens[7].value, std::string("42"));

    auto cmp = Lexer::tokenize("1 == 2");
    CHECK_EQ(cmp[1].value, std::string("=="));

    auto relative = Lexer::tokenize("R[-1]C[0]");
    CHECK_EQ(relative.size(), size_t(2));
    CHECK_EQ(relative[0].value, std::string("R[-1]C[0]"));

    CHECK_THROWS(ParseException, Lexer::tokenize("1 + @"));
}

void testArithmetic() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "2 + 3 * 4");
    CHECK_EQ(s.getCellValue(1, 1), 14LL);

    s.setCell(1, 2, "(2 + 3) * 4");
    CHECK_EQ(s.getCellValue(1, 2), 20LL);

    s.setCell(1, 3, "17 % 5");
    CHECK_EQ(s.getCellValue(1, 3), 2LL);

    s.setCell(1, 4, "20 / 3");
    CHECK_EQ(s.getCellValue(1, 4), 6LL);

    s.setCell(1, 5, "10 - 4 - 3");
    CHECK_EQ(s.getCellValue(1, 5), 3LL);
}

void testComparisons() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "3 < 5");
    s.setCell(1, 2, "3 > 5");
    s.setCell(1, 3, "4 == 4");
    s.setCell(1, 4, "4 != 4");
    CHECK_EQ(s.getCellValue(1, 1), 1LL);
    CHECK_EQ(s.getCellValue(1, 2), 0LL);
    CHECK_EQ(s.getCellValue(1, 3), 1LL);
    CHECK_EQ(s.getCellValue(1, 4), 0LL);
}

void testReferencesAndRecalculation() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "10");
    s.setCell(1, 2, "R1C1 * 2");
    s.setCell(1, 3, "R1C2 + 1");
    CHECK_EQ(s.getCellValue(1, 2), 20LL);
    CHECK_EQ(s.getCellValue(1, 3), 21LL);

    // Changing the first cell should ripple through the whole chain.
    s.setCell(1, 1, "7");
    CHECK_EQ(s.getCellValue(1, 2), 14LL);
    CHECK_EQ(s.getCellValue(1, 3), 15LL);
}

void testRelativeReferences() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "5");
    s.setCell(2, 1, "R[-1]C[0] + 1");
    s.setCell(3, 1, "R[-1]C[0] + 1");
    CHECK_EQ(s.getCellValue(2, 1), 6LL);
    CHECK_EQ(s.getCellValue(3, 1), 7LL);
}

void testIf() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "8");
    s.setCell(1, 2, "if(R1C1 > 5, 100, 200)");
    CHECK_EQ(s.getCellValue(1, 2), 100LL);

    s.setCell(1, 1, "2");
    CHECK_EQ(s.getCellValue(1, 2), 200LL);
}

void testRangeFunctions() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "4");
    s.setCell(2, 1, "10");
    s.setCell(3, 1, "1");
    s.setCell(1, 2, "sum(R1C1:R3C1)");
    s.setCell(2, 2, "count(R1C1:R3C1)");
    s.setCell(3, 2, "min(R1C1:R3C1)");
    s.setCell(4, 2, "max(R1C1:R3C1)");
    s.setCell(5, 2, "avg(R1C1:R3C1)");
    CHECK_EQ(s.getCellValue(1, 2), 15LL);
    CHECK_EQ(s.getCellValue(2, 2), 3LL);
    CHECK_EQ(s.getCellValue(3, 2), 1LL);
    CHECK_EQ(s.getCellValue(4, 2), 10LL);
    CHECK_EQ(s.getCellValue(5, 2), 5LL);

    // A range should recalculate when one of its cells changes.
    s.setCell(2, 1, "20");
    CHECK_EQ(s.getCellValue(1, 2), 25LL);
    CHECK_EQ(s.getCellValue(4, 2), 20LL);
}

void testRangeIgnoresEmptyCells() {
    SpreadsheetEngine s;
    s.setCell(1, 1, "6");
    s.setCell(3, 1, "2");
    s.setCell(1, 2, "count(R1C1:R3C1)");
    s.setCell(2, 2, "avg(R1C1:R3C1)");
    CHECK_EQ(s.getCellValue(1, 2), 2LL);
    CHECK_EQ(s.getCellValue(2, 2), 4LL);
}

void testErrors() {
    SpreadsheetEngine s;
    CHECK_THROWS(EvaluationException, s.setCell(1, 1, "1 / 0"));
    CHECK_THROWS(EvaluationException, s.setCell(1, 1, "1 % 0"));
    CHECK_THROWS(ParseException, s.setCell(1, 1, "(1 + 2"));
    CHECK_THROWS(ParseException, s.setCell(1, 1, "1 +"));
    CHECK_THROWS(ParseException, s.setCell(1, 1, "1 2"));
    CHECK_THROWS(ParseException, s.setCell(1, 1, "if(1, 2)"));
}

void testEmptyAndMissingCells() {
    SpreadsheetEngine s;
    CHECK_EQ(s.getCellValue(9, 9), 0LL);
    CHECK_EQ(s.getCellExpression(9, 9), std::string(""));

    s.setCell(1, 1, "3 + 4");
    CHECK_EQ(s.getCellExpression(1, 1), std::string("3 + 4"));
}

int main() {
    testLexer();
    testArithmetic();
    testComparisons();
    testReferencesAndRecalculation();
    testRelativeReferences();
    testIf();
    testRangeFunctions();
    testRangeIgnoresEmptyCells();
    testErrors();
    testEmptyAndMissingCells();

    if (failures == 0) {
        std::cout << "All " << checks << " checks passed.\n";
        return 0;
    }
    std::cerr << failures << " of " << checks << " checks failed.\n";
    return 1;
}
