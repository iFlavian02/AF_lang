%option noyywrap yylineno nounput noinput

%{
#include "ErrorHandler.hpp"
#include "parser.tab.hpp"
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
"true"                      { return TRUE_LIT; }
"false"                     { return FALSE_LIT; }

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

[0-9]+\.[0-9]+              { return FLOAT_LIT; }
[0-9]+                      { return INT_LIT; }
\"([^\"\\\n]|\\.)*\"        { return STRING_LIT; }
[a-zA-Z_][a-zA-Z0-9_]*      { return ID; }

[ \t\r\n]+                  { }

.                           { yyerror("unknown character"); return YYerror; }

%%
