#include "Move.hpp"

Move::Move() : isCapture(false), causedPromotion(false), player(PlayerColor::None) {}

Move::Move(Position from, Position to, PlayerColor player) : Move()
{
    path.push_back(from);
    path.push_back(to);
    this->player = player;
}

void Move::addStep(Position landingSquare) { path.push_back(landingSquare); }

void Move::addCapture(Position capturedPos, PieceType capturedType)
{
    capturedPieces.push_back(CapturedPiece{capturedPos, capturedType});
    isCapture = true;
}

Position Move::getStart() const
{
    if (path.empty())
        return Position{-1, -1};
    return path.front();
}

Position Move::getEnd() const
{
    if (path.empty())
        return Position{-1, -1};
    return path.back();
}

int Move::getJumpCount() const { return capturedPieces.size(); }

bool Move::isMultiJump() const { return capturedPieces.size() > 1; }

bool Move::getIsCapture() const { return isCapture; }

const sLinkedList<Position>& Move::getPath() const { return path; }

const sLinkedList<CapturedPiece>& Move::getCapturedPieces() const { return capturedPieces; }

void Move::setCausedPromotion(bool promoted) { causedPromotion = promoted; }

bool Move::getCausedPromotion() const { return causedPromotion; }

std::string Move::toNotation() const
{
    if (path.empty())
        return "";

    std::ostringstream pathTaken;
    std::string separator = isCapture ? " x " : " -> ";

    for (int i = 0; i < path.size(); i++)
    {
        Position pos = path.at(i);
        if (i)
            pathTaken << separator;
        pathTaken << "(" << pos.row << "," << pos.col << ")";
    }

    if (causedPromotion)
        pathTaken << " (K)";

    return pathTaken.str();
}

void Move::setPlayer(PlayerColor p) { player = p; }

PlayerColor Move::getPlayer() const { return player; }