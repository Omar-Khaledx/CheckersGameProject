#include "MoveGenerator.h"

LinkedList<Move> MoveGenerator::getAllLegalMoves(const Board& board, PlayerColor player) {
    LinkedList<Move> captureMoves;
    Board tempBoard = board;

    // 1. Check captures across all player pieces first
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Position pos(r, c);
            if (board.isEmptySquare(pos)) {
                continue;
            }

            Piece piece = board.getPiece(pos);
            if (piece.getColor() != player) {
                continue;
            }

            Move initialMove;
            findCapturesDFS(tempBoard, pos, initialMove, captureMoves);
        }
    }

    // Enforce mandatory capture rule
    if (!captureMoves.isEmpty()) {
        return captureMoves;
    }

    // 2. No captures available — gather all simple diagonal moves
    LinkedList<Move> simpleMoves;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Position pos(r, c);
            if (board.isEmptySquare(pos)) {
                continue;
            }

            if (board.getPiece(pos).getColor() == player) {
                findSimpleMoves(board, pos, simpleMoves);
            }
        }
    }

    return simpleMoves;
}

LinkedList<Move> MoveGenerator::getLegalMovesForPiece(const Board& board, Position pos, PlayerColor player) {
    LinkedList<Move> moves;

    if (!board.isInsideBoard(pos.row, pos.col) || board.isEmptySquare(pos)) {
        return moves;
    }

    if (board.getPiece(pos).getColor() != player) {
        return moves;
    }

    // Check captures for this specific piece
    Board tempBoard = board;
    Move initialMove;
    findCapturesDFS(tempBoard, pos, initialMove, moves);

    if (!moves.isEmpty()) {
        return moves;
    }

    // If another piece belonging to player can capture, this piece has no legal moves
    if (hasAnyCapture(board, player)) {
        return moves;
    }

    // Otherwise, find simple moves for this piece
    findSimpleMoves(board, pos, moves);
    return moves;
}

bool MoveGenerator::hasAnyCapture(const Board& board, PlayerColor player) {
    int dirs[4][2];
    int dirCount = 0;

    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            Position pos(r, c);
            if (board.isEmptySquare(pos)) {
                continue;
            }

            Piece piece = board.getPiece(pos);
            if (piece.getColor() != player) {
                continue;
            }

            getMoveDirections(piece, dirs, dirCount);

            for (int i = 0; i < dirCount; ++i) {
                int midRow = r + dirs[i][0];
                int midCol = c + dirs[i][1];
                int landRow = r + 2 * dirs[i][0];
                int landCol = c + 2 * dirs[i][1];

                if (!board.isInsideBoard(landRow, landCol)) {
                    continue;
                }

                Position midPos(midRow, midCol);
                Position landPos(landRow, landCol);

                if (!board.isEmptySquare(landPos)) {
                    continue;
                }

                Piece midPiece = board.getPiece(midPos);
                if (!midPiece.isEmpty() && midPiece.isOpponentOf(player)) {
                    return true;
                }
            }
        }
    }

    return false;
}

void MoveGenerator::findSimpleMoves(const Board& board, Position pos, LinkedList<Move>& outMoves) {
    if (!board.isInsideBoard(pos.row, pos.col) || board.isEmptySquare(pos)) {
        return;
    }

    Piece piece = board.getPiece(pos);
    PlayerColor player = piece.getColor();

    int dirs[4][2];
    int dirCount = 0;
    getMoveDirections(piece, dirs, dirCount);

    for (int i = 0; i < dirCount; ++i) {
        int targetRow = pos.row + dirs[i][0];
        int targetCol = pos.col + dirs[i][1];

        if (!board.isInsideBoard(targetRow, targetCol)) {
            continue;
        }

        Position target(targetRow, targetCol);
        if (board.isEmptySquare(target)) {
            Move move(pos, target, player);

            if (!piece.isKing() && board.isPromotionRow(target, player)) {
                move.setCausedPromotion(true);
            }

            outMoves.pushBack(move);
        }
    }
}

void MoveGenerator::findCapturesDFS(Board& tempBoard, Position currentPos, Move& currentMove, LinkedList<Move>& outMoves) {
    Piece movingPiece = tempBoard.getPiece(currentPos);
    if (movingPiece.isEmpty()) {
        return;
    }

    PlayerColor player = movingPiece.getColor();

    int dirs[4][2];
    int dirCount = 0;
    getMoveDirections(movingPiece, dirs, dirCount);

    bool foundContinuation = false;

    for (int i = 0; i < dirCount; ++i) {
        int midRow = currentPos.row + dirs[i][0];
        int midCol = currentPos.col + dirs[i][1];
        int landRow = currentPos.row + 2 * dirs[i][0];
        int landCol = currentPos.col + 2 * dirs[i][1];

        if (!tempBoard.isInsideBoard(landRow, landCol)) {
            continue;
        }

        Position midPos(midRow, midCol);
        Position landPos(landRow, landCol);

        if (!tempBoard.isEmptySquare(landPos)) {
            continue;
        }

        Piece capturedPiece = tempBoard.getPiece(midPos);
        if (capturedPiece.isEmpty() || !capturedPiece.isOpponentOf(player)) {
            continue;
        }

        foundContinuation = true;

        // Build the next jump state using Move's constructor on the first jump
        // so start position and player are properly initialized
        Move nextMove = currentMove.getIsCapture()
                            ? currentMove
                            : Move(currentPos, landPos, player);
        if (currentMove.getIsCapture()) {
            nextMove.addStep(landPos);
        }
        nextMove.addCapture(midPos, capturedPiece.getType());

        // Apply jump on tempBoard
        tempBoard.setPiece(currentPos, Piece(PieceType::Empty));
        tempBoard.setPiece(midPos, Piece(PieceType::Empty));
        tempBoard.setPiece(landPos, movingPiece);

        // Immediately stop branching if a normal piece lands on its promotion row
        if (!movingPiece.isKing() && tempBoard.isPromotionRow(landPos, player)) {
            nextMove.setCausedPromotion(true);
            outMoves.pushBack(nextMove);
        } else {
            findCapturesDFS(tempBoard, landPos, nextMove, outMoves);
        }

        // Backtrack: restore tempBoard
        tempBoard.setPiece(landPos, Piece(PieceType::Empty));
        tempBoard.setPiece(midPos, capturedPiece);
        tempBoard.setPiece(currentPos, movingPiece);
    }

    // Leaf node of a valid capture sequence
    if (!foundContinuation && currentMove.getIsCapture()) {
        outMoves.pushBack(currentMove);
    }
}

void MoveGenerator::getMoveDirections(const Piece& piece, int outDirs[4][2], int& outDirCount) {
    if (piece.isEmpty() || piece.getColor() == PlayerColor::None) {
        outDirCount = 0;
        return;
    }

    if (piece.isKing()) {
        outDirs[0][0] = -1; outDirs[0][1] = -1;
        outDirs[1][0] = -1; outDirs[1][1] =  1;
        outDirs[2][0] =  1; outDirs[2][1] = -1;
        outDirs[3][0] =  1; outDirs[3][1] =  1;
        outDirCount = 4;
        return;
    }

    // Assumes Red starts on rows 5-7 (moves up: -1) and Black starts on rows 0-2 (moves down: +1).
    // Swap -1 and 1 here if your Board::reset() / Board::isPromotionRow() uses the opposite orientation.
    int forwardRow = (piece.getColor() == PlayerColor::Red) ? -1 : 1;
    outDirs[0][0] = forwardRow; outDirs[0][1] = -1;
    outDirs[1][0] = forwardRow; outDirs[1][1] =  1;
    outDirCount = 2;
}