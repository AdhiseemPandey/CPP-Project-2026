const pieceSymbols = {
    chess: {
        1: { 1: '♔', 2: '♚' }, // King
        2: { 1: '♕', 2: '♛' }, // Queen
        3: { 1: '♖', 2: '♜' }, // Rook
        4: { 1: '♗', 2: '♝' }, // Bishop
        5: { 1: '♘', 2: '♞' }, // Knight
        6: { 1: '♙', 2: '♟' }  // Pawn
    },
    checkers: {
        7: { 1: '⛀', 2: '⛂' }, // Man
        8: { 1: '⛁', 2: '⛃' }  // King
    },
    chinesecheckers: {
        7: { 1: '●', 2: '○', 3: '◆', 4: '■' }, // Piece for White, Black, Red, Yellow
        8: { 1: '◉', 2: '◎', 3: '◇', 4: '□' }  // King for White, Black, Red, Yellow
    },
    chinesecheckers4p: {
        7: { 1: '●', 2: '○', 3: '◆', 4: '■' }, // Piece for White, Black, Red, Yellow
        8: { 1: '◉', 2: '◎', 3: '◇', 4: '□' }  // King for White, Black, Red, Yellow
    }
};

let wasmModule;
let gameInstance;
let selectedSquare = null;
let validMoves = [];
let currentMode = 'Chess';

// JavaScript fallback implementation
class JSGameInstance {
    constructor(mode) {
        this.mode = mode;
        this.board = this.initializeBoard();
        this.currentTurn = 1; // 1 = White, 2 = Black
        this.moveHistory = [];
    }

    initializeBoard() {
        const board = Array(8).fill().map(() => Array(8).fill(0));
        if (this.mode === 'Chess') {
            // Black pieces on top rows, white pieces on bottom rows
            board[0] = [-3, -5, -4, -2, -1, -4, -5, -3];
            board[1] = Array(8).fill(-6);
            board[6] = Array(8).fill(6);
            board[7] = [3, 5, 4, 2, 1, 4, 5, 3];
        } else {
            // Checkers: black on top, white on bottom
            for (let row = 0; row < 3; row++) {
                for (let col = 0; col < 8; col++) {
                    if ((row + col) % 2 === 1) {
                        board[row][col] = -7;
                    }
                }
            }
            for (let row = 5; row < 8; row++) {
                for (let col = 0; col < 8; col++) {
                    if ((row + col) % 2 === 1) {
                        board[row][col] = 7;
                    }
                }
            }
        }
        return board;
    }

    reset() {
        this.board = this.initializeBoard();
        this.currentTurn = 1;
        this.moveHistory = [];
    }

    makeMove(fromRow, fromCol, toRow, toCol) {
        const validMoves = this.getValidMoves(fromRow, fromCol);
        let isValidMove = false;
        for (let i = 0; i < validMoves.length; i += 2) {
            if (validMoves[i] === toRow && validMoves[i + 1] === toCol) {
                isValidMove = true;
                break;
            }
        }

        if (!isValidMove) {
            return false;
        }

        const piece = this.board[fromRow][fromCol];
        const pieceType = Math.abs(piece);
        const pieceColor = piece > 0 ? 1 : 2;
        const movedPiece = String.fromCharCode(97 + fromCol) + (8 - fromRow);
        const targetSquare = String.fromCharCode(97 + toCol) + (8 - toRow);
        const targetPiece = this.board[toRow][toCol];
        let notation = movedPiece + '-' + targetSquare;

        // Checkers capture logic
        if (this.mode === 'Checkers' && Math.abs(toRow - fromRow) === 2 && Math.abs(toCol - fromCol) === 2) {
            const captureRow = (fromRow + toRow) / 2;
            const captureCol = (fromCol + toCol) / 2;
            const capturedPiece = this.board[captureRow][captureCol];
            if (capturedPiece !== 0 && this.getPieceColor(captureRow, captureCol) !== pieceColor) {
                notation += 'x';
                this.board[captureRow][captureCol] = 0;
            }
        } else if (targetPiece !== 0) {
            notation += 'x';
        }

        this.board[toRow][toCol] = piece;
        this.board[fromRow][fromCol] = 0;

        if (this.mode === 'Chess' && pieceType === 6) {
            const promotionRow = pieceColor === 1 ? 0 : 7;
            if (toRow === promotionRow) {
                this.board[toRow][toCol] = pieceColor === 1 ? 2 : -2;
                notation += '=Q';
            }
        }

        if (this.mode === 'Checkers') {
            const promotionRow = pieceColor === 1 ? 0 : 7;
            if (pieceType === 7 && toRow === promotionRow) {
                this.board[toRow][toCol] = pieceColor === 1 ? 8 : -8;
                notation += '=K';
            }
        }

        this.moveHistory.push(notation);
        this.currentTurn = this.currentTurn === 1 ? 2 : 1;
        return true;
    }

