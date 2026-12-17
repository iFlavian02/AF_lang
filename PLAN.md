Step 1: Project Scaffold, Error Reporter & Build System
Deliverables:

Create directories: src/, build/, tests/valid/, tests/invalid/, scripts/, docs/.

src/ErrorHandler.hpp and src/ErrorHandler.cpp:

Declare and implement void yyerror(const char* msg); printing the line number (yylineno), offending token (yytext), and error message to stderr, incrementing a syntax error counter.

Expose int getSyntaxErrorCount();.

src/main.cpp:

Accept input filename via argv[1], assign yyin, invoke yyparse(), print OK and return 0 if parse succeeds with 0 errors, otherwise return 1.

Makefile:

Generate build/parser.tab.cpp and build/parser.tab.hpp with bison -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr -o build/parser.tab.cpp src/parser.y.

Generate build/lex.yy.cpp with flex -o build/lex.yy.cpp src/lexer.l.

Compile and link build/lang with g++ -std=c++17 -Wall -Wextra -Isrc -Ibuild.

Include clean and test targets.

Verification Conditions:

g++ -std=c++17 -Wall -Wextra -fsyntax-only src/ErrorHandler.cpp exits 0 with no warnings.

All required directories and Makefile exist.

Step 2: Conflict-Free Bison Grammar (src/parser.y)
Deliverables:

Define all tokens (RECORD, VAR, FUNC, RUN, TABLE, INT_TYPE, FLOAT_TYPE, STRING_TYPE, BOOL_TYPE, VOID_TYPE, IF, ELSE, FOREACH, IN, RETURN, PRINT, SHOW, INSERT, INTO, UPDATE, SET, DELETE, SELECT, FROM, WHERE, TRUE_LIT, FALSE_LIT, INT_LIT, FLOAT_LIT, STRING_LIT, ID, ASSIGN, ARROW, EQ, NEQ, LE, GE, LT, GT, AND, OR, NOT, PLUS, MINUS, MUL, DIV, MOD, punctuation).

Declare precedence from lowest to highest:

%left OR

%left AND

%nonassoc EQ NEQ

%nonassoc LT LE GT GE

%left PLUS MINUS

%left MUL DIV MOD

%right NOT UMINUS

Implement grammar rules enforcing every Part I constraint:

program : global_decl_list run_block ; (record_def, global var_decl, func_def in any order; exactly one run block; no nested functions or local records).

record_def : RECORD ID LBRACE field_decl_list RBRACE ;

type : INT_TYPE | FLOAT_TYPE | STRING_TYPE | BOOL_TYPE | ID | TABLE LT ID GT ;

func_def : FUNC ID LPAREN param_list_opt RPAREN ARROW return_type LBRACE decl_list stmt_list RBRACE ;

run_block : RUN LBRACE decl_list stmt_list RBRACE ;

decl_list strictly precedes stmt_list; if, else, and foreach blocks accept stmt_list only (no declarations inside).

lvalue : ID | lvalue DOT ID ; (use lvalue ASSIGN expr SEMICOLON and lvalue ASSIGN select_query SEMICOLON to avoid ID-prefix shift/reduce conflicts).

Record literal in expr: ID LBRACE field_init_list RBRACE.

Statements: if (...) { ... } [else { ... }], foreach (ID in ID) { ... }, assignments, function call statements, return [expr];, Print(expr);, Show(expr);, insert into ID expr;, update ID set update_list [where expr];, delete from ID [where expr];, select from ID (id_list) [where expr];.

Zero C++ function definitions in src/parser.y.

Verification Conditions:

bison -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr -o build/parser.tab.cpp src/parser.y exits 0 with empty stderr (0 shift/reduce, 0 reduce/reduce, 0 unused rules/tokens).

build/parser.tab.hpp and build/parser.tab.cpp are generated.

Step 3: Flex Lexer (src/lexer.l) & Full Build
Deliverables:

