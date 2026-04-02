#include "CommandHandler.h"
#include "Exceptions.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <map>
#include <iomanip> // For pretty table formatting

void printHelp() {
    std::cout << "\n======================================================\n";
    std::cout << "               SPREADSHEET ENGINE v1.0\n";
    std::cout << "======================================================\n";
    std::cout << "COMMANDS:\n";
    std::cout << "  SET <Addr> <Expr>    : SET R1C1 10 + 5\n";
    std::cout << "  PRINT VAL <Addr>     : Shows result of one cell\n";
    std::cout << "  PRINT EXPR <Addr>    : Shows formula of one cell\n";
    std::cout << "  PRINT ALL            : Displays the current grid\n";
    std::cout << "  SAVE <filename.csv>  : Saves to CSV\n";
    std::cout << "  LOAD <filename.csv>  : Loads from CSV\n";
    std::cout << "  EXIT                 : Close the program\n";
    std::cout << "======================================================\n\n";
}

void CommandHandler::run() {
    printHelp();
    std::string line;
    while (running) {
        std::cout << "Enter command > ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        try {
            if (line == "PRINT ALL" || line == "print all") handlePrintAll();
            else if (line.find("SET ") == 0 || line.find("set ") == 0) handleSet(line.substr(4));
            else if (line.find("PRINT VAL ") == 0 || line.find("print val ") == 0) handlePrintVal(line.substr(10));
            else if (line.find("PRINT EXPR ") == 0 || line.find("print expr ") == 0) handlePrintExpr(line.substr(11));
            else if (line.find("SAVE ") == 0 || line.find("save ") == 0) handleSave(line.substr(5));
            else if (line.find("LOAD ") == 0 || line.find("load ") == 0) handleLoad(line.substr(5));
            else if (line == "EXIT" || line == "exit") break;
            else std::cout << "[-] Unknown command.\n";
        } catch (const std::exception& e) {
            std::cerr << "[-] Error: " << e.what() << "\n";
        }
    }
}

void CommandHandler::handlePrintAll() {
    const auto& grid = engine.getAllCells();
    if (grid.empty()) {
        std::cout << "[!] Spreadsheet is empty.\n";
        return;
    }

    int minR = INT_MAX, maxR = INT_MIN, minC = INT_MAX, maxC = INT_MIN;
    for (const auto& [addr, cell] : grid) {
        minR = std::min(minR, addr.row);
        maxR = std::max(maxR, addr.row);
        minC = std::min(minC, addr.col);
        maxC = std::max(maxC, addr.col);
    }

    std::cout << "\n--- Current Grid View ---\n\n    ";
    for (int c = minC; c <= maxC; ++c) std::cout << std::setw(10) << "C" + std::to_string(c);
    std::cout << "\n";

    for (int r = minR; r <= maxR; ++r) {
        std::cout << std::setw(4) << "R" + std::to_string(r);
        for (int c = minC; c <= maxC; ++c) {
            std::cout << std::setw(10) << engine.getCellValue(r, c);
        }
        std::cout << "\n";
    }
    std::cout << "\n-------------------------\n";
}


void CommandHandler::handleSet(const std::string& args) {
    std::stringstream ss(args);
    std::string addrStr, formula;
    ss >> addrStr;
    std::getline(ss, formula);
    size_t cPos = addrStr.find('C');
    int r = std::stoi(addrStr.substr(1, cPos - 1));
    int c = std::stoi(addrStr.substr(cPos + 1));
    engine.setCell(r, c, formula);
    std::cout << "[+] Cell " << addrStr << " updated.\n";
}

void CommandHandler::handleSave(const std::string& filename) {
    std::ofstream file(filename);
    std::map<CellAddress, std::string> sorted;
    for (const auto& [addr, cell] : engine.getAllCells()) sorted[addr] = cell->rawFormula;
    for (const auto& [addr, formula] : sorted) file << "R" << addr.row << "C" << addr.col << "," << formula << "\n";
    std::cout << "[+] Saved to " << filename << "\n";
}

void CommandHandler::handleLoad(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) return;
    std::string line;
    while (std::getline(file, line)) {
        size_t comma = line.find(',');
        std::string addr = line.substr(0, comma), form = line.substr(comma + 1);
        size_t cPos = addr.find('C');
        engine.setCell(std::stoi(addr.substr(1, cPos - 1)), std::stoi(addr.substr(cPos + 1)), form);
    }
    std::cout << "[+] Loaded " << filename << "\n";
}

void CommandHandler::handlePrintVal(const std::string& args) {
    size_t cPos = args.find('C');
    int r = std::stoi(args.substr(1, cPos - 1)), c = std::stoi(args.substr(cPos + 1));
    std::cout << "Value: " << engine.getCellValue(r, c) << "\n";
}

void CommandHandler::handlePrintExpr(const std::string& args) {
    size_t cPos = args.find('C');
    int r = std::stoi(args.substr(1, cPos - 1)), c = std::stoi(args.substr(cPos + 1));
    std::cout << "Formula: " << engine.getCellExpression(r, c) << "\n";
}