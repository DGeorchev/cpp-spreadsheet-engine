#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <string>
#include "Spreadsheet.h"

class CommandHandler {
    SpreadsheetEngine& engine;
    bool running;

    void handleSet(const std::string& args);
    void handlePrintVal(const std::string& args);
    void handlePrintExpr(const std::string& args);
    void handleSave(const std::string& filename);
    void handleLoad(const std::string& filename);
    void handlePrintAll();

public:
    explicit CommandHandler(SpreadsheetEngine& e) : engine(e), running(true) {}
    void run();
};

#endif