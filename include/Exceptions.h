#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>


class SpreadsheetException : public std::runtime_error {
public:
    explicit SpreadsheetException(const std::string& message)
        : std::runtime_error(message) {}
};

class ParseException : public SpreadsheetException {
public:
    explicit ParseException(const std::string& message)
        : SpreadsheetException("Parse Error: " + message) {}
};

class EvaluationException : public SpreadsheetException {
public:
    explicit EvaluationException(const std::string& message)
        : SpreadsheetException("Evaluation Error: " + message) {}
};

#endif //EXCEPTIONS_H