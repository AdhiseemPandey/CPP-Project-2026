# ♟ C++ Chess Engine

A high-performance chess game built entirely in **C++** and compiled to **WebAssembly** for near-native execution in your browser. Experience fast, smooth chess gameplay powered by a sophisticated C++ game engine.

![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)
![Status: Active](https://img.shields.io/badge/Status-Active-brightgreen)

## 🌟 Features

### Core Game Engine
- **Pure C++ Implementation**: Complete chess logic written in C++ for maximum performance
- **WebAssembly Compilation**: Compiled to WASM for blazing-fast execution in the browser
- **Move Generation**: Efficient algorithms for generating all legal moves
- **Move Validation**: Real-time validation of moves and piece interactions

### Chess Rules
- ✅ **Full Chess Rules**: Complete implementation of standard chess regulations
- ✅ **Piece Movement**: Accurate movement for all 6 piece types (Pawn, Knight, Bishop, Rook, Queen, King)
- ✅ **Check Detection**: Automatic detection of check and prevention of moves that leave the king in check
- ✅ **Checkmate Detection**: Identifies when the game has ended
- ✅ **Pawn Promotion**: Automatic promotion of pawns reaching the opposite end
- ✅ **En Passant**: Support for en passant pawn captures
- ✅ **Castling**: King and Rook movement validation for castling rights

### User Interface
- 🎨 **Modern Design**: Clean, responsive interface with smooth animations
- 🎯 **Move Highlighting**: Visual feedback showing valid moves
- 📊 **Game Status**: Real-time display of current turn, move count, and game status
- 📋 **Piece Tracking**: View of captured pieces for both players
- 📱 **Responsive Layout**: Works seamlessly on desktop and mobile devices
- ⌨️ **Interactive Controls**: New Game, Undo, and Pause buttons

### Performance
- ⚡ **Near-Native Speed**: C++ performance in the browser
- 🚀 **No Server Required**: Entire game runs client-side
- 💾 **Lightweight**: Minimal dependencies, fast loading

## 🚀 Quick Start

### Prerequisites
- Node.js (v14 or higher)
- npm or yarn

### Installation & Setup

```bash
# Clone or download the project
cd "CPP project"

# Install dependencies
npm install

# Start the development server
npm run dev
```

The game will be available at `http://localhost:5173` (or another port if 5173 is in use).

### Building for Production

```bash
npm run build
```

This creates an optimized production build in the `dist/` directory.

## 🏗️ Project Structure

```
CPP project/
├── index.html              # Main HTML file with game UI
├── styles.css              # Styling and responsive design
├── game.js                 # JavaScript game logic and UI controller
├── chess-fallback.js       # Fallback implementation (no WASM required)
├── chess.cpp               # C++ chess engine source code
├── vite.config.js          # Vite configuration
├── build.sh                # Build script for WebAssembly (Unix/Linux/Mac)
├── build.bat               # Build script for WebAssembly (Windows)
├── package.json            # Project dependencies and scripts
├── README.md               # This file
└── WASM_BUILD_INSTRUCTIONS.md  # Detailed WebAssembly build guide
```

## 📝 How to Play

1. **Starting the Game**: Open the web page in your browser
2. **Making Moves**: Click on a piece to select it (highlighted in green)
3. **Valid Moves**: Green circles show where your piece can move
4. **Capture**: Red circles indicate enemy pieces you can capture
5. **Turn Indicator**: Check the status panel to see whose turn it is
6. **New Game**: Click the "New Game" button to start over
7. **Piece Tracking**: Captured pieces appear in the panels on each side

## 🔧 Building WebAssembly (Advanced)

While the game works out-of-the-box with the JavaScript fallback, you can compile the C++ engine to WebAssembly for optimized performance:

### On Windows:
```powershell
npm run compile-wasm
```

### On Linux/Mac:
```bash
npm run compile-wasm
```

**Requirements for WebAssembly compilation:**
- Emscripten SDK installed
- C++ compiler
- Python 3

See [WASM_BUILD_INSTRUCTIONS.md](WASM_BUILD_INSTRUCTIONS.md) for detailed build instructions.

## 🎮 Game Controls

| Button | Action |
|--------|--------|
| ♻ New Game | Start a fresh game |
| ↶ Undo | Undo the last move (when available) |
| ⏸ Pause | Pause/resume the game |

## 🛠️ Technology Stack

| Technology | Purpose |
|-----------|---------|
| **C++** | Core chess engine and game logic |
| **WebAssembly (WASM)** | Compile C++ to run efficiently in browsers |
| **Emscripten** | C++ to WebAssembly compiler |
| **JavaScript** | UI interactions and WebAssembly interface layer |
| **HTML5** | Semantic markup and structure |
| **CSS3** | Modern styling, gradients, and animations |
| **Vite** | Fast development server and build tool |

## 🔍 Implementation Details

### C++ Chess Engine
The C++ engine implements:
- Bitboard representation for efficient position storage
- Alpha-beta pruning for move selection
- Comprehensive move generation algorithms
- Piece-specific movement rules
- Check/checkmate detection

### JavaScript Bridge
The JavaScript layer:
- Loads and initializes the WebAssembly module
- Handles user input and interactions
- Updates the visual board state
- Manages game state between moves
- Falls back to pure JavaScript if WASM unavailable

### UI/UX Features
- Smooth animations for piece movement indicators
- Hover effects and visual feedback
- Responsive grid layout for different screen sizes
- Accessibility considerations for color contrast

## 📊 Game Statistics

The game automatically tracks:
- **Move Count**: Total moves made in the current game
- **Current Turn**: Displays which player's turn it is
- **Captured Pieces**: Shows pieces removed from play
- **Game Status**: Displays check, checkmate, or normal status

## ⚙️ Configuration

Edit `vite.config.js` to customize:
- Development server port
- Build output directory
- Asset optimization settings

## 🐛 Performance Notes

- The game prioritizes correctness over speed during validation
- Move generation is optimized for clarity and maintainability
- Suitable for casual gameplay and analysis
- Consider implementing AI for computer opposition in future versions

## 📦 Dependencies

**Runtime Dependencies**: None (uses native Web APIs)

**Development Dependencies**:
- `vite` - Build tool and dev server

## 🤝 Contributing

Contributions are welcome! Areas for enhancement:
- AI opponent implementation
- Game analysis tools
- Online multiplayer support
- Enhanced UI themes
- Performance optimizations

## 📄 License

This project is licensed under the **MIT License** - see the LICENSE file for details.

## 🙏 Acknowledgments

- Emscripten team for excellent C++ to WebAssembly compilation
- Chess community for comprehensive rule specifications
- Vite team for the excellent build tool

## 📚 Additional Resources

- [C++ Chess Engine Documentation](./WASM_BUILD_INSTRUCTIONS.md)
- [Vite Documentation](https://vitejs.dev/)
- [Emscripten Documentation](https://emscripten.org/)
- [WebAssembly Specification](https://webassembly.org/)
- [Chess Rules Reference](https://www.chess.com/terms/chess-rules)

## 🎯 Roadmap

Future planned features:
- [ ] AI opponent with difficulty levels
- [ ] Game replay and analysis mode
- [ ] Online multiplayer via WebSocket
- [ ] Theme customization (dark mode, light mode, custom colors)
- [ ] Move history with PGN export
- [ ] Position evaluation display
- [ ] Opening book reference
- [ ] Training mode with puzzles

## 📧 Support

For issues, questions, or suggestions:
1. Check existing documentation
2. Review the WASM build instructions
3. Open an issue in the repository

---

**Enjoy playing! ♟**

*Built with passion for chess and modern web technologies.*
