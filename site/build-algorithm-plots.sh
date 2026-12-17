#!/usr/bin/env bash
set -euo pipefail

build_dir=build/algorithm-data
cmake -B "$build_dir" -S . -DBUILD_TESTING=OFF
cmake --build "$build_dir" --target generate_data --parallel 2
mkdir -p "$build_dir/data"
(cd "$build_dir" && ./generate_data)
npm exec --prefix web -- vite build web --mode algorithm