%option noyywrap yylineno and #include "parser.tab.hpp".

Match all keywords before ID ([a-zA-Z_][a-zA-Z0-9_]*).

Match multi-char operators (->, ==, !=, <=, >=, &&, ||) before single-char operators.

Match unsigned FLOAT_LIT ([0-9]+\.[0-9]+) before INT_LIT ([0-9]+). Do not include leading - in numeric literals so unary/binary subtraction stays unambiguous.

Match STRING_LIT (\"([^\"\\\n]|\\.)*\").

Ignore whitespace ([ \t\r\n]+).

Catch-all rule . reporting unknown character + yylineno via yyerror and returning an invalid token so parsing fails cleanly.

Verification Conditions:

make clean && make exits 0 with zero compiler/Flex/Bison warnings.

Running ./build/lang on a minimal valid file (run { }) exits 0 and prints OK.

Running ./build/lang on a file containing @ exits 1 and reports line 1 with the offending character on stderr.

Step 4: Automated Syntax Test Suite (tests/ & scripts/test_syntax.sh)
Deliverables:
Create focused test programs covering every positive and negative requirement:

Valid (tests/valid/ — must exit 0):

01_types_records_tables.lang: primitives, global records, table<Record>, record literals, nested/simple r.field access.

02_expressions_precedence.lang: arithmetic, unary minus, boolean (&&, ||, !), comparisons, parenthesized expressions.

03_control_and_funcs.lang: global functions (0, 1, multiple params; void & typed return), calls in expressions & statements, if, if/else, foreach (r in t) { ... }.

04_queries_and_builtins.lang: insert (var & record literal), update (with/without where, multi-field), delete (with/without where), select (standalone & assigned to table var, with/without where), Print(expr), Show(t).

05_full_program.lang: complete end-to-end sample combining all features.

Invalid (tests/invalid/ — must exit 1 with line number on stderr):

01_decl_after_stmt_run.lang: var placed after a statement inside run.

02_decl_after_stmt_func.lang: var placed after a statement inside a function.

03_decl_inside_if.lang: var declared inside an if block.

04_decl_inside_foreach.lang: var declared inside a foreach block.

05_nested_func.lang: func defined inside another func.

06_local_record.lang: record defined inside run or func.

07_missing_run.lang: program with no run block.

08_two_run_blocks.lang: duplicate run blocks.

09_bad_lexer_char.lang: illegal token character (e.g., $ or @).

10_missing_braces_if.lang: braceless if (true) Print(1);.

scripts/test_syntax.sh: Runs ./build/lang on every file in tests/valid/ (asserts exit 0) and tests/invalid/ (asserts exit 1 and non-empty stderr containing a line number). Wire it to make test.

Verification Conditions:

make test exits 0 with 15/15 tests passing (5/5 valid accepted, 10/10 invalid rejected with line numbers).

Step 5: Rubric Compliance Audit & Presentation Notes
Deliverables:

Run a static compliance check across src/.

Create docs/phase1_qa.md summarizing short, crisp answers for live presentation questions:

Why the grammar has 0 shift/reduce and 0 reduce/reduce conflicts (mandatory braces for if/else, lvalue unification before =, table-first queries, distinct leading keywords).

How %left/%right/%nonassoc and %prec UMINUS resolve expression ambiguity in Bison's LALR(1) tables.

How decl_list stmt_list enforces grouped declarations in LALR(1) using VAR vs statement start tokens.

Why - is excluded from numeric regexes in Flex.

How to safely add a new operator or statement live during grading without introducing conflicts.

Verification Conditions:

Comment check passes (empty output):grep -rnE '//|/\*|\*/' src/ returns exit code 1 (zero matches).

Function-in-.y check: manual/regex verification that src/parser.y contains no C++ function definitions outside grammar action braces.

Clean rebuild + full test pass:make clean && make && make test exits 0.

docs/phase1_qa.md exists and covers all 5 defense topics.
