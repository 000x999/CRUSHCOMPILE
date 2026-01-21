#!/bin/bash

# run.sh
if [ ! -f "build/CRUSHCOMPILE" ]; then
    echo "[run_CRUSHCOMPILE] Error: build/CRUSHCOMPILE not found."
    echo "Build it first with: cmake --build --preset mingw-debug-build"
    exit 1
fi

echo "[run_CRUSHCOMPILE] Running CRUSHCOMPILE..."
./build/CRUSHCOMPILE
