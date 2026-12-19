#ifndef PIECE_HPP
#define PIECE_HPP

#include "Types.hpp"

class Piece
{
private:
    PieceType type;
public:
    Piece(PieceType type = PieceType::Empty);
    PieceType getType() const;
    void setType(PieceType type);
    PlayerColor getColor() const;
    bool isEmpty() const;
    bool isKing() const;
    bool isOpponentOf(PlayerColor color) const;
    void promote();
    void demote();
};

#endif // PIECE_HPP
