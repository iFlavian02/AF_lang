%code requires {
#include <string>
#include <vector>

class Compiler;
class ASTNode;
struct TypeInfo;
struct FieldInit;
struct ParamInfo;
}

%{
#include "AST.hpp"
#include "Compiler.hpp"
#include "ErrorHandler.hpp"
#include "Types.hpp"

#include <string>
#include <vector>

int yylex();
extern int yylineno;
%}

%parse-param { Compiler& compiler }
%define parse.error detailed

%union {
    std::string* strVal;
    TypeInfo* typeVal;
    ASTNode* nodeVal;
    std::vector<ASTNode*>* nodeListVal;
    std::vector<std::string>* strListVal;
    std::vector<FieldInit>* fieldInitListVal;
    FieldInit* fieldInitVal;
}

%destructor { delete $$; } <strVal> <typeVal> <nodeVal> <strListVal>
%destructor { Compiler::freeNodes($$); } <nodeListVal>
%destructor { Compiler::freeFieldInit($$); } <fieldInitVal>
%destructor { Compiler::freeFieldInits($$); } <fieldInitListVal>

%token RECORD "'record'" VAR "'var'" FUNC "'func'" RUN "'run'" TABLE "'table'"
%token INT_TYPE "'int'" FLOAT_TYPE "'float'" STRING_TYPE "'string'" BOOL_TYPE "'bool'" VOID_TYPE "'void'"
%token IF "'if'" ELSE "'else'" FOREACH "'foreach'" IN "'in'" RETURN "'return'" PRINT "'Print'" SHOW "'Show'"
%token INSERT "'insert'" INTO "'into'" UPDATE "'update'" SET "'set'" DELETE "'delete'" SELECT "'select'" FROM "'from'" WHERE "'where'"
%token <strVal> TRUE_LIT "'true'" FALSE_LIT "'false'" INT_LIT "integer literal" FLOAT_LIT "float literal" STRING_LIT "string literal" ID "identifier"
%token ASSIGN "'='" ARROW "'->'" EQ "'=='" NEQ "'!='" LE "'<='" GE "'>='" LT "'<'" GT "'>'" AND "'&&'" OR "'||'" NOT "'!'" PLUS "'+'" MINUS "'-'" MUL "'*'" DIV "'/'" MOD "'%'"
%token LBRACE "'{'" RBRACE "'}'" LPAREN "'('" RPAREN "')'" SEMICOLON "';'" COLON "':'" COMMA "','" DOT "'.'"

%type <nodeListVal> global_decl_list run_block decl_list stmt_list arg_list_opt arg_list update_list
%type <nodeVal> global_decl var_decl stmt lvalue func_call update_item select_query where_clause_opt expr
%type <typeVal> type return_type
%type <strListVal> id_list
%type <fieldInitListVal> field_init_list
%type <fieldInitVal> field_init

%left OR
%left AND
%nonassoc EQ NEQ
%nonassoc LT LE GT GE
%left PLUS MINUS
%left MUL DIV MOD
%right NOT UMINUS

%%

program
    : global_decl_list run_block { compiler.finishProgram($1, $2); }
    ;

global_decl_list
    : { $$ = Compiler::makeNodeList(); }
    | global_decl_list global_decl { $$ = Compiler::appendNode($1, $2); }
    ;

global_decl
    : record_def { $$ = nullptr; }
    | var_decl { $$ = $1; }
    | func_def { $$ = nullptr; }
    ;

record_def
    : RECORD ID LBRACE { compiler.enterRecordScope(*$2, yylineno); } field_decl_list RBRACE { compiler.finishRecordScope($2); }
    ;

field_decl_list
    : field_decl
    | field_decl_list field_decl
    ;

field_decl
    : ID COLON type SEMICOLON { compiler.addRecordField($1, $3, yylineno); }
    ;

type
    : INT_TYPE { $$ = Compiler::makeType(TypeInfo::makeInt()); }
    | FLOAT_TYPE { $$ = Compiler::makeType(TypeInfo::makeFloat()); }
    | STRING_TYPE { $$ = Compiler::makeType(TypeInfo::makeString()); }
    | BOOL_TYPE { $$ = Compiler::makeType(TypeInfo::makeBool()); }
    | ID { $$ = Compiler::makeRecordType($1); }
    | TABLE LT ID GT { $$ = Compiler::makeTableType($3); }
    ;

