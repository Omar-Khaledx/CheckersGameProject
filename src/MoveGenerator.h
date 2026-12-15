#ifndef MOVE_GENERATOR_H
#define MOVE_GENERATOR_H

#include "Board.h"
#include "Move.h"
#include "Piece.h"
#include "LinkedList.h"

class MoveGenerator {
private:
    static constexpr int BOARD_SIZE = 8;

public:
    // Stateless utility class — prevent instantiation
    MoveGenerator() = delete;

    // Checks captures across all player pieces first; if any capture exists,
    // returns only captures to enforce mandatory captures.
    static LinkedList<Move> getAllLegalMoves(const Board& board, PlayerColor player);

    // Returns all legal moves for the piece at pos, respecting mandatory captures.
    static LinkedList<Move> getLegalMovesForPiece(const Board& board, Position pos, PlayerColor player);

    // Returns true if the player has at least one capture available on the board.
    static bool hasAnyCapture(const Board& board, PlayerColor player);

    // Appends all legal single-step diagonal moves for the piece at pos into outMoves.
    static void findSimpleMoves(const Board& board, Position pos, LinkedList<Move>& outMoves);

    // Recursive DFS exploring all multi-jump capture chains from currentPos.
    // Stops branching immediately if the piece lands on the promotion row and becomes a King.
    static void findCapturesDFS(Board& tempBoard, Position currentPos, Move& currentMove, LinkedList<Move>& outMoves);

    // Returns 2 forward diagonals for normal pieces, 4 diagonals for Kings.
    static void getMoveDirections(const Piece& piece, int outDirs[4][2], int& outDirCount);
};

#endif // MOVE_GENERATOR_H