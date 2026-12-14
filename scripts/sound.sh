#!/usr/bin/env bash
# Generate the original stems without touching the bundled master recording.
set -euo pipefail
cd "$(dirname "$0")/.."
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
mkdir -p build/audio
cd build/audio
python3 ../../score/weather.py
python3 ../../score/alternative.py
python3 ../../score/lacquer.py
echo "Rebuilt soundtrack: build/audio/c.wav"