return_type
    : type { $$ = $1; }
    | VOID_TYPE { $$ = Compiler::makeType(TypeInfo::makeVoid()); }
    ;

var_decl
    : VAR ID COLON type SEMICOLON { $$ = compiler.declareVar($2, $4, nullptr, yylineno); }
    | VAR ID COLON type ASSIGN expr SEMICOLON { $$ = compiler.declareVar($2, $4, $6, yylineno); }
    | VAR ID COLON type ASSIGN select_query SEMICOLON { $$ = compiler.declareVar($2, $4, $6, yylineno); }
    ;

func_def
    : FUNC ID LPAREN { compiler.beginFunc(*$2, yylineno); } param_list_opt RPAREN ARROW return_type LBRACE { compiler.finalizeFunc(*$8, yylineno); } decl_list stmt_list RBRACE { compiler.finishFunc($2, $8, $11, $12); }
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
    : ID COLON type { compiler.addFuncParam($1, $3, yylineno); }
    ;

run_block
    : RUN LBRACE { compiler.enterRunScope(); } decl_list stmt_list RBRACE { $$ = compiler.finishRunBlock($4, $5); }
    ;

decl_list
    : { $$ = Compiler::makeNodeList(); }
    | decl_list var_decl { $$ = Compiler::appendNode($1, $2); }
    ;

stmt_list
    : { $$ = Compiler::makeNodeList(); }
    | stmt_list stmt { $$ = Compiler::appendNode($1, $2); }
    ;

stmt
    : if_stmt { $$ = nullptr; }
    | foreach_stmt { $$ = nullptr; }
    | lvalue ASSIGN expr SEMICOLON { $$ = compiler.makeAssignNode($1, $3, yylineno); }
    | lvalue ASSIGN select_query SEMICOLON { $$ = compiler.makeAssignNode($1, $3, yylineno); }
    | func_call SEMICOLON { $$ = Compiler::discardNode($1); }
    | RETURN SEMICOLON { $$ = compiler.checkReturnAndDiscard(nullptr, yylineno); }
    | RETURN expr SEMICOLON { $$ = compiler.checkReturnAndDiscard($2, yylineno); }
    | PRINT LPAREN expr RPAREN SEMICOLON { $$ = compiler.makePrintNode($3, yylineno); }
    | SHOW LPAREN expr RPAREN SEMICOLON { $$ = compiler.makeShowNode($3, yylineno); }
    | INSERT INTO ID expr SEMICOLON { $$ = compiler.makeInsertNode($3, $4, yylineno); }
    | UPDATE ID { compiler.enterQueryScope("update", *$2, yylineno); } SET update_list where_clause_opt SEMICOLON { $$ = compiler.finishUpdate($2, $5, $6, yylineno); }
    | DELETE FROM ID { compiler.enterQueryScope("delete", *$3, yylineno); } where_clause_opt SEMICOLON { $$ = compiler.finishDelete($3, $5, yylineno); }
    | select_query SEMICOLON { $$ = $1; }
    ;

if_stmt
    : IF LPAREN expr RPAREN LBRACE stmt_list RBRACE { compiler.finishIf($3, $6, nullptr, yylineno); }
    | IF LPAREN expr RPAREN LBRACE stmt_list RBRACE ELSE LBRACE stmt_list RBRACE { compiler.finishIf($3, $6, $10, yylineno); }
    ;

foreach_stmt
    : FOREACH LPAREN ID IN ID RPAREN { compiler.checkForeach(*$3, *$5, yylineno); } LBRACE stmt_list RBRACE { compiler.finishForeach($3, $5, $9); }
    ;

lvalue
    : ID { $$ = compiler.makeIdNode($1, yylineno); }
    | lvalue DOT ID { $$ = compiler.makeFieldAccessNode($1, $3, yylineno); }
    ;

