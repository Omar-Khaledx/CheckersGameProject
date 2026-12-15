#include "Move.h"
#include <sstream>

Move::Move()
    : isCapture(false), causedPromotion(false), player(PlayerColor::None) {}

Move::Move(Position from, Position to, PlayerColor player)
    : isCapture(false), causedPromotion(false), player(player) {
    path.pushBack(from);
    path.pushBack(to);
}

void Move::addStep(Position landingSquare) {
    path.pushBack(landingSquare);
}

void Move::addCapture(Position capturedPos, PieceType capturedType) {
    capturedPieces.pushBack(CapturedPiece(capturedPos, capturedType));
    isCapture = true;
}

Position Move::getStart() const {
    if (path.isEmpty()) {
        return Position(-1, -1);
    }
    return path.get(0);
}

Position Move::getEnd() const {
    if (path.isEmpty()) {
        return Position(-1, -1);
    }
    return path.get(path.size() - 1);
}

int Move::getJumpCount() const {
    return capturedPieces.size();
}

bool Move::isMultiJump() const {
    return capturedPieces.size() > 1;
}

const LinkedList<Position>& Move::getPath() const {
    return path;
}

const LinkedList<CapturedPiece>& Move::getCapturedPieces() const {
    return capturedPieces;
}

void Move::setCausedPromotion(bool promoted) {
    causedPromotion = promoted;
}

bool Move::getCausedPromotion() const {
    return causedPromotion;
}

bool Move::getIsCapture() const {
    return isCapture;
}

PlayerColor Move::getPlayer() const {
    return player;
}

std::string Move::posToString(const Position& pos) {
    // Converts (row, col) to standard algebraic notation (e.g., (5, 0) -> "a3" on an 8x8 board)
    char colChar = static_cast<char>('a' + pos.col);
    int rowNum = 8 - pos.row;
    return std::string(1, colChar) + std::to_string(rowNum);
}

std::string Move::toNotation() const {
    if (path.isEmpty()) {
        return "";
    }

    std::ostringstream oss;
    std::string separator = isCapture ? "x" : "-";

    for (int i = 0; i < path.size(); ++i) {
        if (i > 0) {
            oss << separator;
        }
        oss << posToString(path.get(i));
    }

    if (causedPromotion) {
        oss << "(K)";
    }

    return oss.str();
}