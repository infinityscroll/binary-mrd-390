#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 -B verify.py
"${CXX:-c++}" -std=c++17 -O3 -Wall -Wextra -Wpedantic "$@" count.cpp -o "$work/count"
"$work/count" > "$work/actual.txt"
diff -u run.txt "$work/actual.txt"
tail -n 3 "$work/actual.txt"