func_call
    : ID LPAREN arg_list_opt RPAREN { $$ = compiler.checkFuncCall($1, $3, yylineno); }
    ;

arg_list_opt
    : { $$ = Compiler::makeNodeList(); }
    | arg_list { $$ = $1; }
    ;

arg_list
    : expr { $$ = Compiler::makeNodeList($1); }
    | arg_list COMMA expr { $$ = Compiler::appendNode($1, $3); }
    ;

update_list
    : update_item { $$ = Compiler::makeNodeList($1); }
    | update_list COMMA update_item { $$ = Compiler::appendNode($1, $3); }
    ;

update_item
    : ID ASSIGN expr { $$ = compiler.makeUpdateFieldNode($1, $3, yylineno); }
    ;

select_query
    : SELECT FROM ID { compiler.enterQueryScope("select", *$3, yylineno); } LPAREN id_list RPAREN where_clause_opt { $$ = compiler.finishSelect($3, $6, $8, yylineno); }
    ;

id_list
    : ID { $$ = Compiler::makeStringList($1); }
    | id_list COMMA ID { $$ = Compiler::appendString($1, $3); }
    ;

where_clause_opt
    : { $$ = nullptr; }
    | WHERE expr { $$ = $2; }
    ;

field_init_list
    : field_init { $$ = Compiler::makeFieldInitList($1); }
    | field_init_list COMMA field_init { $$ = Compiler::appendFieldInit($1, $3); }
    ;

field_init
    : ID COLON expr { $$ = Compiler::makeFieldInit($1, $3, yylineno); }
    ;

expr
    : expr OR expr { $$ = compiler.makeBinaryOpNode("||", $1, $3, yylineno); }
    | expr AND expr { $$ = compiler.makeBinaryOpNode("&&", $1, $3, yylineno); }
    | expr EQ expr { $$ = compiler.makeBinaryOpNode("==", $1, $3, yylineno); }
    | expr NEQ expr { $$ = compiler.makeBinaryOpNode("!=", $1, $3, yylineno); }
    | expr LT expr { $$ = compiler.makeBinaryOpNode("<", $1, $3, yylineno); }
    | expr LE expr { $$ = compiler.makeBinaryOpNode("<=", $1, $3, yylineno); }
    | expr GT expr { $$ = compiler.makeBinaryOpNode(">", $1, $3, yylineno); }
    | expr GE expr { $$ = compiler.makeBinaryOpNode(">=", $1, $3, yylineno); }
    | expr PLUS expr { $$ = compiler.makeBinaryOpNode("+", $1, $3, yylineno); }
    | expr MINUS expr { $$ = compiler.makeBinaryOpNode("-", $1, $3, yylineno); }
    | expr MUL expr { $$ = compiler.makeBinaryOpNode("*", $1, $3, yylineno); }
    | expr DIV expr { $$ = compiler.makeBinaryOpNode("/", $1, $3, yylineno); }
    | expr MOD expr { $$ = compiler.makeBinaryOpNode("%", $1, $3, yylineno); }
    | NOT expr { $$ = compiler.makeUnaryOpNode("!", $2, yylineno); }
    | MINUS expr %prec UMINUS { $$ = compiler.makeUnaryOpNode("-", $2, yylineno); }
    | LPAREN expr RPAREN { $$ = $2; }
    | INT_LIT { $$ = compiler.makeConstNode(TypeInfo::makeInt(), $1, yylineno); }
    | FLOAT_LIT { $$ = compiler.makeConstNode(TypeInfo::makeFloat(), $1, yylineno); }
    | STRING_LIT { $$ = compiler.makeConstNode(TypeInfo::makeString(), $1, yylineno); }
    | TRUE_LIT { $$ = compiler.makeConstNode(TypeInfo::makeBool(), $1, yylineno); }
    | FALSE_LIT { $$ = compiler.makeConstNode(TypeInfo::makeBool(), $1, yylineno); }
    | lvalue { $$ = $1; }
    | func_call { $$ = $1; }
    | ID LBRACE field_init_list RBRACE { $$ = compiler.makeRecordLitNode($1, $3, yylineno); }
    ;

%%
