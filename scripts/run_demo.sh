#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")"/.. && pwd)"
BUILD_DIR="$ROOT_DIR/build"

if ! command -v cmake >/dev/null 2>&1; then
  echo "cmake not found. Please install it first. On macOS: brew install cmake"
  exit 1
fi

generator="Ninja"
if ! command -v ninja >/dev/null 2>&1; then
  generator="Unix Makefiles"
fi

rm -rf "$BUILD_DIR"
cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -G "$generator"
cmake --build "$BUILD_DIR" -j 8

BIN_DIR="$BUILD_DIR/bin"
if [[ ! -x "$BIN_DIR/demo_anomaly" ]]; then
  echo "demo_anomaly not found under $BIN_DIR"
  exit 1
fi

pushd "$BIN_DIR" >/dev/null
./demo_anomaly
popd >/dev/null

python3 "$ROOT_DIR/include/visualizer.py" "$ROOT_DIR/data/result.json"
echo "Done."


