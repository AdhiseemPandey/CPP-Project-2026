# C++ Chess & Checkers WebAssembly Game

A browser game platform combining **Chess** and **Checkers** using a shared C++ board engine compiled to **WebAssembly**. The UI runs in plain HTML/CSS with minimal JavaScript binding code, while all core rules, move generation, game state, and AI hinting live in modern C++.

## ?? Features

- **Chess** with full official support:
  - Castling
  - En passant
  - Pawn promotion
  - Check and checkmate detection
  - Algebraic move notation
- **Checkers** with standard rules:
  - Valid diagonal move generation
  - Multiple capture sequences
  - King promotion
  - Jump-based notation
- **Modular architecture** with separate C++ directories for:
  - Core shared game types and board logic
  - Chess controller and Checkers controller
  - Minimax AI hints
  - Emscripten WebAssembly bindings
- **Browser UI** with:
  - Mode selection (Chess / Checkers)
  - Theme chooser
  - Move history and replay support
  - Undo and hint buttons
  - Minimal JavaScript used only for input binding and rendering

## ?? Project Structure

```
CPP project/
+-- index.html
+-- styles.css
+-- game.js
+-- chess.cpp
+-- package.json
+-- build.sh
+-- build.bat
+-- README.md
+-- WASM_BUILD_INSTRUCTIONS.md
+-- public/
+-- src/
    +-- ai/
    ¦   +-- MinimaxAI.cpp
    ¦   +-- MinimaxAI.h
    +-- bindings/
    ¦   +-- WebBindings.cpp
    +-- core/
        +-- CheckersController.cpp
        +-- CheckersController.h
        +-- ChessController.cpp
        +-- ChessController.h
        +-- GameController.h
        +-- GameTypes.h
```

## ??? Build Instructions

### Prerequisites
- **Emscripten SDK** installed and activated
- **Node.js** and **npm** for the development server

### Build WebAssembly

```bash
npm install
npm run compile-wasm
```

This produces:
- `public/chess.js`
- `public/chess.wasm`

### Run Locally

```bash
npm run dev
```

Open the local server address to play the game in your browser.

## ?? Engine Architecture

- `GameTypes.h`: shared position, move, and piece abstractions
- `GameController.h`: polymorphic game controller interface
- `ChessController`: Chess move rules, validation, and notation
- `CheckersController`: Checkers movement, mandatory captures, and king promotion
- `MinimaxAI`: lightweight hinting via minimax and alpha-beta pruning
- `WebBindings.cpp`: Embind bindings to expose the engine to JavaScript

## ?? UI and Interaction

The browser UI handles:
- board rendering
- click-based piece selection
- valid move highlighting
- mode switching
- undo and replay
- theme selection

All game rules and move validation remain in C++.

## ?? Optional Enhancements

This project already supports:
- move highlighting
- undo
- replay of move history
- theme switching
- local hint depth selection

Future improvements can include:
- move timer
- AI opponent play
- multiplayer lobby
- additional board skins

## ?? Notes

The project is designed so the C++ logic is reusable and testable, while the web frontend remains lightweight.
