# Phase 2 Defense & Q&A Notes

## 1. How Mid-Rule Actions Desugar in Bison & Why They Have 0 LALR(1) Conflicts

When Bison sees a mid-rule action inside a production:

```yacc
A : α { action } β { trailing_action } ;
```

it desugars it by introducing an implicit empty (epsilon) helper nonterminal:

```yacc
$@k : /* empty */ { action } ;
A   : α $@k β { trailing_action } ;
```

Because `$@k` occupies a position on the right-hand side, symbol indices after the mid-rule action shift by `+1` in the trailing action (for example, in `UPDATE ID { ... } SET update_list where_clause_opt SEMICOLON`, `update_list` is `$5` and `where_clause_opt` is `$6`).

Mid-rule actions typically introduce LALR(1) conflicts when the prefix `α` is shared by two productions: Bison must decide whether to reduce `$@k` (committing to one rule) or shift the lookahead before knowing which alternative matches.

In `src/parser.y`, every mid-rule action sits behind a unique keyword prefix with an unambiguous lookahead:

- **Query scopes:**
  - `UPDATE ID { compiler.enterQueryScope("update", *$2, yylineno); } SET update_list where_clause_opt SEMICOLON` — unique `UPDATE ID` prefix, single valid lookahead `SET`.
  - `DELETE FROM ID { compiler.enterQueryScope("delete", *$3, yylineno); } where_clause_opt SEMICOLON` — unique `DELETE FROM ID` prefix, lookahead in `{ WHERE, SEMICOLON }`.
  - `SELECT FROM ID { compiler.enterQueryScope("select", *$3, yylineno); } LPAREN id_list RPAREN where_clause_opt` — unique `SELECT FROM ID` prefix, unconditional lookahead `LPAREN`.
- **Declaration & block scopes:**
  - `record_def`: after `RECORD ID LBRACE` (`compiler.enterRecordScope`).
  - `func_def`: after `FUNC ID LPAREN` (`compiler.beginFunc`) and after `ARROW return_type LBRACE` (`compiler.finalizeFunc`).
  - `run_block`: after `RUN LBRACE` (`compiler.enterRunScope`).
  - `foreach_stmt`: after `FOREACH LPAREN ID IN ID RPAREN` (`compiler.checkForeach`).

Each prefix belongs to exactly one rule, so Bison reduces the implicit `$@k` nonterminal immediately with 0 S/R and 0 R/R conflicts. The `Makefile` enforces this on every build with `bison -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr`.

---

## 2. How `%parse-param`, `%union`, and `%destructor` Eliminate Global AST Variables

- **Stack-local `Compiler` via `%parse-param`:** `main()` in `src/main.cpp` creates a local `Compiler compiler;` and passes it to `yyparse(compiler)`. Declaring `%parse-param { Compiler& compiler }` in `src/parser.y` wires `compiler` directly into `yyparse` and `yyerror(Compiler& compiler, const char* msg)` (`src/ErrorHandler.cpp`). No global compiler or AST variables exist; only Flex externs (`yyin`, `yylineno`, `yytext`, `yylex_destroy`) and `syntaxErrorCount` in `ErrorHandler.cpp` remain.
- **Upward AST propagation via `%union`:** `src/parser.y` declares `%union` fields `strVal`, `typeVal`, `nodeVal` (`ASTNode*`), `nodeListVal` (`std::vector<ASTNode*>*`), `strListVal`, `fieldInitListVal`, and `fieldInitVal`, bound via `%token`/`%type`. Every expression and statement rule returns its AST pointer via `$$`, and lists bubble upward through `global_decl_list` and `run_block`.
- **Single top-level consumer (`program`):**
  ```yacc
  program
      : global_decl_list run_block { compiler.finishProgram($1, $2); }
      ;
  ```
  `Compiler::finishProgram` (`src/Compiler.cpp`):
  1. Executes non-null `globalInitASTs` in `globalScope` and non-null `runStmtASTs` in `runScope` only if syntax and semantic error counts are `0`.
  2. Deletes every `ASTNode*` and both vectors immediately after evaluation.
  3. Calls `SymTable::dumpAll(allTables, "tables.txt")`.
- **Non-evaluated constructs return `nullptr`:** `if_stmt`, `foreach_stmt`, standalone `func_call`, `return`, and `func_def` bodies run their semantic checks, free temporary ASTs immediately (`finishIf`, `finishForeach`, `discardNode`, `checkReturnAndDiscard`, `finishFunc`), and yield `nullptr`.
- **Leak-free error recovery via `%destructor`:** `src/parser.y` declares `%destructor` handlers calling `delete $$`, `Compiler::freeNodes($$)`, `Compiler::freeFieldInit($$)`, and `Compiler::freeFieldInits($$)` so discarded semantic values on syntax errors never leak memory.

