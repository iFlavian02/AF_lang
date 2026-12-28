#ifndef ERROR_HANDLER_HPP
#define ERROR_HANDLER_HPP

class Compiler;

void yyerror(Compiler& compiler, const char* msg);
void yyerror(const char* msg);
int getSyntaxErrorCount();

#endif
