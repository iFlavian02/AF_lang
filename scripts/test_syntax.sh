#!/usr/bin/env bash
set -u

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT_DIR/build/lang"
VALID_DIR="$ROOT_DIR/tests/valid"
INVALID_DIR="$ROOT_DIR/tests/invalid"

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

for file in "$VALID_DIR"/*.lang; do
    valid_total=$((valid_total + 1))
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    if [[ $rc -eq 0 && ! -s "$stderr_file" ]]; then
        valid_passed=$((valid_passed + 1))
        echo "[PASS] valid/$(basename "$file")"
    else
        echo "[FAIL] valid/$(basename "$file") (exit=$rc, stdout='$(cat "$stdout_file")', stderr='$(cat "$stderr_file")')"
    fi
done

for file in "$INVALID_DIR"/*.lang; do
    invalid_total=$((invalid_total + 1))
    (cd "$work_dir" && "$BIN" "$file") >"$stdout_file" 2>"$stderr_file"
    rc=$?
    if [[ $rc -eq 1 && -s "$stderr_file" ]] && grep -Eiq 'line[[:space:]]+[0-9]+' "$stderr_file"; then
        invalid_passed=$((invalid_passed + 1))
        echo "[PASS] invalid/$(basename "$file") -> $(head -n 1 "$stderr_file")"
    else
        echo "[FAIL] invalid/$(basename "$file") (exit=$rc, stdout='$(cat "$stdout_file")', stderr='$(cat "$stderr_file")')"
    fi
done

total_passed=$((valid_passed + invalid_passed))
total_tests=$((valid_total + invalid_total))

echo "Summary: ${total_passed}/${total_tests} passed (Valid: ${valid_passed}/${valid_total}, Invalid: ${invalid_passed}/${invalid_total})"

if [[ $total_tests -gt 0 && $total_passed -eq $total_tests ]]; then
    exit 0
fi

exit 1