    getValidMoves(row, col) {
        const moves = [];
        const piece = this.board[row][col];
        const pieceType = Math.abs(piece);
        const pieceColor = this.getPieceColor(row, col);
        if (pieceType === 0 || pieceColor === 0) return moves;

        if (this.mode === 'Chess') {
            if (pieceType === 6) { // Pawn
                const direction = pieceColor === 1 ? -1 : 1;
                const startRow = pieceColor === 1 ? 6 : 1;
                const newRow = row + direction;
                if (newRow >= 0 && newRow < 8) {
                    if (this.board[newRow][col] === 0) {
                        moves.push(newRow, col);
                        if (row === startRow && this.board[row + 2 * direction][col] === 0) {
                            moves.push(row + 2 * direction, col);
                        }
                    }
                    for (const dc of [-1, 1]) {
                        const captureCol = col + dc;
                        if (captureCol >= 0 && captureCol < 8) {
                            const targetPiece = this.board[newRow][captureCol];
                            if (targetPiece !== 0 && this.getPieceColor(newRow, captureCol) !== pieceColor) {
                                moves.push(newRow, captureCol);
                            }
                        }
                    }
                }
            } else if (pieceType === 5) { // Knight
                const knightMoves = [[-2, -1], [-2, 1], [-1, -2], [-1, 2], [1, -2], [1, 2], [2, -1], [2, 1]];
                for (const [dr, dc] of knightMoves) {
                    const newRow = row + dr;
                    const newCol = col + dc;
                    if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                        const target = this.board[newRow][newCol];
                        if (target === 0 || this.getPieceColor(newRow, newCol) !== pieceColor) {
                            moves.push(newRow, newCol);
                        }
                    }
                }
            } else if (pieceType === 4 || pieceType === 3 || pieceType === 2) {
                const directions = [];
                if (pieceType === 4 || pieceType === 2) {
                    directions.push([-1, -1], [-1, 1], [1, -1], [1, 1]);
                }
                if (pieceType === 3 || pieceType === 2) {
                    directions.push([0, -1], [0, 1], [-1, 0], [1, 0]);
                }
                for (const [dr, dc] of directions) {
                    for (let i = 1; i < 8; i++) {
                        const newRow = row + dr * i;
                        const newCol = col + dc * i;
                        if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8) break;
                        const target = this.board[newRow][newCol];
                        if (target === 0) {
                            moves.push(newRow, newCol);
                        } else {
                            if (this.getPieceColor(newRow, newCol) !== pieceColor) {
                                moves.push(newRow, newCol);
                            }
                            break;
                        }
                    }
                }
            } else if (pieceType === 1) { // King
                const directions = [[0, -1], [0, 1], [-1, 0], [1, 0], [-1, -1], [-1, 1], [1, -1], [1, 1]];
                for (const [dr, dc] of directions) {
                    const newRow = row + dr;
                    const newCol = col + dc;
                    if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                        const target = this.board[newRow][newCol];
                        if (target === 0 || this.getPieceColor(newRow, newCol) !== pieceColor) {
                            moves.push(newRow, newCol);
                        }
                    }
                }
            }
        } else {
            const forward = pieceColor === 1 ? -1 : 1;
            const backward = pieceColor === 1 ? 1 : -1;
            const canMoveBackward = pieceType === 8;
            const directions = [[forward, -1], [forward, 1]];
            if (canMoveBackward) {
                directions.push([backward, -1], [backward, 1]);
            }
            const captureMoves = [];
            for (const [dr, dc] of directions) {
                const newRow = row + dr;
                const newCol = col + dc;
                if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                    if (this.board[newRow][newCol] === 0) {
                        moves.push(newRow, newCol);
                    } else if (this.getPieceColor(newRow, newCol) !== pieceColor) {
                        const jumpRow = row + dr * 2;
                        const jumpCol = col + dc * 2;
                        if (jumpRow >= 0 && jumpRow < 8 && jumpCol >= 0 && jumpCol < 8 && this.board[jumpRow][jumpCol] === 0) {
                            captureMoves.push(jumpRow, jumpCol);
                        }
                    }
                }
            }
            if (captureMoves.length > 0) {
                return captureMoves;
            }
        }
        return moves;
    }

    getPieceType(row, col) {
        return Math.abs(this.board[row][col]);
    }

    getPieceColor(row, col) {
        if (this.board[row][col] === 0) return 0;
        return this.board[row][col] > 0 ? 1 : 2;
    }

    getCurrentTurn() {
        return this.currentTurn;
    }

    getMoveHistory() {
        return this.moveHistory;
    }

    getHintMoves(depth) {
        const hints = [];
        for (let row = 0; row < 8; row++) {
            for (let col = 0; col < 8; col++) {
                if (this.getPieceColor(row, col) === this.currentTurn) {
                    const moves = this.getValidMoves(row, col);
                    for (let i = 0; i < moves.length; i += 2) {
                        const toRow = moves[i];
                        const toCol = moves[i + 1];
                        const moveNotation = String.fromCharCode(97 + col) + (8 - row) + '-' + String.fromCharCode(97 + toCol) + (8 - toRow);
                        if (Math.abs(row - toRow) === 2 || Math.abs(col - toCol) === 2 || this.board[toRow][toCol] !== 0) {
                            hints.unshift(moveNotation);
                        } else {
                            hints.push(moveNotation);
                        }
                    }
                }
            }
        }
        if (!depth || depth < 1) depth = 1;
        return hints.slice(0, Math.min(depth, hints.length));
    }

    undo() {
        if (this.moveHistory.length === 0) return false;
        // Reset and replay all moves except the last one
        const history = [...this.moveHistory];
        this.reset();
        history.pop();
        for (const move of history) {
            const fromCol = move.charCodeAt(0) - 97;
            const fromRow = 8 - parseInt(move[1]);
            const toCol = move.charCodeAt(3) - 97;
            const toRow = 8 - parseInt(move[4]);
            this.makeMove(fromRow, fromCol, toRow, toCol);
        }
        return true;
    }

    replayHistory(count) {
        // Reset and replay first 'count' moves
        const history = [...this.moveHistory].slice(0, count);
        this.reset();
        for (const move of history) {
            const fromCol = move.charCodeAt(0) - 97;
            const fromRow = 8 - parseInt(move[1]);
            const toCol = move.charCodeAt(3) - 97;
            const toRow = 8 - parseInt(move[4]);
            this.makeMove(fromRow, fromCol, toRow, toCol);
        }
    }

    getStatusText() {
        return "Ready";
    }

    getGameModeName() {
        return this.mode;
    }
}

