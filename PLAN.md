## Context & Global Constraints (Apply to Every Step)

*   **Starting Point:** The repository already contains a conflict-free Phase 1 Flex/Bison frontend (`src/lexer.l`, `src/parser.y`, `src/ErrorHandler.*`, `src/main.cpp`, `Makefile`). Inspect those files first and preserve all existing token names and language syntax.
*   **Language & Standard:** C++17 (`g++ -std=c++17 -Wall -Wextra`), Flex, Bison.
*   **Zero Global ASTs:** Never declare an `ASTNode*` or `std::vector<ASTNode*>` as a global variable or static member. Pass AST pointers strictly upward via Bison attributes (`$$`, `$1`, `$2`) and execute + free them in the top-level `program` reduction.
*   **Single `%parse-param`:** Pass `Compiler& compiler` into `yyparse` via `%parse-param { Compiler& compiler }`. Keep global state limited to Flex externs (`yyin`, `yylineno`, `yytext`).
*   **No Functions in `.y`:** Every action in `src/parser.y` is a thin 1-line call into `compiler` or `ASTNode` builders; keep section 3 (after the second `%%`) empty.
*   **Zero Comments:** No `//` or `/* ... */` comments anywhere in `src/`.
*   **Zero Conflicts:** Bison must compile with `-Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr`.

| New/Updated File | Role |
|---|---|
| `src/Types.hpp/.cpp` | `BaseType` enum, `TypeInfo` struct, type equality & string formatting. |
| `src/Value.hpp/.cpp` | Runtime `Value` wrapper (`int`, `float`, `string`, `bool`, `RecordVal`, `TableVal`), defaults, `Print`/`Show` formatters. |
| `src/SymTable.hpp/.cpp` | `SymTable` class (`name`, `parent*`, vars, funcs, records), scope lookup chain, `tables.txt` writer. |
| `src/AST.hpp/.cpp` | `NodeKind` enum, `ASTNode` class, `EvalContext`, `ASTNode::eval(EvalContext&)`. |
| `src/Compiler.hpp/.cpp` | Scope stack, table registry, semantic checks, detailed error reporting, AST factory methods, program runner. |
| `src/lexer.l`, `src/parser.y`, `src/ErrorHandler.*`, `src/main.cpp`, `Makefile` | Token payload passing (`yylval`), mid-rule scope actions, semantic + AST wiring. |

---

## Step 1: Type System & Runtime `Value` Wrapper (`src/Types.*`, `src/Value.*`)

**Deliverables:**
*   `src/Types.hpp/.cpp`:
    *   `enum class BaseType { INT, FLOAT, STRING, BOOL, RECORD, TABLE, VOID, ERROR };`
    *   `struct TypeInfo { BaseType base; std::string recordName; };` (`recordName` stores the record type name for both `RECORD` and `TABLE`, empty otherwise).
    *   Helpers: `operator==`, `operator!=`, `toString()`, `isNumeric()`, `isPrimitive()`, `isError()`.
*   `src/Value.hpp/.cpp`:
    *   `struct RecordVal { std::string recordName; std::vector<std::string> fieldOrder; std::unordered_map<std::string, Value> fields; };`
    *   `struct TableVal { std::string recordName; std::vector<std::string> columns; std::vector<RecordVal> rows; };`
    *   `class Value`: tagged wrapper storing `int`, `float`, `std::string`, `bool`, `RecordVal`, `TableVal`, or `void`, alongside its `TypeInfo`.
    *   `static Value defaultFor(const TypeInfo& type, const SymTable* globalScope)` — returns `0`, `0.0f`, `""`, `false`, a default-initialized `RecordVal`, or an empty `TableVal` with its schema columns.
    *   `std::string toPrintString() const` (for `Print` and `tables.txt`) and `std::string toTableString() const` (formatted ASCII table with column header row and separator line for `Show`).

**Verification Conditions:**
1. `g++ -std=c++17 -Wall -Wextra -fsyntax-only src/Types.cpp src/Value.cpp` exits `0` with zero warnings.
2. No circular header dependencies (`Types.hpp` depends only on STL; `Value.hpp` depends only on `Types.hpp` and forward-declared `SymTable`).

---

## Step 2: Symbol Tables & `tables.txt` Serialization (`src/SymTable.*`)

