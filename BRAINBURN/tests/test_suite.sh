#!/usr/bin/env bash
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$DIR/brainburn"

if [ ! -f "$BIN" ]; then
    echo "Compiling $BIN..."
    g++ -std=c++17 -O3 "$DIR/src/brainburn.cpp" -o "$BIN"
fi

echo "=========================================="
echo "Running BRAINBURN Binary End-to-End Tests"
echo "=========================================="

# 1. Hello World
OUT_HELLO=$("$BIN" "$DIR/examples/hello.bb")
EXPECTED_HELLO=$(printf "Hello, World!\n")
if [ "$OUT_HELLO" = "$EXPECTED_HELLO" ]; then
    echo "  [PASS] hello.bb"
else
    echo "  [FAIL] hello.bb (got '$OUT_HELLO')"
    exit 1
fi

# 2. Counter
OUT_COUNTER=$("$BIN" "$DIR/examples/counter.bb")
if [ "$OUT_COUNTER" = "0123456789" ]; then
    echo "  [PASS] counter.bb"
else
    echo "  [FAIL] counter.bb (got '$OUT_COUNTER')"
    exit 1
fi

# 3. Math
OUT_MATH=$("$BIN" "$DIR/examples/math.bb")
EXPECTED_MATH=$(printf "8\n")
if [ "$OUT_MATH" = "$EXPECTED_MATH" ]; then
    echo "  [PASS] math.bb"
else
    echo "  [FAIL] math.bb (got '$OUT_MATH')"
    exit 1
fi

# 4. Fibonacci
OUT_FIB=$("$BIN" "$DIR/examples/fibonacci.bb")
EXPECTED_FIB=$(printf "1 1 2 3 5 8\n")
if [ "$OUT_FIB" = "$EXPECTED_FIB" ]; then
    echo "  [PASS] fibonacci.bb"
else
    echo "  [FAIL] fibonacci.bb (got '$OUT_FIB')"
    exit 1
fi

# 5. Echo
OUT_ECHO=$(echo "Burning!" | "$BIN" "$DIR/examples/echo.bb")
EXPECTED_ECHO=$(printf "Burning!\n")
if [ "$OUT_ECHO" = "$EXPECTED_ECHO" ]; then
    echo "  [PASS] echo.bb"
else
    echo "  [FAIL] echo.bb (got '$OUT_ECHO')"
    exit 1
fi

# 6. Challenge (0 branch)
OUT_CHAL0=$(echo -n "0" | "$BIN" "$DIR/examples/challenge.bb")
if [ "$OUT_CHAL0" = "0" ]; then
    echo "  [PASS] challenge.bb ('0')"
else
    echo "  [FAIL] challenge.bb ('0') (got '$OUT_CHAL0')"
    exit 1
fi

# 7. Inline evaluation with custom words and multipliers
OUT_INLINE=$("$BIN" -e "IGNITE 8 BLISTER SMELT 9 SCREAM SNUFF 40 SCREAM")
if [ "$OUT_INLINE" = "H " ]; then
    echo "  [PASS] -e inline code with custom words"
else
    echo "  [FAIL] -e inline code (got '$OUT_INLINE')"
    exit 1
fi

echo "=========================================="
echo "ALL BINARY TESTS PASSED SUCCESSFULLY!"
echo "=========================================="