async function initWasm() {
    try {
        if (typeof createGameModule === 'function') {
            wasmModule = await createGameModule();
            console.log('WebAssembly module loaded successfully');
        } else {
            console.log('WebAssembly module not available, using JavaScript fallback');
            wasmModule = {
                GameInstance: JSGameInstance,
                GameMode: { Chess: 'Chess', Checkers: 'Checkers', ChineseCheckers: 'ChineseCheckers', ChineseCheckers4P: 'ChineseCheckers4P' }
            };
        }
        setupGame();
    } catch (error) {
        console.error('Failed to load WebAssembly module:', error);
        // Fallback to JavaScript
        wasmModule = {
            GameInstance: JSGameInstance,
            GameMode: { Chess: 'Chess', Checkers: 'Checkers', ChineseCheckers: 'ChineseCheckers', ChineseCheckers4P: 'ChineseCheckers4P' }
        };
        setupGame();
    }
}

function setupGame() {
    let mode;
    if (currentMode === 'Checkers') {
        mode = wasmModule.GameMode.Checkers;
    } else if (currentMode === 'ChineseCheckers') {
        mode = wasmModule.GameMode.ChineseCheckers;
    } else if (currentMode === 'ChineseCheckers4P') {
        mode = wasmModule.GameMode.ChineseCheckers4P;
    } else {
        mode = wasmModule.GameMode.Chess;
    }
    gameInstance = new wasmModule.GameInstance(mode);
    selectedSquare = null;
    validMoves = [];
    renderBoard();
    updateUI();
}

