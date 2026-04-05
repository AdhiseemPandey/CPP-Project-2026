import { ChessGame } from './chess-fallback.js';

const pieceSymbols = {
    1: { 1: '♙', 2: '♟' },
    2: { 1: '♘', 2: '♞' },
    3: { 1: '♗', 2: '♝' },
    4: { 1: '♖', 2: '♜' },
    5: { 1: '♕', 2: '♛' },
    6: { 1: '♔', 2: '♚' }
};

let game;
let selectedSquare = null;
let validMoves = [];

function initGame() {
    game = new ChessGame();
    renderBoard();
    updateTurnIndicator();
}

function renderBoard() {
    const boardElement = document.getElementById('chessboard');
    boardElement.innerHTML = '';

    for (let row = 7; row >= 0; row--) {
        for (let col = 0; col < 8; col++) {
            const square = document.createElement('div');
            square.className = 'square';
            square.className += (row + col) % 2 === 0 ? ' dark' : ' light';
            square.dataset.row = row;
            square.dataset.col = col;

            const pieceType = game.getPieceType(row, col);
            const pieceColor = game.getPieceColor(row, col);

            if (pieceType !== 0 && pieceSymbols[pieceType]) {
                square.textContent = pieceSymbols[pieceType][pieceColor];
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
    const pieceType = game.getPieceType(row, col);
    const pieceColor = game.getPieceColor(row, col);
    const currentTurn = game.getCurrentTurn();

    if (selectedSquare) {
        if (selectedSquare.row === row && selectedSquare.col === col) {
            selectedSquare = null;
            validMoves = [];
            renderBoard();
            return;
        }

        const moveValid = validMoves.some(move => move.row === row && move.col === col);

        if (moveValid) {
            const success = game.makeMove(selectedSquare.row, selectedSquare.col, row, col);
            if (success) {
                selectedSquare = null;
                validMoves = [];
                renderBoard();
                updateTurnIndicator();
                checkGameStatus();
            }
        } else if (pieceColor === currentTurn) {
            selectedSquare = { row, col };
            calculateValidMoves(row, col);
            renderBoard();
        } else {
            selectedSquare = null;
            validMoves = [];
            renderBoard();
        }
    } else {
        if (pieceColor === currentTurn && pieceType !== 0) {
            selectedSquare = { row, col };
            calculateValidMoves(row, col);
            renderBoard();
        }
    }
}

function calculateValidMoves(fromRow, fromCol) {
    validMoves = [];
    for (let row = 0; row < 8; row++) {
        for (let col = 0; col < 8; col++) {
            if (game.isValidMove(fromRow, fromCol, row, col)) {
                validMoves.push({ row, col });
            }
        }
    }
}

function updateTurnIndicator() {
    const currentTurn = game.getCurrentTurn();
    const turnElement = document.getElementById('currentTurn');
    turnElement.textContent = currentTurn === 1 ? "White's Turn" : "Black's Turn";
    turnElement.style.color = currentTurn === 1 ? '#2c3e50' : '#34495e';
}

function checkGameStatus() {
    if (game.isInCheck()) {
        const currentTurn = game.getCurrentTurn();
        const statusElement = document.getElementById('statusMessage');
        statusElement.textContent = `${currentTurn === 1 ? 'White' : 'Black'} is in Check!`;
    } else {
        document.getElementById('statusMessage').textContent = '';
    }
}

function resetGame() {
    game.reset();
    selectedSquare = null;
    validMoves = [];
    renderBoard();
    updateTurnIndicator();
    document.getElementById('statusMessage').textContent = '';
}

// Theme Management
function initThemes() {
    const themeButtons = document.querySelectorAll('.theme-btn');
    
    // Load saved theme from localStorage or default to classic
    const savedTheme = localStorage.getItem('chessTheme') || 'classic';
    applyTheme(savedTheme);
    
    themeButtons.forEach(btn => {
        btn.addEventListener('click', () => {
            const theme = btn.dataset.theme;
            applyTheme(theme);
            localStorage.setItem('chessTheme', theme);
        });
    });
}

function applyTheme(themeName) {
    const chessboard = document.getElementById('chessboard');
    const themeButtons = document.querySelectorAll('.theme-btn');
    
    // Remove all theme classes
    chessboard.classList.remove('theme-classic', 'theme-blue', 'theme-green', 'theme-dark');
    
    // Add new theme class
    chessboard.classList.add(`theme-${themeName}`);
    
    // Update active button
    themeButtons.forEach(btn => {
        btn.classList.remove('active');
        if (btn.dataset.theme === themeName) {
            btn.classList.add('active');
        }
    });
}

document.addEventListener('DOMContentLoaded', () => {
    initGame();
    initThemes();
    document.getElementById('resetButton').addEventListener('click', resetGame);
});
