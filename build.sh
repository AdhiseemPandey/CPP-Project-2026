#!/bin/bash

if [ -f emsdk/emsdk_env.sh ]; then
    source emsdk/emsdk_env.sh
fi

if ! command -v emcc &> /dev/null; then
    echo "Emscripten not found. Installing via Docker..."
    docker run --rm -v $(pwd):/src emscripten/emsdk emcc /src/chess.cpp \
        -o /src/public/chess.js \
        -s WASM=1 \
        -s EXPORTED_RUNTIME_METHODS='["cwrap"]' \
        -s ALLOW_MEMORY_GROWTH=1 \
        -s MODULARIZE=1 \
        -s EXPORT_NAME="createGameModule" \
        --bind \
        -O3
else
    emcc chess.cpp \
        -o public/chess.js \
        -s WASM=1 \
        -s EXPORTED_RUNTIME_METHODS='["cwrap"]' \
        -s ALLOW_MEMORY_GROWTH=1 \
        -s MODULARIZE=1 \
        -s EXPORT_NAME="createGameModule" \
        --bind \
        -O3
fi

echo "Build complete! WebAssembly module generated in public/"