**Deliverables:**
*   Define symbol entries:
    *   `VarSymbol { std::string name; TypeInfo type; Value value; int declLine; };`
    *   `ParamInfo { std::string name; TypeInfo type; };`
    *   `FuncSymbol { std::string name; TypeInfo returnType; std::vector<ParamInfo> params; int declLine; };`
    *   `RecordSymbol { std::string name; std::vector<ParamInfo> fields; SymTable* recordScope; int declLine; };`
*   `class SymTable` containing:
    *   `std::string name;` (e.g., `global`, `record:Student`, `func:is_eligible`, `run`, `query:update#1`).
    *   `SymTable* parent;` (`nullptr` for `global`).
    *   Local maps + insertion-order vectors for variables, functions, and records.
*   Lookup & insertion methods:
    *   `addVar`, `addFunc`, `addRecord` returning `false` on duplicate identifier in the **same** scope.
    *   `lookupVar(name)` (walks `parent` chain; returns `VarSymbol*` so evaluation can read/mutate values in the owning scope).
    *   `lookupFunc(name)` and `lookupRecord(name)` (walk to `global`).
    *   `hasLocal(name)` (prevents collisions between variables, parameters, functions, or record names in the same scope).
*   Serialization:
    *   `void writeToStream(std::ostream& out) const;` printing table name, parent name (`NULL` if root), all variables (name, type, value), all functions (return type + parameter signature), and all records (field names + types).
    *   `static void dumpAll(const std::vector<SymTable*>& tables, const std::string& filename);` writing every created scope table to `tables.txt`.

**Verification Conditions:**
1. `g++ -std=c++17 -Wall -Wextra -fsyntax-only src/SymTable.cpp` exits `0` with zero warnings.
2. Verified scope shadowing: looking up an identifier present in both a `query` scope and its parent scope returns the `query` entry first.

---

## Step 3: `ASTNode` & Evaluation Engine (`src/AST.*`)

**Deliverables:**
*   `enum class NodeKind`:
    `CONST`, `ID`, `FIELD_ACCESS`, `OTHER`, `RECORD_LIT`, `FIELD_INIT`, `UNARY_OP`, `BINARY_OP`, `ASSIGN`, `PRINT`, `SHOW`, `INSERT`, `UPDATE`, `UPDATE_FIELD`, `DELETE`, `SELECT`.
*   `struct EvalContext`:
    *   `SymTable* currentScope;`
    *   `SymTable* globalScope;`
    *   `RecordVal* activeRow;` (`nullptr` outside row evaluation; non-null while evaluating `where`/`set` inside a query).
    *   `bool runtimeError;`
*   `class ASTNode`:
    *   Fields: `BaseType exprType` (enum), `std::string recordTypeName`, `NodeKind kind`, `std::string label`, `std::vector<ASTNode*> children`, `int line`.
    *   Destructor recursively deletes all `children`.
    *   `Value eval(EvalContext& ctx) const;` implementing every rubric evaluation rule:
        *   `CONST`: converts `label` into `int`/`float`/`bool`/`string` `Value`.
        *   `ID`: if `ctx.activeRow != nullptr` and `label` exists in `ctx.activeRow->fields`, returns that field's `Value`; otherwise returns `ctx.currentScope->lookupVar(label)->value`.
        *   `FIELD_ACCESS` (leaf with `label = "r.field"`): resolves base variable (`activeRow` then `currentScope`) and returns the field's `Value`.
        *   `OTHER`: returns `Value::defaultFor({exprType, recordTypeName}, ctx.globalScope)`.
        *   `RECORD_LIT`: evaluates each `FIELD_INIT` child (`label = fieldName`, `children[0] = expr`), populates and returns a `RecordVal`.
        *   `UNARY_OP` (`-`, `!`) & `BINARY_OP` (`+`, `-`, `*`, `/`, `%`, `==`, `!=`, `<`, `<=`, `>`, `>=`, `&&`, `||`): evaluates children first, guards against div/mod by zero, returns combined `Value`.
        *   `ASSIGN` (`label = ":="`, children `[lhs, rhs]`): evaluates `rhs`; updates the variable (or `r.field` inside its `RecordVal`) in its owning `SymTable`; returns the assigned `Value`.
        *   `PRINT` (`label = "Print"`, children `[expr]`): evaluates child, prints `toPrintString() + "\n"` to `stdout`, returns it.
        *   `SHOW` (`label = "Show"`, children `[tableExpr]`): evaluates child, prints `toTableString()` (header + rows) to `stdout`, returns it.
        *   `INSERT` (`label = "insert"`, children `[tableId, recordExpr]`): evaluates `recordExpr`, appends row to target `TableVal` in its owning `SymTable`.
        *   `DELETE` (`label = "delete"`, children `[tableId, condAST]`): iterates rows of target table, binds `ctx.activeRow`, removes rows where `condAST->eval(ctx)` is `true`, restores `ctx.activeRow = nullptr`.
        *   `UPDATE` (`label = "update"`, children `[tableId, condAST, updateField_1, ...]`): iterates rows, binds `ctx.activeRow`, evaluates `condAST`; if `true`, evaluates all `updateField_i` RHS expressions against `activeRow` and applies new values to `activeRow`; restores `ctx.activeRow = nullptr`.
        *   `SELECT` (`label = "select"`, children `[tableId, condAST, fieldId_1, ...]`): iterates source table rows, binds `ctx.activeRow`, evaluates `condAST`; if `true`, projects requested fields into a new `RecordVal` and appends to a new `TableVal`; restores `ctx.activeRow = nullptr`; returns the new `TableVal`.

