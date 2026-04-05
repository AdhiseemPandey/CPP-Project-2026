class ChessGame {
    constructor() {
        this.EMPTY = 0;
        this.PAWN = 1;
        this.KNIGHT = 2;
        this.BISHOP = 3;
        this.ROOK = 4;
        this.QUEEN = 5;
        this.KING = 6;

        this.NONE = 0;
        this.WHITE = 1;
        this.BLACK = 2;

        this.board = [];
        this.currentTurn = this.WHITE;
        this.whiteKingMoved = false;
        this.blackKingMoved = false;
        this.whiteRookKingsideMoved = false;
        this.whiteRookQueensideMoved = false;
        this.blackRookKingsideMoved = false;
        this.blackRookQueensideMoved = false;
        this.enPassantFile = -1;

        this.initializeBoard();
    }

    initializeBoard() {
        this.board = Array(8).fill(null).map(() =>
            Array(8).fill(null).map(() => ({ type: this.EMPTY, color: this.NONE }))
        );

        this.board[0][0] = { type: this.ROOK, color: this.WHITE };
        this.board[0][1] = { type: this.KNIGHT, color: this.WHITE };
        this.board[0][2] = { type: this.BISHOP, color: this.WHITE };
        this.board[0][3] = { type: this.QUEEN, color: this.WHITE };
        this.board[0][4] = { type: this.KING, color: this.WHITE };
        this.board[0][5] = { type: this.BISHOP, color: this.WHITE };
        this.board[0][6] = { type: this.KNIGHT, color: this.WHITE };
        this.board[0][7] = { type: this.ROOK, color: this.WHITE };

        for (let col = 0; col < 8; col++) {
            this.board[1][col] = { type: this.PAWN, color: this.WHITE };
        }

        this.board[7][0] = { type: this.ROOK, color: this.BLACK };
        this.board[7][1] = { type: this.KNIGHT, color: this.BLACK };
        this.board[7][2] = { type: this.BISHOP, color: this.BLACK };
        this.board[7][3] = { type: this.QUEEN, color: this.BLACK };
        this.board[7][4] = { type: this.KING, color: this.BLACK };
        this.board[7][5] = { type: this.BISHOP, color: this.BLACK };
        this.board[7][6] = { type: this.KNIGHT, color: this.BLACK };
        this.board[7][7] = { type: this.ROOK, color: this.BLACK };

        for (let col = 0; col < 8; col++) {
            this.board[6][col] = { type: this.PAWN, color: this.BLACK };
        }
    }

    isInBounds(row, col) {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    getPieceType(row, col) {
        if (!this.isInBounds(row, col)) return 0;
        return this.board[row][col].type;
    }

    getPieceColor(row, col) {
        if (!this.isInBounds(row, col)) return 0;
        return this.board[row][col].color;
    }

    getCurrentTurn() {
        return this.currentTurn;
    }

    canPieceAttackSquare(fromRow, fromCol, toRow, toCol) {
        const piece = this.board[fromRow][fromCol];

        if (piece.type === this.PAWN) {
            const direction = piece.color === this.WHITE ? 1 : -1;
            if (toRow === fromRow + direction && (toCol === fromCol - 1 || toCol === fromCol + 1)) {
                return true;
            }
        } else if (piece.type === this.KNIGHT) {
            const dr = Math.abs(toRow - fromRow);
            const dc = Math.abs(toCol - fromCol);
            if ((dr === 2 && dc === 1) || (dr === 1 && dc === 2)) {
                return true;
            }
        } else if (piece.type === this.BISHOP || piece.type === this.QUEEN) {
            if (Math.abs(toRow - fromRow) === Math.abs(toCol - fromCol)) {
                const dr = toRow > fromRow ? 1 : -1;
                const dc = toCol > fromCol ? 1 : -1;
                let r = fromRow + dr;
                let c = fromCol + dc;
                while (r !== toRow || c !== toCol) {
                    if (this.board[r][c].type !== this.EMPTY) return false;
                    r += dr;
                    c += dc;
                }
                return true;
            }
        }

        if (piece.type === this.ROOK || piece.type === this.QUEEN) {
            if (toRow === fromRow || toCol === fromCol) {
                const dr = toRow > fromRow ? 1 : (toRow < fromRow ? -1 : 0);
                const dc = toCol > fromCol ? 1 : (toCol < fromCol ? -1 : 0);
                let r = fromRow + dr;
                let c = fromCol + dc;
                while (r !== toRow || c !== toCol) {
                    if (this.board[r][c].type !== this.EMPTY) return false;
                    r += dr;
                    c += dc;
                }
                return true;
            }
        }

        if (piece.type === this.KING) {
            if (Math.abs(toRow - fromRow) <= 1 && Math.abs(toCol - fromCol) <= 1) {
                return true;
            }
        }

        return false;
    }

    isSquareUnderAttack(row, col, attackingColor) {
        for (let r = 0; r < 8; r++) {
            for (let c = 0; c < 8; c++) {
                if (this.board[r][c].color === attackingColor) {
                    if (this.canPieceAttackSquare(r, c, row, col)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    isKingInCheck(kingColor) {
        let kingRow = -1, kingCol = -1;
        for (let r = 0; r < 8; r++) {
            for (let c = 0; c < 8; c++) {
                if (this.board[r][c].type === this.KING && this.board[r][c].color === kingColor) {
                    kingRow = r;
                    kingCol = c;
                    break;
                }
            }
            if (kingRow !== -1) break;
        }

        if (kingRow === -1) return false;

        const enemyColor = kingColor === this.WHITE ? this.BLACK : this.WHITE;
        return this.isSquareUnderAttack(kingRow, kingCol, enemyColor);
    }

    isInCheck() {
        return this.isKingInCheck(this.currentTurn);
    }

    isValidMove(fromRow, fromCol, toRow, toCol) {
        if (!this.isInBounds(fromRow, fromCol) || !this.isInBounds(toRow, toCol)) {
            return false;
        }

        const piece = this.board[fromRow][fromCol];

        if (piece.type === this.EMPTY || piece.color !== this.currentTurn) {
            return false;
        }

        if (fromRow === toRow && fromCol === toCol) {
            return false;
        }

        const target = this.board[toRow][toCol];
        if (target.color === piece.color) {
            return false;
        }

        let validMove = false;

        switch (piece.type) {
            case this.PAWN: {
                const direction = piece.color === this.WHITE ? 1 : -1;
                const startRow = piece.color === this.WHITE ? 1 : 6;

                if (toCol === fromCol && target.type === this.EMPTY) {
                    if (toRow === fromRow + direction) {
                        validMove = true;
                    } else if (fromRow === startRow && toRow === fromRow + 2 * direction) {
                        if (this.board[fromRow + direction][fromCol].type === this.EMPTY) {
                            validMove = true;
                        }
                    }
                } else if (Math.abs(toCol - fromCol) === 1 && toRow === fromRow + direction) {
                    if (target.type !== this.EMPTY) {
                        validMove = true;
                    } else if (toCol === this.enPassantFile) {
                        const enPassantRow = piece.color === this.WHITE ? 4 : 3;
                        if (fromRow === enPassantRow) {
                            validMove = true;
                        }
                    }
                }
                break;
            }
            case this.KNIGHT: {
                const dr = Math.abs(toRow - fromRow);
                const dc = Math.abs(toCol - fromCol);
                validMove = (dr === 2 && dc === 1) || (dr === 1 && dc === 2);
                break;
            }
            case this.BISHOP: {
                if (Math.abs(toRow - fromRow) === Math.abs(toCol - fromCol)) {
                    const dr = toRow > fromRow ? 1 : -1;
                    const dc = toCol > fromCol ? 1 : -1;
                    let r = fromRow + dr;
                    let c = fromCol + dc;
                    validMove = true;
                    while (r !== toRow || c !== toCol) {
                        if (this.board[r][c].type !== this.EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case this.ROOK: {
                if (toRow === fromRow || toCol === fromCol) {
                    const dr = toRow > fromRow ? 1 : (toRow < fromRow ? -1 : 0);
                    const dc = toCol > fromCol ? 1 : (toCol < fromCol ? -1 : 0);
                    let r = fromRow + dr;
                    let c = fromCol + dc;
                    validMove = true;
                    while (r !== toRow || c !== toCol) {
                        if (this.board[r][c].type !== this.EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case this.QUEEN: {
                const diagonal = Math.abs(toRow - fromRow) === Math.abs(toCol - fromCol);
                const straight = toRow === fromRow || toCol === fromCol;

                if (diagonal || straight) {
                    const dr = toRow > fromRow ? 1 : (toRow < fromRow ? -1 : 0);
                    const dc = toCol > fromCol ? 1 : (toCol < fromCol ? -1 : 0);
                    let r = fromRow + dr;
                    let c = fromCol + dc;
                    validMove = true;
                    while (r !== toRow || c !== toCol) {
                        if (this.board[r][c].type !== this.EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case this.KING: {
                if (Math.abs(toRow - fromRow) <= 1 && Math.abs(toCol - fromCol) <= 1) {
                    validMove = true;
                }
                break;
            }
        }

        if (!validMove) return false;

        const originalTo = { ...this.board[toRow][toCol] };
        this.board[toRow][toCol] = { ...piece };
        this.board[fromRow][fromCol] = { type: this.EMPTY, color: this.NONE };

        const inCheck = this.isKingInCheck(piece.color);

        this.board[fromRow][fromCol] = { ...piece };
        this.board[toRow][toCol] = originalTo;

        return !inCheck;
    }

    makeMove(fromRow, fromCol, toRow, toCol) {
        if (!this.isValidMove(fromRow, fromCol, toRow, toCol)) {
            return false;
        }

        const piece = this.board[fromRow][fromCol];

        this.enPassantFile = -1;

        if (piece.type === this.PAWN) {
            const direction = piece.color === this.WHITE ? 1 : -1;
            if (Math.abs(toRow - fromRow) === 2) {
                this.enPassantFile = fromCol;
            }

            if (toCol !== fromCol && this.board[toRow][toCol].type === this.EMPTY) {
                this.board[fromRow][toCol] = { type: this.EMPTY, color: this.NONE };
            }

            if ((piece.color === this.WHITE && toRow === 7) || (piece.color === this.BLACK && toRow === 0)) {
                this.board[toRow][toCol] = { type: this.QUEEN, color: piece.color };
                this.board[fromRow][fromCol] = { type: this.EMPTY, color: this.NONE };
                this.currentTurn = this.currentTurn === this.WHITE ? this.BLACK : this.WHITE;
                return true;
            }
        }

        if (piece.type === this.KING) {
            if (piece.color === this.WHITE) this.whiteKingMoved = true;
            else this.blackKingMoved = true;
        }

        if (piece.type === this.ROOK) {
            if (piece.color === this.WHITE) {
                if (fromCol === 0) this.whiteRookQueensideMoved = true;
                if (fromCol === 7) this.whiteRookKingsideMoved = true;
            } else {
                if (fromCol === 0) this.blackRookQueensideMoved = true;
                if (fromCol === 7) this.blackRookKingsideMoved = true;
            }
        }

        this.board[toRow][toCol] = { ...piece };
        this.board[fromRow][fromCol] = { type: this.EMPTY, color: this.NONE };

        this.currentTurn = this.currentTurn === this.WHITE ? this.BLACK : this.WHITE;
        return true;
    }

    reset() {
        this.currentTurn = this.WHITE;
        this.whiteKingMoved = false;
        this.blackKingMoved = false;
        this.whiteRookKingsideMoved = false;
        this.whiteRookQueensideMoved = false;
        this.blackRookKingsideMoved = false;
        this.blackRookQueensideMoved = false;
        this.enPassantFile = -1;
        this.initializeBoard();
    }
}

export { ChessGame };
