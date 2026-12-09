cmake_minimum_required(VERSION 3.14)

project(SpreadsheetEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(engine STATIC
        src/core/Spreadsheet.cpp
        src/core/Lexer.cpp
        src/core/AST.cpp
        src/core/Parser.cpp
        src/core/CommandHandler.cpp
)

add_executable(spreadsheet src/main.cpp)
target_link_libraries(spreadsheet engine)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests engine)
add_test(NAME engine_tests COMMAND tests)
