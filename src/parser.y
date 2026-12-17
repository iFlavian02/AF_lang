%{
#include "ErrorHandler.hpp"

int yylex();
%}

%define parse.error detailed

%token RECORD "'record'" VAR "'var'" FUNC "'func'" RUN "'run'" TABLE "'table'"
%token INT_TYPE "'int'" FLOAT_TYPE "'float'" STRING_TYPE "'string'" BOOL_TYPE "'bool'" VOID_TYPE "'void'"
%token IF "'if'" ELSE "'else'" FOREACH "'foreach'" IN "'in'" RETURN "'return'" PRINT "'Print'" SHOW "'Show'"
%token INSERT "'insert'" INTO "'into'" UPDATE "'update'" SET "'set'" DELETE "'delete'" SELECT "'select'" FROM "'from'" WHERE "'where'"
%token TRUE_LIT "'true'" FALSE_LIT "'false'" INT_LIT "integer literal" FLOAT_LIT "float literal" STRING_LIT "string literal" ID "identifier"
%token ASSIGN "'='" ARROW "'->'" EQ "'=='" NEQ "'!='" LE "'<='" GE "'>='" LT "'<'" GT "'>'" AND "'&&'" OR "'||'" NOT "'!'" PLUS "'+'" MINUS "'-'" MUL "'*'" DIV "'/'" MOD "'%'"
%token LBRACE "'{'" RBRACE "'}'" LPAREN "'('" RPAREN "')'" SEMICOLON "';'" COLON "':'" COMMA "','" DOT "'.'"

%left OR
%left AND
%nonassoc EQ NEQ
%nonassoc LT LE GT GE
%left PLUS MINUS
%left MUL DIV MOD
%right NOT UMINUS

%%

program
    : global_decl_list run_block
    ;

global_decl_list
    :
    | global_decl_list global_decl
    ;

global_decl
    : record_def
    | var_decl
    | func_def
    ;

record_def
    : RECORD ID LBRACE field_decl_list RBRACE
    ;

field_decl_list
    : field_decl
    | field_decl_list field_decl
    ;

field_decl
    : ID COLON type SEMICOLON
    ;

type
    : INT_TYPE
    | FLOAT_TYPE
    | STRING_TYPE
    | BOOL_TYPE
    | ID
    | TABLE LT ID GT
    ;

return_type
    : type
    | VOID_TYPE
    ;

var_decl
    : VAR ID COLON type SEMICOLON
    | VAR ID COLON type ASSIGN expr SEMICOLON
    | VAR ID COLON type ASSIGN select_query SEMICOLON
    ;

func_def
    : FUNC ID LPAREN param_list_opt RPAREN ARROW return_type LBRACE decl_list stmt_list RBRACE
    ;

param_list_opt
    :
    | param_list
    ;

param_list
    : param
    | param_list COMMA param
    ;

param
    : ID COLON type
    ;

run_block
    : RUN LBRACE decl_list stmt_list RBRACE
    ;

decl_list
    :
    | decl_list var_decl
    ;

stmt_list
    :
    | stmt_list stmt
    ;

stmt
    : if_stmt
    | foreach_stmt
    | lvalue ASSIGN expr SEMICOLON
    | lvalue ASSIGN select_query SEMICOLON
    | func_call SEMICOLON
    | RETURN SEMICOLON
    | RETURN expr SEMICOLON
    | PRINT LPAREN expr RPAREN SEMICOLON
    | SHOW LPAREN expr RPAREN SEMICOLON
    | INSERT INTO ID expr SEMICOLON
    | UPDATE ID SET update_list where_clause_opt SEMICOLON
    | DELETE FROM ID where_clause_opt SEMICOLON
    | select_query SEMICOLON
    ;

if_stmt
    : IF LPAREN expr RPAREN LBRACE stmt_list RBRACE
    | IF LPAREN expr RPAREN LBRACE stmt_list RBRACE ELSE LBRACE stmt_list RBRACE
    ;

foreach_stmt
    : FOREACH LPAREN ID IN ID RPAREN LBRACE stmt_list RBRACE
    ;

lvalue
    : ID
    | lvalue DOT ID
    ;

func_call
    : ID LPAREN arg_list_opt RPAREN
    ;

arg_list_opt
    :
    | arg_list
    ;

arg_list
    : expr
    | arg_list COMMA expr
    ;

update_list
    : update_item
    | update_list COMMA update_item
    ;

update_item
    : ID ASSIGN expr
    ;

select_query
    : SELECT FROM ID LPAREN id_list RPAREN where_clause_opt
    ;

id_list
    : ID
    | id_list COMMA ID
    ;

where_clause_opt
    :
    | WHERE expr
    ;

field_init_list
    : field_init
    | field_init_list COMMA field_init
    ;

field_init
    : ID COLON expr
    ;

expr
    : expr OR expr
    | expr AND expr
    | expr EQ expr
    | expr NEQ expr
    | expr LT expr
    | expr LE expr
    | expr GT expr
    | expr GE expr
    | expr PLUS expr
    | expr MINUS expr
    | expr MUL expr
    | expr DIV expr
    | expr MOD expr
    | NOT expr
    | MINUS expr %prec UMINUS
    | LPAREN expr RPAREN
    | INT_LIT
    | FLOAT_LIT
    | STRING_LIT
    | TRUE_LIT
    | FALSE_LIT
    | lvalue
    | func_call
    | ID LBRACE field_init_list RBRACE
    ;

%%
