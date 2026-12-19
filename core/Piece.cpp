#include "Piece.hpp"

Piece::Piece(PieceType type) : type(type) {}

PieceType Piece::getType() const { return type; }

void Piece::setType(PieceType type) { this->type = type; }

PlayerColor Piece::getColor() const
{
    if (type == PieceType::Red || type == PieceType::RedKing)
        return PlayerColor::Red;
    if (type == PieceType::Black || type == PieceType::BlackKing)
        return PlayerColor::Black;
    return PlayerColor::None;
}

bool Piece::isEmpty() const
{
    if (type == PieceType::Empty)
        return true;
    return false;
}

bool Piece::isKing() const
{
    if (type == PieceType::RedKing || type == PieceType::BlackKing)
        return true;
    return false;
}

bool Piece::isOpponentOf(PlayerColor color) const
{
    if ((type == PieceType::Red || type == PieceType::RedKing) && color == PlayerColor::Black)
        return true;
    if ((type == PieceType::Black || type == PieceType::BlackKing) && color == PlayerColor::Red)
        return true;
    return false;
}

void Piece::promote()
{
    if (type == PieceType::Red)
        type = PieceType::RedKing;
    else if (type == PieceType::Black)
        type = PieceType::BlackKing;
}

void Piece::demote()
{
    if (type == PieceType::RedKing)
        type = PieceType::Red;
    else if (type == PieceType::BlackKing)
        type = PieceType::Black;
}