**Verification Conditions:**
1. `g++ -std=c++17 -Wall -Wextra -fsyntax-only src/AST.cpp` exits `0` with zero warnings.
2. `ASTNode` stores an enum for expression/statement type, a `std::string` label, a `NodeKind` enum, and `std::vector<ASTNode*>` children, with zero global AST variables.

---

## Step 4: `Compiler` Facade (Scopes, Semantic Analysis, AST Builders) (`src/Compiler.*`)

**Deliverables:**
*   Owns `globalScope`, `currentScope`, `runScope`, `allTables` (for `tables.txt` and cleanup in destructor), `semanticErrors`, `queryCounter`, and active function metadata (`currentFuncReturnType`).
*   Detailed error reporter:
    *   `void reportError(int line, const std::string& msg)` — prints `Semantic error at line <line>: <msg>` to `stderr` and increments `semanticErrors`. Every message identifies the exact variable, field, record, function, or operator involved.
*   Scope lifecycle methods:
    *   `enterRecordScope(name, line)` / `addRecordField(name, type, line)` / `exitRecordScope()`: checks duplicate record/field names and valid field types; creates `record:<name>` scope and registers `RecordSymbol` in `global`.
    *   `beginFunc(name, line)` / `addFuncParam(name, type, line)` / `finalizeFunc(returnType, line)` / `exitScope()`: checks duplicate function/param names and valid types; registers `FuncSymbol` in `global` before parsing body.
    *   `enterRunScope()` / `exitScope()`: creates `run` scope (parent = `global`) and saves `runScope`.
    *   `enterQueryScope(kind, tableName, line)` / `exitScope()`: verifies `tableName` is declared and has type `TABLE`; creates `query:<kind>#<n>` with `parent = currentScope`; inserts all fields of the table's record into the query scope as local variables so they shadow outer variables.
*   Semantic checks & AST builders:
    *   `declareVar(name, type, initAST, line)`: validates type exists, forbids redeclaration in `currentScope`, validates `initAST` matches `type`; returns an `ASSIGN` AST if initialized, or `nullptr`.
    *   `makeIdNode(name, line)` / `makeFieldAccessNode(base, field, line)`: checks identifier is declared; checks `base` is a `RECORD` and `field` exists in its record definition.
    *   `makeRecordLitNode(recName, fieldInits, line)`: verifies `recName` is a record, rejects unknown/duplicate/missing fields, checks each field value type matches the record definition.
    *   `makeUnaryOpNode(op, operand, line)` / `makeBinaryOpNode(op, lhs, rhs, line)`: enforces strict same-type operands with **no implicit conversions** (propagate `BaseType::ERROR` cleanly without duplicate noise).
    *   `checkFuncCall(name, argASTs, line)`: verifies function exists, argument count matches, every argument type matches formal parameter type; deletes `argASTs` and returns a leaf `ASTNode` with `kind = NodeKind::OTHER`, `label = "OTHER"`, and the function's return type.
    *   `checkCondition(condAST, contextName, line)`: verifies `condAST` has type `BOOL` (for `if` and `where`).
    *   `checkForeach(iterVar, tableVar, line)`: verifies `iterVar` is declared, `tableVar` is `table<R>`, and `iterVar` has type `R`.
    *   `checkReturn(exprAST, line)`: verifies return expression matches active function's return type (rejects `return` outside functions).
    *   `makeAssignNode(lhsAST, rhsAST, line)`: enforces exact type match; for `t := select ...`, verifies `lhs` is `table<DestRec>`, `rhs` is a `SELECT` node, and the selected fields match `DestRec`'s fields in exact name and type (covering all fields of `DestRec`).
    *   `makeInsertNode`, `makeUpdateNode`, `makeDeleteNode`, `makeSelectNode`, `makePrintNode`, `makeShowNode`: enforce all field/type/condition checks and construct the required AST nodes.
    *   `finishProgram(globalInitASTs, runStmtASTs)`:
        1. If `syntaxErrors == 0 && semanticErrors == 0`, evaluates all non-null `globalInitASTs` (in `globalScope`), then all non-null `runStmtASTs` (in `runScope`).
        2. Deletes all ASTs in both vectors.
        3. Calls `SymTable::dumpAll(allTables, "tables.txt")`.

