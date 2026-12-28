#include "Compiler.hpp"
#include "ErrorHandler.hpp"
#include "parser.tab.hpp"

#include <cstdio>
#include <iostream>

extern FILE* yyin;
extern int yylex_destroy();

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    FILE* file = std::fopen(argv[1], "r");
    if (file == nullptr) {
        std::cerr << "Error: cannot open file '" << argv[1] << "'\n";
        return 1;
    }

    Compiler compiler;
    yyin = file;
    int parseResult = yyparse(compiler);
    std::fclose(file);
    yylex_destroy();

    if (parseResult == 0 &&
        getSyntaxErrorCount() == 0 &&
        compiler.getSyntaxErrorCount() == 0 &&
        compiler.getSemanticErrorCount() == 0 &&
        !compiler.hasRuntimeError()) {
        return 0;
    }

    return 1;
}
