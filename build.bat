@echo off
REM Windows batch script for compiling chess.cpp to WebAssembly

where emcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Emscripten not found. Installing via Docker...
    docker run --rm -v %cd%:/src emscripten/emsdk emcc /src/chess.cpp ^
        -o /src/public/chess.js ^
        -s WASM=1 ^
        -s EXPORTED_RUNTIME_METHODS="[""cwrap""]" ^
        -s ALLOW_MEMORY_GROWTH=1 ^
        -s MODULARIZE=1 ^
        -s EXPORT_NAME="createChessModule" ^
        --bind ^
        -O3
) else (
    emcc chess.cpp ^
        -o public/chess.js ^
        -s WASM=1 ^
        -s EXPORTED_RUNTIME_METHODS="[""cwrap""]" ^
        -s ALLOW_MEMORY_GROWTH=1 ^
        -s MODULARIZE=1 ^
        -s EXPORT_NAME="createChessModule" ^
        --bind ^
        -O3
)

echo Build complete! WebAssembly module generated in public/
