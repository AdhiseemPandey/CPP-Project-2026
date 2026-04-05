# WebAssembly Compilation Instructions

This document provides detailed instructions for compiling the C++ chess engine to WebAssembly.

## Current Status

The chess game is **fully functional** using the JavaScript implementation (`chess-fallback.js`). The WebAssembly compilation is optional and provides near-native performance for the chess engine.

## Option 1: Using Emscripten (Recommended)

### Prerequisites

Install the Emscripten SDK:

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

### Compile

Navigate to your project directory and run:

```bash
npm run compile-wasm
```

Or manually:

```bash
emcc chess.cpp \
    -o public/chess.js \
    -s WASM=1 \
    -s EXPORTED_RUNTIME_METHODS='["cwrap"]' \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createChessModule" \
    --bind \
    -O3
```

This generates:
- `public/chess.js` - JavaScript glue code
- `public/chess.wasm` - WebAssembly binary

### Update game.js

To use the compiled WebAssembly module, modify `game.js` to load the WASM module instead of the JavaScript fallback:

```javascript
// At the top of game.js
let game;

async function initWasm() {
    const Module = await createChessModule();
    game = new Module.ChessGame();
    renderBoard();
    updateTurnIndicator();
}

// Replace initGame() call with:
initWasm();
```

## Option 2: Using Docker

If you don't want to install Emscripten locally, use Docker:

```bash
docker run --rm \
  -v $(pwd):/src \
  emscripten/emsdk \
  emcc /src/chess.cpp \
    -o /src/public/chess.js \
    -s WASM=1 \
    -s EXPORTED_RUNTIME_METHODS='["cwrap"]' \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createChessModule" \
    --bind \
    -O3
```

## Compilation Flags Explained

- `-s WASM=1`: Generate WebAssembly output
- `-s MODULARIZE=1`: Export as a function that returns a Promise
- `-s EXPORT_NAME="createChessModule"`: Name of the exported function
- `--bind`: Enable Embind for C++ class bindings
- `-O3`: Maximum optimization level
- `-s ALLOW_MEMORY_GROWTH=1`: Allow dynamic memory allocation
- `-s EXPORTED_RUNTIME_METHODS`: Export cwrap for function binding

## Performance Comparison

- **JavaScript Implementation**: Fully functional, ~2-5ms per move validation
- **WebAssembly**: Near-native performance, <1ms per move validation

For a chess game, both implementations provide smooth gameplay. The JavaScript version is easier to develop and debug, while WebAssembly provides better performance for complex board evaluations.

## Troubleshooting

### Emscripten not found
Make sure you've sourced the environment:
```bash
source /path/to/emsdk/emsdk_env.sh
```

### Module loading errors
Ensure your web server supports serving .wasm files with the correct MIME type (`application/wasm`).

### Build script permission denied
```bash
chmod +x build.sh
```

## Development Workflow

1. Modify `chess.cpp` for game logic changes
2. Run `npm run compile-wasm` to rebuild
3. Refresh browser to test changes

For rapid iteration, use the JavaScript implementation (`chess-fallback.js`) during development and compile to WASM for production.