**Verification Conditions:**
1. `g++ -std=c++17 -Wall -Wextra -fsyntax-only src/Compiler.cpp` exits `0` with zero warnings.
2. Every semantic requirement (field existence, decl-before-use / no redecl, strict operand types & `bool` conditions, assignment/`select`/`insert` type compatibility, function call argument types) maps to an explicit check + detailed error message.

---

## Step 5: Wire Lexer, Parser, `ErrorHandler` & `main.cpp`

**Deliverables:**
*   `src/lexer.l`:
    *   Assign `yylval.strVal = new std::string(yytext)` for `ID`, `INT_LIT`, `FLOAT_LIT`, `TRUE_LIT`/`FALSE_LIT`, and stripped/unescaped `STRING_LIT`.
*   `src/ErrorHandler.hpp/.cpp`:
    *   Update `yyerror(Compiler& compiler, const char* msg)` to match `%parse-param`.
*   `src/parser.y`:
    *   Add `%code requires` forward-declaring `Compiler`, `ASTNode`, `TypeInfo`, `FieldInit`, `ParamInfo`, plus `<string>` and `<vector>`.
    *   Add `%parse-param { Compiler& compiler }`.
    *   Define `%union` holding pointer attributes (`std::string*`, `TypeInfo*`, `ASTNode*`, `std::vector<ASTNode*>*`, `std::vector<std::string>*`, `std::vector<FieldInit>*`) and bind `%token`/`%type`.
    *   Add mid-rule scope actions at unambiguous positions:
        *   `record_def`: after `RECORD ID LBRACE`.
        *   `func_def`: after `FUNC ID LPAREN` and after `ARROW return_type LBRACE`.
        *   `run_block`: after `RUN LBRACE`.
        *   `update_stmt`: after `UPDATE ID`.
        *   `delete_stmt`: after `DELETE FROM ID`.
        *   `select_query`: after `SELECT FROM ID`.
    *   Return `nullptr` AST for `if`, `foreach`, standalone function calls, and `return` (freeing temporary condition/expression ASTs inside the action).
    *   Bubble `global_decl_list` init ASTs and `run_block` statement ASTs up to `program : global_decl_list run_block { compiler.finishProgram($1, $2); };`.
*   `src/main.cpp` & `Makefile`:
    *   Instantiate local `Compiler compiler;`, call `yyparse(compiler)`, exit `0` iff `syntaxErrors == 0 && semanticErrors == 0 && !runtimeError`.
    *   Compile and link all `.cpp` files in `src/`.

**Verification Conditions:**
1. `bison -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr -o build/parser.tab.cpp src/parser.y` exits `0` with empty `stderr` (0 S/R and 0 R/R conflicts).
2. `make clean && make` exits `0` with zero compiler/Flex/Bison warnings.
3. Existing Phase 1 syntax tests remain intact (keep invalid syntax tests passing; ensure valid syntax tests also satisfy semantic rules or keep them verified cleanly).

---

## Step 6: Automated Test Suite for Parts II, III & IV (`tests/` & `scripts/test_all.sh`)

