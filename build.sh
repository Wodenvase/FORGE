#!/bin/bash
set -e

cd /Users/dipantabhattacharyya/FORGE

# Clean previous build
rm -rf build

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "=== Configuring FORGE ==="
cmake -DCMAKE_BUILD_TYPE=Release .. | tail -20

# Build
echo -e "\n=== Building FORGE ==="
make -j4 2>&1 | tail -50

echo -e "\n=== Build Summary ==="
echo "Checking for executables:"
ls -lh bin/ 2>/dev/null || echo "No bin/ directory yet"

echo -e "\n=== Running simple_dag example ==="
if [ -f bin/simple_dag ]; then
    timeout 10s ./bin/simple_dag || true
else
    echo "simple_dag executable not found"
fi

echo -e "\n=== Running execution_example ==="
if [ -f bin/execution_example ]; then
    timeout 10s ./bin/execution_example || true
else
    echo "execution_example executable not found"
fi

echo -e "\n=== Running financial_rag example ==="
if [ -f bin/financial_rag ]; then
    timeout 10s ./bin/financial_rag || true
else
    echo "financial_rag executable not found"
fi

echo -e "\n=== Build and run complete ==="
