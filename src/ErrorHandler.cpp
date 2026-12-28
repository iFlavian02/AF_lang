#include "ErrorHandler.hpp"

#include "Compiler.hpp"

#include <iostream>

extern int yylineno;
extern char* yytext;

static int syntaxErrorCount = 0;

void yyerror(const char* msg) {
    ++syntaxErrorCount;
    const char* token = (yytext == nullptr || yytext[0] == '\0') ? "EOF" : yytext;
    const char* message = (msg == nullptr) ? "syntax error" : msg;
    std::cerr << "Error at line " << yylineno << " near '" << token << "': " << message << '\n';
}

void yyerror(Compiler& compiler, const char* msg) {
    compiler.recordSyntaxError();
    yyerror(msg);
}

int getSyntaxErrorCount() {
    return syntaxErrorCount;
}