function renderBoard() {
    const boardElement = document.getElementById('chessboard');
    boardElement.innerHTML = '';

    for (let row = 7; row >= 0; row--) {
        for (let col = 0; col < 8; col++) {
            const square = document.createElement('div');
            square.className = 'square';
            square.classList.add((row + col) % 2 === 0 ? 'dark' : 'light');
            square.dataset.row = row;
            square.dataset.col = col;

            const pieceType = gameInstance.getPieceType(row, col);
            const pieceColor = gameInstance.getPieceColor(row, col);
            const boardType = currentMode.toLowerCase();

            if (pieceType !== 0 && pieceSymbols[boardType] && pieceSymbols[boardType][pieceType]) {
                square.textContent = pieceSymbols[boardType][pieceType][pieceColor] || '';
            }

            if (selectedSquare && selectedSquare.row === row && selectedSquare.col === col) {
                square.classList.add('selected');
            }

            if (validMoves.some(move => move.row === row && move.col === col)) {
                square.classList.add('valid-move');
                if (pieceType !== 0) {
                    square.classList.add('has-piece');
                }
            }

            square.addEventListener('click', () => handleSquareClick(row, col));
            boardElement.appendChild(square);
        }
    }
}

function handleSquareClick(row, col) {
    const pieceType = gameInstance.getPieceType(row, col);
    const pieceColor = gameInstance.getPieceColor(row, col);
    const currentTurnValue = gameInstance.getCurrentTurn();

    if (selectedSquare) {
        const sameSquare = selectedSquare.row === row && selectedSquare.col === col;
        if (sameSquare) {
            selectedSquare = null;
            validMoves = [];
            renderBoard();
            return;
        }

        const moveValid = validMoves.some(move => move.row === row && move.col === col);
        if (moveValid) {
            const success = gameInstance.makeMove(selectedSquare.row, selectedSquare.col, row, col);
            if (success) {
                selectedSquare = null;
                validMoves = [];
                renderBoard();
                updateUI();
            }
            return;
        }

        if (pieceColor === currentTurnValue && pieceType !== 0) {
            selectedSquare = { row, col };
            calculateValidMoves(row, col);
            renderBoard();
            return;
        }

        selectedSquare = null;
        validMoves = [];
        renderBoard();
        return;
    }

    if (pieceColor === currentTurnValue && pieceType !== 0) {
        selectedSquare = { row, col };
        calculateValidMoves(row, col);
        renderBoard();
    }
}

function calculateValidMoves(fromRow, fromCol) {
    validMoves = [];
    const rawMoves = gameInstance.getValidMoves(fromRow, fromCol);
    for (let index = 0; index < rawMoves.length; index += 2) {
        validMoves.push({ row: rawMoves[index], col: rawMoves[index + 1] });
    }
}

function updateUI() {
    const currentTurn = gameInstance.getCurrentTurn();
    const turnElement = document.getElementById('currentTurn');
    const moveCountElement = document.getElementById('moveCount');
    const gameModeElement = document.getElementById('gameModeLabel');
    const statusElement = document.getElementById('statusMessage');
    const undoButton = document.getElementById('undoButton');
    const replayButton = document.getElementById('replayButton');
    
    if (turnElement) turnElement.textContent = currentTurn === 1 ? "White's Turn" : "Black's Turn";
    if (moveCountElement) moveCountElement.textContent = gameInstance.getMoveHistory().length;
    if (gameModeElement) gameModeElement.textContent = gameInstance.getGameModeName();
    if (statusElement) statusElement.textContent = gameInstance.getStatusText();
    if (undoButton) undoButton.disabled = gameInstance.getMoveHistory().length === 0;
    if (replayButton) replayButton.disabled = gameInstance.getMoveHistory().length === 0;

    updateHistoryPanel();
}

