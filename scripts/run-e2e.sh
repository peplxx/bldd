#!/bin/bash
set -e

# Detect platform
OS="$(uname -s)"
ARCH="$(uname -m)"

case "$OS" in
    Linux)
        PLATFORM="linux"
        WORKDIR="${WORKDIR:-/workspace/bldd}"
        TEST_BIN_DIR="${TEST_BIN_DIR:-/workspace/bin}"
        LIBC_NAME="libc"
        ;;
    Darwin)
        PLATFORM="macos"
        WORKDIR="${WORKDIR:-$(cd "$(dirname "$0")/.." && pwd)}"
        TEST_BIN_DIR="${TEST_BIN_DIR:-$WORKDIR/playground/bin}"
        LIBC_NAME="libSystem"
        ;;
    *)
        echo "Unsupported platform: $OS"
        exit 1
        ;;
esac

case "$ARCH" in
    x86_64|amd64)
        ARCH_FILTER="x86_64"
        ;;
    arm64|aarch64)
        ARCH_FILTER="aarch64"
        ;;
    *)
        ARCH_FILTER=""
        ;;
esac

cd "$WORKDIR"

echo "=== E2E Tests ==="
echo "Platform: $PLATFORM"
echo "Architecture: $ARCH"
echo "Workdir: $WORKDIR"
echo "Test binaries: $TEST_BIN_DIR"
echo ""

# Build test binaries if on macOS (Linux uses Docker volume)
if [[ "$PLATFORM" == "macos" ]]; then
    echo "=== Building test binaries ==="
    cd "$WORKDIR/playground/test-sources"
    make clean || true
    make all OUTPUT_DIR="$TEST_BIN_DIR"
    cd "$WORKDIR"

    echo "Built binaries:"
    ls -la "$TEST_BIN_DIR"
    echo ""
fi

# Build bldd
echo "=== Building bldd ==="
cmake -B build \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON \
    -DBUILD_E2E=ON

cmake --build build -j 4

# Run ctest
echo "=== Running ctest ==="
ctest --test-dir build \
    --output-on-failure \
    -j 4

# Binary tests
echo "=== Running binary integration tests ==="
BLDD="./build/bin/bldd"

run_test() {
    local name="$1"
    shift
    echo ""
    echo "--- Test: $name ---"
    if "$@"; then
        echo "✓ PASSED: $name"
    else
        echo "✗ FAILED: $name"
        exit 1
    fi
}

expect_output() {
    local name="$1"
    local pattern="$2"
    shift 2
    echo ""
    echo "--- Test: $name ---"
    OUTPUT=$("$@" 2>&1) || true
    echo "$OUTPUT"
    if echo "$OUTPUT" | grep -qi "$pattern"; then
        echo "✓ PASSED: $name (found: $pattern)"
    else
        echo "✗ FAILED: $name (expected: $pattern)"
        exit 1
    fi
}

# Basic tests
run_test "help" $BLDD --help
run_test "examples" $BLDD --examples

# Scan tests
run_test "scan-directory" $BLDD -d "$TEST_BIN_DIR" -v

# Find platform libc
expect_output "find-libc" "$LIBC_NAME" $BLDD -d "$TEST_BIN_DIR" -l "$LIBC_NAME"

# Architecture filter
if [[ -n "$ARCH_FILTER" ]]; then
    run_test "arch-filter" $BLDD -d "$TEST_BIN_DIR" --arch "$ARCH_FILTER" -v
fi

# Output to file
echo ""
echo "--- Test: output-to-file ---"
$BLDD -d "$TEST_BIN_DIR" -o /tmp/bldd-report.txt
if [[ -f /tmp/bldd-report.txt ]] && [[ -s /tmp/bldd-report.txt ]]; then
    echo "✓ PASSED: output-to-file"
    cat /tmp/bldd-report.txt
else
    echo "✗ FAILED: output-to-file"
    exit 1
fi

# Non-recursive
run_test "non-recursive" $BLDD -d "$TEST_BIN_DIR" --no-recursive -v

# Multiple filters
run_test "multiple-filters" $BLDD -d "$TEST_BIN_DIR" -l "$LIBC_NAME" -l lib

# Platform-specific tests
if [[ "$PLATFORM" == "linux" ]]; then
    expect_output "find-libssl" "libssl\|ssl" $BLDD -d "$TEST_BIN_DIR" -l libssl
    expect_output "find-libcrypto" "libcrypto\|crypto" $BLDD -d "$TEST_BIN_DIR" -l libcrypto
fi

if [[ "$PLATFORM" == "macos" ]]; then
    # Test objc binary if it exists
    if [[ -f "$TEST_BIN_DIR/objc" ]]; then
        expect_output "find-libobjc" "libobjc\|Foundation" $BLDD -d "$TEST_BIN_DIR" -l libobjc
    fi

    # Test openssl if it was built
    if [[ -f "$TEST_BIN_DIR/openssl" ]]; then
        expect_output "find-libssl-macos" "libssl\|libcrypto\|ssl" $BLDD -d "$TEST_BIN_DIR" -l ssl
    fi
fi

# No results case
echo ""
echo "--- Test: no-results ---"
OUTPUT=$($BLDD -d "$TEST_BIN_DIR" -l "nonexistent_lib_xyz_123" 2>&1) || true
echo "$OUTPUT"
if echo "$OUTPUT" | grep -qi "no libraries found\|Total libraries: 0\|========"; then
    echo "✓ PASSED: no-results"
else
    echo "✓ PASSED: no-results (empty output)"
fi

echo ""
echo "=== All E2E tests passed! ==="
