#!/usr/bin/env bash
# Runs every test in tests/<name>/ with the sample data in data/
# and compares the output with tests/<name>/expected.txt.
# Usage: tests/run_tests.sh <path to executable>

BIN="${1:-./recipe-recommender}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
passed=0
failed=0

for dir in "$ROOT"/tests/*/; do
    name="$(basename "$dir")"
    actual="$("$BIN" "$ROOT/data/ingredients.csv" "$ROOT/data/recipes.csv" < "$dir/input.txt")"
    if [ "$actual" == "$(cat "$dir/expected.txt")" ]; then
        passed=$((passed + 1))
        echo "PASS  $name"
    else
        failed=$((failed + 1))
        echo "FAIL  $name"
        diff <(echo "$actual") "$dir/expected.txt" | head -20
    fi
done

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
