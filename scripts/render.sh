#!/usr/bin/env bash
# Render the whole film or an inclusive range, with the original exposure samples.
set -euo pipefail
cd "$(dirname "$0")/.."
if (( $# > 2 )); then
    echo "Usage: $0 [first [last]]" >&2
    exit 2
fi
first=${1:-0}
last=${2:-${1:-299}}
if ! [[ $first =~ ^[0-9]{1,3}$ && $last =~ ^[0-9]{1,3}$ ]]; then
    echo "Use integer frame numbers between 0 and 299." >&2
    exit 2
fi
first=$((10#$first))
last=$((10#$last))
if (( first > last || last > 299 )); then
    echo "Expected 0 <= first <= last <= 299" >&2
    exit 2
fi
if [[ ! -x build/shot ]]; then
    ./scripts/build.sh
fi
cd build
mkdir -p frames
render_segment() {
    local lo=$1 hi=$2 count=$3
    if (( first > lo )); then lo=$first; fi
    if (( last < hi )); then hi=$last; fi
    if (( lo <= hi )); then
        ./shot 1920 2 "$count" 60 "$lo" "$hi" 1 frames/r 16
    fi
}
render_segment 0 83 6
render_segment 84 237 4
render_segment 238 299 5
