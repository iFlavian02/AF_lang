#!/usr/bin/env bash
set -u

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT_DIR/build/lang"
VALID_DIR="$ROOT_DIR/tests/valid"
INVALID_DIR="$ROOT_DIR/tests/invalid"
SYMTABLE_DIR="$ROOT_DIR/tests/symtable"
SEMANTIC_INVALID_DIR="$ROOT_DIR/tests/semantic_invalid"
RUNTIME_DIR="$ROOT_DIR/tests/runtime"

if [[ ! -x "$BIN" ]]; then
    echo "Error: executable '$BIN' not found or not executable" >&2
    exit 1
fi

work_dir="$(mktemp -d)"
stdout_file="$(mktemp)"
stderr_file="$(mktemp)"
trap 'rm -rf "$work_dir" "$stdout_file" "$stderr_file"' EXIT

shopt -s nullglob

valid_total=0
valid_passed=0
invalid_total=0
invalid_passed=0
symtable_total=0
symtable_passed=0
semantic_total=0
semantic_passed=0
runtime_total=0
runtime_passed=0

assert_contains() {
    local file="$1"
    local needle="$2"
    local label="$3"
    if ! grep -Fq -- "$needle" "$file"; then
        missing_checks+=("missing ${label}: '${needle}'")
    fi
}

assert_not_contains() {
    local file="$1"
    local needle="$2"
    local label="$3"
    if grep -Fq -- "$needle" "$file"; then
        missing_checks+=("unexpected ${label}: '${needle}'")
    fi
}

get_table_section() {
    local tables_file="$1"
    local table_name="$2"
    awk -v target="SymTable: ${table_name}" '
        $0 == target { found = 1 }
        found {
            print
            if ($0 == "") exit
        }
    ' "$tables_file"
}

