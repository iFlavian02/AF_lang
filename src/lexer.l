%option noyywrap yylineno nounput noinput

%{
#include "ErrorHandler.hpp"
#include "parser.tab.hpp"

#include <cstddef>
#include <string>

static std::string* unescapeString(const char* text, int len) {
    auto* result = new std::string();
    if (len < 2) {
        return result;
    }
    result->reserve(static_cast<std::size_t>(len - 2));
    for (int i = 1; i < len - 1; ++i) {
        if (text[i] == '\\' && i + 1 < len - 1) {
            ++i;
            switch (text[i]) {
                case 'n':
                    result->push_back('\n');
                    break;
                case 't':
                    result->push_back('\t');
                    break;
                case 'r':
                    result->push_back('\r');
                    break;
                case '"':
                    result->push_back('"');
                    break;
                case '\\':
                    result->push_back('\\');
                    break;
                default:
                    result->push_back(text[i]);
                    break;
            }
        } else {
            result->push_back(text[i]);
        }
    }
    return result;
}
%}

%%

"record"                    { return RECORD; }
"var"                       { return VAR; }
"func"                      { return FUNC; }
"run"                       { return RUN; }
"table"                     { return TABLE; }
"int"                       { return INT_TYPE; }
"float"                     { return FLOAT_TYPE; }
"string"                    { return STRING_TYPE; }
"bool"                      { return BOOL_TYPE; }
"void"                      { return VOID_TYPE; }
"if"                        { return IF; }
"else"                      { return ELSE; }
"foreach"                   { return FOREACH; }
"in"                        { return IN; }
"return"                    { return RETURN; }
"Print"                     { return PRINT; }
"Show"                      { return SHOW; }
"insert"                    { return INSERT; }
"into"                      { return INTO; }
"update"                    { return UPDATE; }
"set"                       { return SET; }
"delete"                    { return DELETE; }
"select"                    { return SELECT; }
"from"                      { return FROM; }
"where"                     { return WHERE; }
"true"                      { yylval.strVal = new std::string("true"); return TRUE_LIT; }
"false"                     { yylval.strVal = new std::string("false"); return FALSE_LIT; }

"->"                        { return ARROW; }
"=="                        { return EQ; }
"!="                        { return NEQ; }
"<="                        { return LE; }
">="                        { return GE; }
"&&"                        { return AND; }
"||"                        { return OR; }

"="                         { return ASSIGN; }
"<"                         { return LT; }
">"                         { return GT; }
"!"                         { return NOT; }
"+"                         { return PLUS; }
"-"                         { return MINUS; }
"*"                         { return MUL; }
"/"                         { return DIV; }
"%"                         { return MOD; }

"{"                         { return LBRACE; }
"}"                         { return RBRACE; }
"("                         { return LPAREN; }
")"                         { return RPAREN; }
";"                         { return SEMICOLON; }
":"                         { return COLON; }
","                         { return COMMA; }
"."                         { return DOT; }

[0-9]+\.[0-9]+              { yylval.strVal = new std::string(yytext); return FLOAT_LIT; }
[0-9]+                      { yylval.strVal = new std::string(yytext); return INT_LIT; }
\"([^\"\\\n]|\\.)*\"        { yylval.strVal = unescapeString(yytext, yyleng); return STRING_LIT; }
[a-zA-Z_][a-zA-Z0-9_]*      { yylval.strVal = new std::string(yytext); return ID; }

[ \t\r\n]+                  { }

.                           { yyerror("unknown character"); return YYerror; }

%%
