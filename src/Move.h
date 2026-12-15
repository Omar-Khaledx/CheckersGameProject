#ifndef MOVE_H
#define MOVE_H

#include <string>
#include "Piece.h"
#include "LinkedList.h"

struct Position {
    int row;
    int col;

    Position(int r = 0, int c = 0) : row(r), col(c) {}
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

struct CapturedPiece {
    Position pos;
    PieceType type;

    CapturedPiece(Position p = Position(), PieceType t = PieceType::Empty)
        : pos(p), type(t) {}
};

class Move {
private:
    LinkedList<Position> path;
    LinkedList<CapturedPiece> capturedPieces;
    bool isCapture;
    bool causedPromotion;
    PlayerColor player;

    static std::string posToString(const Position& pos);

public:
    Move();
    Move(Position from, Position to, PlayerColor player);

    void addStep(Position landingSquare);
    void addCapture(Position capturedPos, PieceType capturedType);

    Position getStart() const;
    Position getEnd() const;
    int getJumpCount() const;
    bool isMultiJump() const;

    const LinkedList<Position>& getPath() const;
    const LinkedList<CapturedPiece>& getCapturedPieces() const;

    void setCausedPromotion(bool promoted);
    bool getCausedPromotion() const;

    bool getIsCapture() const;
    PlayerColor getPlayer() const;

    std::string toNotation() const;
};

#endif