echo "=== Syntax Valid Tests ==="
for file in "$VALID_DIR"/*.lang; do
    valid_total=$((valid_total + 1))
    rm -f "$work_dir/tables.txt"
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    if [[ $rc -eq 0 && ! -s "$stderr_file" ]]; then
        valid_passed=$((valid_passed + 1))
        echo "[PASS] valid/$(basename "$file")"
    else
        echo "[FAIL] valid/$(basename "$file") (exit=$rc, stderr='$(cat "$stderr_file")')"
    fi
done

echo "=== Syntax Invalid Tests ==="
for file in "$INVALID_DIR"/*.lang; do
    invalid_total=$((invalid_total + 1))
    rm -f "$work_dir/tables.txt"
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    if [[ $rc -eq 1 && -s "$stderr_file" ]] && grep -Eiq 'line[[:space:]]+[0-9]+' "$stderr_file"; then
        invalid_passed=$((invalid_passed + 1))
        echo "[PASS] invalid/$(basename "$file") -> $(head -n 1 "$stderr_file")"
    else
        echo "[FAIL] invalid/$(basename "$file") (exit=$rc, stderr='$(cat "$stderr_file")')"
    fi
done

echo "=== Symbol Table Tests ==="
for file in "$SYMTABLE_DIR"/*.lang; do
    symtable_total=$((symtable_total + 1))
    base="$(basename "$file")"
    tables_file="$work_dir/tables.txt"
    rm -f "$tables_file"
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    missing_checks=()

    if [[ $rc -ne 0 || -s "$stderr_file" || ! -f "$tables_file" ]]; then
        echo "[FAIL] symtable/$base (exit=$rc, tables_exists=$(test -f "$tables_file" && echo yes || echo no), stderr='$(cat "$stderr_file")')"
        continue
    fi

    case "$base" in
        01_all_scopes.lang)
            sec_file="$(mktemp)"
            get_table_section "$tables_file" "global" >"$sec_file"
            assert_contains "$sec_file" "SymTable: global" "global header"
            assert_contains "$sec_file" "Parent: NULL" "global parent"
            assert_contains "$sec_file" "base_bonus : int = 2" "base_bonus value"
            assert_contains "$sec_file" "is_eligible(s: Student, min_age: int) -> bool" "is_eligible signature"
            assert_contains "$sec_file" "Student { name: string, age: int, grade: float }" "Student record"
            assert_contains "$sec_file" "age: 22" "updated student age"

            get_table_section "$tables_file" "record:Student" >"$sec_file"
            assert_contains "$sec_file" "SymTable: record:Student" "record scope header"
            assert_contains "$sec_file" "Parent: global" "record scope parent"

            get_table_section "$tables_file" "func:is_eligible" >"$sec_file"
            assert_contains "$sec_file" "SymTable: func:is_eligible" "func scope header"
            assert_contains "$sec_file" "Parent: global" "func scope parent"
            assert_contains "$sec_file" "ok : bool" "func local ok"

            get_table_section "$tables_file" "run" >"$sec_file"
            assert_contains "$sec_file" "SymTable: run" "run scope header"
            assert_contains "$sec_file" "Parent: global" "run scope parent"
            assert_contains "$sec_file" "count : int = 1" "run count final value"

            get_table_section "$tables_file" "query:update#1" >"$sec_file"
            assert_contains "$sec_file" "SymTable: query:update#1" "query scope header"
            assert_contains "$sec_file" "Parent: run" "query scope parent"
            rm -f "$sec_file"
            ;;
        02_query_shadowing.lang)
            assert_contains "$stdout_file" "99" "stdout outer age"
            assert_contains "$stdout_file" "Ion" "stdout Ion"
            assert_contains "$stdout_file" "21" "stdout Ion age 21"
            assert_not_contains "$stdout_file" "Ana" "stdout Ana"

            sec_file="$(mktemp)"
            get_table_section "$tables_file" "run" >"$sec_file"
            assert_contains "$sec_file" "age : int = 99" "run age preserved"
            assert_contains "$sec_file" "adults : table<AgeSummary>" "adults table"
            assert_contains "$sec_file" "Ion" "adults contains Ion"
            assert_contains "$sec_file" "age: 21" "adults Ion age 21"
            if grep -Fq "adults : table<AgeSummary>" "$sec_file"; then
                adults_line="$(grep -F "adults : table<AgeSummary>" "$sec_file")"
                if [[ "$adults_line" == *"Ana"* ]]; then
                    missing_checks+=("unexpected Ana in adults line: '$adults_line'")
                fi
            fi

            get_table_section "$tables_file" "query:update#1" >"$sec_file"
            assert_contains "$sec_file" "SymTable: query:update#1" "query update scope"
            assert_contains "$sec_file" "Parent: run" "query update parent"

            get_table_section "$tables_file" "query:select#2" >"$sec_file"
            assert_contains "$sec_file" "SymTable: query:select#2" "query select scope"
            assert_contains "$sec_file" "Parent: run" "query select parent"
            rm -f "$sec_file"
            ;;
    esac

    if [[ ${#missing_checks[@]} -eq 0 ]]; then
        symtable_passed=$((symtable_passed + 1))
        echo "[PASS] symtable/$base"
    else
        echo "[FAIL] symtable/$base (${missing_checks[*]})"
    fi
done

echo "=== Semantic Invalid Tests ==="
for file in "$SEMANTIC_INVALID_DIR"/*.lang; do
    semantic_total=$((semantic_total + 1))
    base="$(basename "$file")"
    rm -f "$work_dir/tables.txt"
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    missing_checks=()

    if [[ $rc -ne 1 ]]; then
        missing_checks+=("expected exit=1 got exit=$rc")
    fi
    if ! grep -Eq 'Semantic error at line [0-9]+:' "$stderr_file"; then
        missing_checks+=("missing 'Semantic error at line N:'")
    fi

    case "$base" in
        01_missing_field_access.lang)
            assert_contains "$stderr_file" "nonexistent" "field name"
            ;;
        02_field_access_on_primitive.lang)
            assert_contains "$stderr_file" "field" "field name"
            assert_contains "$stderr_file" "int" "primitive type"
            ;;
        03_missing_field_in_query.lang)
            assert_contains "$stderr_file" "bad_set" "set field"
            assert_contains "$stderr_file" "bad_where" "where field"
            assert_contains "$stderr_file" "bad_sel" "select field"
            ;;
        04_undeclared_var.lang)
            assert_contains "$stderr_file" "missing_var" "variable name"
            ;;
        05_redeclared_same_scope.lang)
            assert_contains "$stderr_file" "DupRec" "duplicate record"
            assert_contains "$stderr_file" "dup_field" "duplicate field"
            assert_contains "$stderr_file" "dupFunc" "duplicate function"
            assert_contains "$stderr_file" "dup_param" "duplicate parameter"
            assert_contains "$stderr_file" "dup_var" "duplicate variable"
            ;;
        06_no_implicit_conversion.lang)
            assert_contains "$stderr_file" "'+' requires operands of the same type" "plus mismatch"
            assert_contains "$stderr_file" "'==' requires operands of the same type" "eq mismatch"
            assert_contains "$stderr_file" "string" "string type"
            assert_contains "$stderr_file" "float" "float type"
            ;;
        07_non_bool_if_cond.lang)
            assert_contains "$stderr_file" "if condition must have type 'bool'" "if cond error"
            ;;
        08_non_bool_where_cond.lang)
            assert_contains "$stderr_file" "where clause condition must have type 'bool'" "where cond error"
            ;;
        09_assign_type_mismatch.lang)
            assert_contains "$stderr_file" "n" "variable name"
            assert_contains "$stderr_file" "float" "rhs type"
            assert_contains "$stderr_file" "int" "lhs type"
            ;;
        10_select_table_mismatch.lang)
            assert_contains "$stderr_file" "age" "mismatched field"
            assert_contains "$stderr_file" "grade" "missing field"
            assert_contains "$stderr_file" "Summary" "dest record"
            ;;
        11_insert_type_mismatch.lang)
            assert_contains "$stderr_file" "students" "table name"
            assert_contains "$stderr_file" "Student" "expected record"
            assert_contains "$stderr_file" "Course" "actual record"
            ;;
        12_func_call_arg_count.lang)
            assert_contains "$stderr_file" "add" "function name"
            assert_contains "$stderr_file" "expects 2 argument" "expected count"
            ;;
        13_func_call_arg_type.lang)
            assert_contains "$stderr_file" "add" "function name"
            assert_contains "$stderr_file" "string" "actual arg type"
            assert_contains "$stderr_file" "int" "expected arg type"
            ;;
        14_record_lit_bad_field.lang)
            assert_contains "$stderr_file" "extra" "unknown field"
            assert_contains "$stderr_file" "grade" "missing field"
            assert_contains "$stderr_file" "age" "mistyped field"
            assert_contains "$stderr_file" "string" "actual field type"
            ;;
    esac

    if [[ ${#missing_checks[@]} -eq 0 ]]; then
        semantic_passed=$((semantic_passed + 1))
        echo "[PASS] semantic_invalid/$base -> $(head -n 1 "$stderr_file")"
    else
        echo "[FAIL] semantic_invalid/$base (${missing_checks[*]}; stderr='$(cat "$stderr_file")')"
    fi
done

echo "=== Runtime Tests ==="
for file in "$RUNTIME_DIR"/*.lang; do
    runtime_total=$((runtime_total + 1))
    base="$(basename "$file")"
    expected_file="${file%.lang}.expected"
    tables_file="$work_dir/tables.txt"
    rm -f "$tables_file"
    missing_checks=()

    if [[ ! -f "$expected_file" ]]; then
        echo "[FAIL] runtime/$base (missing expected file '$expected_file')"
        continue
    fi

    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    if [[ $rc -ne 0 || -s "$stderr_file" ]]; then
        echo "[FAIL] runtime/$base (exit=$rc, stderr='$(cat "$stderr_file")')"
        continue
    fi

    if ! diff_output="$(diff -u "$expected_file" "$stdout_file")"; then
        echo "[FAIL] runtime/$base (stdout mismatch):"
        echo "$diff_output"
        continue
    fi

    if [[ "$base" == "04_table_crud_and_show.lang" ]]; then
        if [[ ! -f "$tables_file" ]]; then
            missing_checks+=("missing tables.txt")
        else
            sec_file="$(mktemp)"
            get_table_section "$tables_file" "global" >"$sec_file"
            assert_contains "$sec_file" "SymTable: global" "global header"
            assert_contains "$sec_file" "passingGrade() -> float" "passingGrade signature"
            assert_contains "$sec_file" "Student { name: string, age: int, grade: float, passed: bool }" "Student record"
            assert_contains "$sec_file" "Summary { name: string, grade: float }" "Summary record"
            assert_contains "$sec_file" "archive : table<Student> = table<Student> []" "empty archive"
            if grep -Fq "students : table<Student>" "$sec_file"; then
                students_line="$(grep -F "students : table<Student>" "$sec_file")"
                if [[ "$students_line" != *"Ana"* || "$students_line" != *"age: 21"* || "$students_line" != *"Dan"* || "$students_line" != *"age: 20"* || "$students_line" == *"Ion"* ]]; then
                    missing_checks+=("unexpected final students value: '$students_line'")
                fi
            else
                missing_checks+=("missing students entry in global")
            fi

            get_table_section "$tables_file" "run" >"$sec_file"
            if grep -Fq "top : table<Summary>" "$sec_file"; then
                top_line="$(grep -F "top : table<Summary>" "$sec_file")"
                if [[ "$top_line" != *"Ana"* || "$top_line" != *"Dan"* || "$top_line" == *"Ion"* ]]; then
                    missing_checks+=("unexpected final top value: '$top_line'")
                fi
            else
                missing_checks+=("missing top entry in run")
            fi
            rm -f "$sec_file"

            assert_contains "$tables_file" "SymTable: query:update#1" "query update#1"
            assert_contains "$tables_file" "SymTable: query:update#2" "query update#2"
            assert_contains "$tables_file" "SymTable: query:select#3" "query select#3"
            assert_contains "$tables_file" "SymTable: query:delete#4" "query delete#4"
            assert_contains "$tables_file" "SymTable: query:delete#5" "query delete#5"
        fi
    fi

    if [[ ${#missing_checks[@]} -eq 0 ]]; then
        runtime_passed=$((runtime_passed + 1))
        echo "[PASS] runtime/$base"
    else
        echo "[FAIL] runtime/$base (${missing_checks[*]})"
    fi
done

total_passed=$((valid_passed + invalid_passed + symtable_passed + semantic_passed + runtime_passed))
total_tests=$((valid_total + invalid_total + symtable_total + semantic_total + runtime_total))

echo "Summary: ${total_passed}/${total_tests} passed (Valid: ${valid_passed}/${valid_total}, Invalid: ${invalid_passed}/${invalid_total}, SymTable: ${symtable_passed}/${symtable_total}, SemanticInvalid: ${semantic_passed}/${semantic_total}, Runtime: ${runtime_passed}/${runtime_total})"

if [[ $total_tests -gt 0 && $total_passed -eq $total_tests ]]; then
    exit 0
fi

exit 1
