#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
python3 scripts/prepare_assets.py
compiler="${CXX:-g++}"
flags=(-std=c++20 -O3 -ffast-math -march=native -pipe -fno-math-errno)
if [[ $(uname -s) == Darwin ]] && [[ "$("$compiler" --version)" == *clang* ]]; then
    omp="${LIBOMP_PREFIX:-$(brew --prefix libomp)}"
    flags+=(-Xpreprocessor -fopenmp "-I$omp/include" "-L$omp/lib" -Wno-c++11-narrowing)
    "$compiler" "${flags[@]}" src/main.cpp -o build/shot -lomp
else
    "$compiler" "${flags[@]}" -fopenmp -Wno-narrowing src/main.cpp -o build/shot
fi