function updateHistoryPanel() {
    const historyList = document.getElementById('historyList');
    if (!historyList) return;
    
    historyList.innerHTML = '';
    const history = gameInstance.getMoveHistory();
    history.forEach((notation, index) => {
        const entry = document.createElement('li');
        entry.textContent = notation;
        entry.dataset.index = index;
        entry.addEventListener('click', () => replayToIndex(index + 1));
        historyList.appendChild(entry);
    });
}

function resetGame() {
    setupGame();
}

function replayToIndex(index) {
    gameInstance.replayHistory(index);
    selectedSquare = null;
    validMoves = [];
    renderBoard();
    updateUI();
}

function requestHint() {
    const depthSelect = document.getElementById('hintDepth');
    const statusElement = document.getElementById('statusMessage');
    
    if (!depthSelect || !statusElement) {
        console.error('Hint controls not found');
        return;
    }
    
    const depth = parseInt(depthSelect.value, 10) || 1;
    const hints = gameInstance.getHintMoves(depth);
    
    if (hints.length > 0) {
        statusElement.textContent = `Hint (depth ${depth}): ${hints.join(', ')}`;
    } else {
        statusElement.textContent = `No hints available at depth ${depth}.`;
    }
}

function applyTheme(themeName) {
    const chessboard = document.getElementById('chessboard');
    const themeButtons = document.querySelectorAll('.theme-btn');
    
    if (!chessboard) return;
    
    chessboard.classList.remove('theme-classic', 'theme-blue', 'theme-green', 'theme-dark');
    chessboard.classList.add(`theme-${themeName}`);

    themeButtons.forEach(btn => {
        btn.classList.toggle('active', btn.dataset.theme === themeName);
    });
    localStorage.setItem('boardTheme', themeName);
}

function initThemes() {
    const themeButtons = document.querySelectorAll('.theme-btn');
    const savedTheme = localStorage.getItem('boardTheme') || 'classic';
    applyTheme(savedTheme);
    themeButtons.forEach(btn => {
        btn.addEventListener('click', () => {
            if (btn.dataset.theme) {
                applyTheme(btn.dataset.theme);
            }
        });
    });
}

function initSettings() {
    const modeSelect = document.getElementById('modeSelect');
    const hintDepth = document.getElementById('hintDepth');

    if (!modeSelect || !hintDepth) {
        console.warn('Settings controls not found');
        return;
    }

    modeSelect.addEventListener('change', () => {
        currentMode = modeSelect.value;
        setupGame();
    });

    hintDepth.addEventListener('change', () => {
        localStorage.setItem('hintDepth', hintDepth.value);
    });

    const savedDepth = localStorage.getItem('hintDepth');
    if (savedDepth) {
        hintDepth.value = savedDepth;
    }
}

function initControls() {
    const elements = {
        reset: document.getElementById('resetButton'),
        undo: document.getElementById('undoButton'),
        replay: document.getElementById('replayButton'),
        hint: document.getElementById('hintButton')
    };

    // Add event listeners only if elements exist
    if (elements.reset) {
        elements.reset.addEventListener('click', resetGame);
    }
    if (elements.undo) {
        elements.undo.addEventListener('click', () => {
            if (gameInstance.undo()) {
                selectedSquare = null;
                validMoves = [];
                renderBoard();
                updateUI();
            }
        });
    }
    if (elements.replay) {
        elements.replay.addEventListener('click', () => {
            replayToIndex(gameInstance.getMoveHistory().length);
        });
    }
    if (elements.hint) {
        elements.hint.addEventListener('click', requestHint);
    }
}

window.addEventListener('DOMContentLoaded', async () => {
    try {
        initThemes();
        initSettings();
        initControls();
        await initWasm();
    } catch (error) {
        console.error('Failed to initialize game:', error);
        const statusElement = document.getElementById('statusMessage');
        if (statusElement) {
            statusElement.textContent = 'Initialization failed - Check console';
        }
    }
});

// Global error handler
window.addEventListener('error', (event) => {
    console.error('Uncaught error:', event.error);
});

// Handle unhandled promise rejections
window.addEventListener('unhandledrejection', (event) => {
    console.error('Unhandled promise rejection:', event.reason);
});