**Deliverables:**
*   **Symbol Table Tests (`tests/symtable/`):**
    1. `01_all_scopes.lang`: exercises `global`, `record`, `func` (params + locals), `run`, and `query` scopes; verifies `tables.txt` contains all tables, parent links, function signatures, record fields, and final variable values.
    2. `02_query_shadowing.lang`: declares a `run` variable with the same name as a record field (e.g., `age := 99`), runs `update`/`select` referencing both `age` (field) and outer `min_age`; verifies field shadowing works and `run`'s `age` stays `99`.
*   **Semantic Error Tests (`tests/semantic_invalid/` — each must exit `1` with line number + offending identifier/field on `stderr`):**
    1. `01_missing_field_access.lang` (`r.nonexistent`).
    2. `02_field_access_on_primitive.lang` (`x.field` on `int`).
    3. `03_missing_field_in_query.lang` (unknown field in `where`, `set`, or `select`).
    4. `04_undeclared_var.lang` (use before declaration).
    5. `05_redeclared_same_scope.lang` (duplicate var/param/field/record/func in same scope).
    6. `06_no_implicit_conversion.lang` (`int + float`, `int == float`, `int + string`).
    7. `07_non_bool_if_cond.lang` (`if (1 + 2)`).
    8. `08_non_bool_where_cond.lang` (`delete from t where age + 1;`).
    9. `09_assign_type_mismatch.lang` (`int := float`).
    10. `10_select_table_mismatch.lang` (`select` projection incompatible with LHS `table<DestRec>`).
    11. `11_insert_type_mismatch.lang` (inserting wrong record type into table).
    12. `12_func_call_arg_count.lang` (wrong parameter count).
    13. `13_func_call_arg_type.lang` (wrong parameter type).
    14. `14_record_lit_bad_field.lang` (unknown, missing, or mistyped field in record literal).
*   **AST & Runtime Evaluation Tests (`tests/runtime/` — diff `stdout` against `.expected` files):**
    1. `01_expressions_and_assign.lang`: arithmetic precedence, unary minus, boolean ops, comparisons, `Print`.
    2. `02_other_default_values.lang`: expressions containing function calls (`OTHER` leaves) evaluate to `0`, `0.0`, `""`, `false`.
    3. `03_records_and_fields.lang`: record literals, reading `r.field`, mutating `r.field := ...`, printing results.
    4. `04_table_crud_and_show.lang`: `insert` (var & literal), `update` (with/without `where`), `delete` (with/without `where`), `select` assigned to `table<Summary>`, and `Show(table)` matching exact header + row output.
    5. `05_null_ast_statements.lang`: `if`, `foreach`, standalone calls interleaved with `Print`/queries — confirms NULL AST statements do not crash while all non-NULL ASTs in `run` evaluate in order.
*   `scripts/test_all.sh` wired to `make test` running all syntax, symbol table, semantic-error, and runtime expected-output checks.

**Verification Conditions:**
1. `make test` exits `0` with 100% pass rate across all test suites.
2. `tables.txt` generated by `04_table_crud_and_show.lang` accurately shows final variable/table values, function signatures, record fields, and query scopes.

---

## Step 7: Final Compliance Audit & Live-Defense Notes

**Deliverables:**
*   Run static compliance and memory-safety checks across `src/`.
*   Create `docs/phase2_qa.md` with concise answers for grading questions:
    1. How Bison desugars mid-rule actions into empty helper nonterminals and why placing them after `UPDATE ID` / `SELECT FROM ID` / `DELETE FROM ID` introduces 0 LALR(1) conflicts.
    2. How `%parse-param` and `%union` eliminate global AST variables.
    3. How query scope shadowing works at compile time (`SymTable` parent chain) and runtime (`EvalContext::activeRow` checked before `currentScope`).
    4. How to add a new operator, built-in, or semantic rule live during grading without introducing conflicts.

**Verification Conditions:**
1. **Zero comments:** `grep -rnE '//|/\*|\*/' src/` returns exit code `1` (0 matches).
2. **Zero global ASTs:** Verify `ASTNode` appears only in headers, `%code requires`, `%union`, `%type`, and local variables/action expressions—never as a global or static variable.
3. **Zero functions in `.y`:** Section 3 of `src/parser.y` (after the second `%%`) is completely empty.
4. **Zero conflicts & warnings:** `make clean && make && make test` exits `0` with `-Werror=conflicts-sr -Werror=conflicts-rr` and zero compiler warnings.
5. **Memory safety:** Running runtime tests built with `-fsanitize=address,undefined` reports 0 leaks and 0 UB errors.