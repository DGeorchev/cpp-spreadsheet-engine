cmake_minimum_required(VERSION 3.14)


project(SpreadsheetEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(spreadsheet src/main.cpp
        include/Exceptions.h
        src/core/Spreadsheet.cpp
        include/Lexer.h
        src/core/Lexer.cpp
        include/AST.h
        src/core/AST.cpp
        include/Parser.h
        src/core/Parser.cpp
        include/CommandHandler.h
        src/core/CommandHandler.cpp
)
