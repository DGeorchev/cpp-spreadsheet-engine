#include "Spreadsheet.h"
#include "CommandHandler.h"

int main() {
    SpreadsheetEngine engine;
    CommandHandler handler(engine);

    handler.run();

    return 0;
}