---

## 3. Query Scope Shadowing at Compile Time and Runtime

### Compile Time (`SymTable` Parent Chain)
- `Compiler::enterQueryScope(kind, tableName, line)` (`src/Compiler.cpp`) allocates `SymTable("query:" + kind + "#" + std::to_string(queryCounter), currentScope)`, verifies `tableName` is a declared `TABLE`, looks up its `RecordSymbol` in `globalScope`, and inserts every record field into the query table as a local `VarSymbol`.
- `Compiler::makeIdNode` resolves identifiers via `currentScope->lookupVar(name)` (`src/SymTable.cpp`), which walks `currentScope -> parent -> ... -> global`.
- Because the query scope is checked first, record fields shadow outer variables of the same name (e.g., a `run` variable `age := 99`), while non-field identifiers (e.g., `min_age`) still resolve through enclosing scopes.
- `finishUpdate`, `finishDelete`, and `finishSelect` call `exitScope()` to restore `currentScope` while leaving the query `SymTable*` in `Compiler::allTables` so `SymTable::dumpAll` writes it to `tables.txt`.

### Runtime (`EvalContext::activeRow` Before `currentScope`)
- `EvalContext` (`src/AST.hpp`) holds `{ currentScope, globalScope, activeRow, runtimeError }`.
- In `src/AST.cpp`, `evalUpdate`, `evalDelete`, and `evalSelect` save `RecordVal* prevRow = ctx.activeRow`, bind `ctx.activeRow = &row` for each row in the target `TableVal`, evaluate conditions/projections/`set` expressions, and restore `ctx.activeRow = prevRow` on every exit path (including error returns).
- `resolveBaseVar` checks `ctx.activeRow->fields` **first** when `ctx.activeRow != nullptr`, falling back to `ctx.currentScope->lookupVar(name)` only if the name is not a field of the active row.
- In `evalUpdate`, all `UPDATE_FIELD` right-hand sides for a row are evaluated into a temporary vector before writing back to `row.fields`, so multiple assignments in one `set` clause see consistent pre-update field values.

---

## 4. How to Safely Add an Operator, Built-in, or Semantic Rule Live During Grading

### Adding a New Operator
1. **`src/lexer.l`:** Add the token rule (multi-character operators before single-character prefixes).
2. **`src/parser.y`:** Declare `%token`, place it in the right precedence/associativity row (`%left`, `%right`, or `%nonassoc`), and add a 1-line `compiler.makeBinaryOpNode(...)` or `compiler.makeUnaryOpNode(...)` rule under `expr`. Keep section 3 (after the second `%%`) empty.
3. **`src/Compiler.cpp`:** Add strict operand/result type rules in `makeBinaryOpNode` / `makeUnaryOpNode` and propagate `BaseType::ERROR` cleanly to avoid cascading errors.
4. **`src/AST.cpp`:** Implement runtime evaluation in `evalBinaryOp` / `evalUnaryOp` with runtime guards (e.g., division/modulo by zero, overflow).

### Adding a New Built-in (Statement or Expression)
1. **`src/lexer.l`:** Add the keyword rule before `ID`.
2. **`src/parser.y`:** Declare `%token` and add a production under `stmt` or `expr` starting with that unique keyword so `FIRST` sets remain disjoint from `VAR` and existing alternatives.
3. **`src/AST.hpp` & `src/AST.cpp`:** Add a `NodeKind` enumerator and its evaluation branch in `ASTNode::eval`.
4. **`src/Compiler.hpp` & `src/Compiler.cpp`:** Add a `make<Builtin>Node(...)` helper that validates argument types and constructs the `ASTNode`.

### Adding a New Semantic Rule
1. Locate the single owning method in `src/Compiler.cpp` (e.g., `declareVar`, `makeAssignNode`, `makeRecordLitNode`, `checkFuncCall`, `makeSelectNode`).
2. Emit diagnostics via `reportError(line, ...)` naming the exact offending identifier, field, record, function, operator, and expected/actual types.
3. Return `TypeInfo::makeError()` or `nullptr` on failure to suppress duplicate follow-on errors.
4. Add a negative test under `tests/semantic_invalid/` and a matching assertion in `scripts/test_all.sh`.

Always finish by running:
- `make clean && make && make test` (0 Bison conflicts, 0 warnings, 100% pass rate).
- A temporary `-fsanitize=address,undefined` build to confirm 0 leaks and 0 UB errors.
