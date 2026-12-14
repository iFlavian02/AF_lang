# Phase 1 Defense & Q&A Notes

## 1. Why the Grammar Has 0 Shift/Reduce and 0 Reduce/Reduce Conflicts

- **Mandatory braces on `if` / `else`:** `if_stmt` requires `{ stmt_list }` on both branches (`IF LPAREN expr RPAREN LBRACE stmt_list RBRACE` and `... ELSE LBRACE stmt_list RBRACE`), eliminating the classic dangling-`else` shift/reduce conflict.
- **Unified `lvalue` before `:=`:** Both simple variable assignments and dotted field assignments share `lvalue : ID | lvalue DOT ID`, with `lvalue ASSIGN expr SEMICOLON` and `lvalue ASSIGN select_query SEMICOLON`. The parser never has to guess between a variable and a record-field target before seeing `.` or `:=`.
- **Distinct 1-token lookahead after `ID`:**
  - `(` selects `func_call`
  - `{` selects a record literal (only valid inside `expr`)
  - `.` or `:=` stays in `lvalue`
- **Table-first queries & distinct leading keywords:** Every top-level declaration (`record`, `var`, `func`, `run`) and statement (`if`, `foreach`, `return`, `Print`, `Show`, `insert`, `update`, `delete`, `select`) starts with a unique keyword, keeping `FIRST` sets clean for LALR(1).
- **Enforced at build time:** `Makefile` runs `bison -d -Wcounterexamples -Werror=conflicts-sr -Werror=conflicts-rr`, so any conflict fails the build immediately.

---

## 2. How `%left`, `%right`, `%nonassoc`, and `%prec UMINUS` Resolve Expression Ambiguity

The `expr` rules in `src/parser.y` are flat (`expr PLUS expr`, `expr MUL expr`, etc.), so Bison resolves ambiguities in the LALR(1) action table using the declared precedence levels (lowest to highest):

1. `%left OR`
2. `%left AND`
3. `%nonassoc EQ NEQ`
4. `%nonassoc LT LE GT GE`
5. `%left PLUS MINUS`
6. `%left MUL DIV MOD`
7. `%right NOT UMINUS`

When a shift/reduce conflict arises between reducing an expression rule and shifting the next operator:
- **Higher lookahead precedence -> shift** (e.g., `a + b * c` shifts `*`).
- **Higher rule precedence -> reduce** (e.g., `a * b + c` reduces `a * b`).
- **Equal precedence:**
  - `%left` -> **reduce** (`a - b - c` parses as `(a - b) - c`).
  - `%right` -> **shift** (`!!x`, `--x` associate right-to-left).
  - `%nonassoc` -> **syntax error** (unparenthesized chained comparisons like `a < b < c` or `a == b == c` are rejected).
- **`%prec UMINUS`:** Because `MINUS` is shared by binary subtraction (`%left`) and unary negation, `MINUS expr %prec UMINUS` assigns the unary rule the highest precedence (`UMINUS`), so `-a * b` parses as `(-a) * b` while `a - b * c` parses as `a - (b * c)`.

---

## 3. How `decl_list stmt_list` Enforces Grouped Declarations in LALR(1)

- `func_def` and `run_block` use `{ decl_list stmt_list }`, whereas `if_stmt` and `foreach_stmt` accept `{ stmt_list }` only.
- Every `var_decl` begins with `VAR`, while `FIRST(stmt)` is `{ IF, FOREACH, ID, RETURN, PRINT, SHOW, INSERT, UPDATE, DELETE, SELECT }` — strictly disjoint from `{ VAR }`.
- While in `decl_list`, a `VAR` lookahead shifts another `var_decl`; any statement-starting token or `RBRACE` (`}`) reduces/exits `decl_list` and enters `stmt_list`.
- Once in `stmt_list`, `VAR` is neither in `FIRST(stmt)` nor in `FOLLOW(stmt_list) = { RBRACE }`, so any `var` placed after a statement or inside `if`/`else`/`foreach` triggers a syntax error immediately without conflicts.

---

## 4. Why `-` Is Excluded from Numeric Regexes in Flex

- In `src/lexer.l`, numeric literals match unsigned patterns (`[0-9]+\.[0-9]+` for `FLOAT_LIT` before `[0-9]+` for `INT_LIT`), and `-` is always tokenized separately as `MINUS`.
- Including `-?` in numeric regexes would break unspaced subtraction via Flex's maximal-munch rule: `a-1` or `10-5` would lex as `ID INT_LIT` or `INT_LIT INT_LIT` with no binary `MINUS` token, causing a syntax error.
- Keeping `-` as a separate `MINUS` token lets Bison's precedence rules (`MINUS` vs. `%prec UMINUS`) handle `a-1`, `a - 1`, `-1`, `-x`, `-(a + b)`, and `a - -b` uniformly.

---

## 5. How to Safely Add a New Operator or Statement Live During Grading

### Adding a New Operator (e.g., `^` or `+=`)
1. **Lexer (`src/lexer.l`):** Add the token rule (place multi-character operators before single-character prefixes, and keywords before `ID`).
2. **Parser tokens & precedence (`src/parser.y`):** Declare `%token` and place it at the intended precedence/associativity row (`%left`, `%right`, or `%nonassoc`).
3. **Grammar rule (`src/parser.y`):** Add the production under `expr` (or under `stmt` using `lvalue` for an assignment-style operator).
4. **Verify:** Run `make clean && make && make test` to confirm 0 Bison conflicts and all tests passing.

### Adding a New Statement (e.g., `while (expr) { stmt_list }`)
1. **Lexer (`src/lexer.l`):** Add the keyword rule before `ID`.
2. **Parser (`src/parser.y`):** Declare `%token`, add a new alternative under `stmt` starting with that distinct keyword (disjoint from `VAR` and existing `FIRST(stmt)`), and require `{ stmt_list }` braces so there are no dangling-clause ambiguities or declarations inside nested blocks.
3. **Verify:** Run `make clean && make && make test` and add a valid/invalid `.lang` test under `tests/` if needed.
