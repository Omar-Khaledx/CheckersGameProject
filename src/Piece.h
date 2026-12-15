#ifndef PIECE_H
#define PIECE_H

enum class PlayerColor {
    None,
    Red,
    Black
};

enum class PieceType {
    Empty,
    Red,
    RedKing,
    Black,
    BlackKing
};

constexpr int BOARD_SIZE = 8;

enum class GameStatus {
    Ongoing,
    RedWon,
    BlackWon,
    Draw
};

struct Position {
    int row = -1;
    int col = -1;

    constexpr bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }

    constexpr bool operator!=(const Position& other) const {
        return !(*this == other);
    }

    constexpr bool isValid() const {
        return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
    }
};

struct CapturedPiece {
    Position pos;
    PieceType type = PieceType::Empty;
};

class Piece {
private:
    PieceType type;

public:
    explicit Piece(PieceType type = PieceType::Empty);

    PieceType getType() const;
    void setType(PieceType type);

    PlayerColor getColor() const;
    bool isEmpty() const;
    bool isKing() const;
    bool isOpponentOf(PlayerColor color) const;

    void promote();
    void demote();
};

#endif
