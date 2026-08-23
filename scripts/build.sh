#!/usr/bin/env bash
# Configure, build and test the project with CMake.
set -euo pipefail

cd "$(dirname "$0")/.."

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
