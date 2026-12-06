#!/usr/bin/env bash
# Tests for reading the port number from the command line.
# Run with: make test-args

SERVER="$1"
ERR=$(mktemp)
pass=0
fail=0

# expect_rejected "description" args...
# Passes if the server exits with an error code and prints an error message.
expect_rejected() {
    local description="$1"
    shift
    timeout 2 "$SERVER" "$@" > /dev/null 2> "$ERR"
    local status=$?
    if [ "$status" -ne 0 ] && [ "$status" -ne 124 ] && [ -s "$ERR" ]; then
        echo "PASS: $description"
        pass=$((pass + 1))
    else
        echo "FAIL: $description (exit code $status)"
        fail=$((fail + 1))
    fi
}

expect_rejected "no port given"
expect_rejected "two arguments given" 8080 9090
expect_rejected "port is not a number" abc
expect_rejected "port has junk after the number" 8080abc
expect_rejected "port is empty" ""
expect_rejected "port is negative" -5
expect_rejected "port below 1024 (needs root)" 80
expect_rejected "port above 65535" 70000

rm -f "$ERR"
echo
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
