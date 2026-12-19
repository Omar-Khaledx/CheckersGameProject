#ifndef MOVE_HPP
#define MOVE_HPP

#include "Types.hpp"
#include "../data_structures/LinkedList.hpp"
#include <string>
#include <sstream>

class Move
{
private:
    sLinkedList<Position> path;
    sLinkedList<CapturedPiece> capturedPieces;
    bool isCapture;
    bool causedPromotion;
    PlayerColor player;
public:
    Move();
    Move(Position from, Position to, PlayerColor player);
    void addStep(Position landingSquare);
    void addCapture(Position capturedPos, PieceType capturedType);
    Position getStart() const;
    Position getEnd() const;
    int getJumpCount() const;
    bool isMultiJump() const;
    bool getIsCapture() const;
    const sLinkedList<Position>& getPath() const;
    const sLinkedList<CapturedPiece>& getCapturedPieces() const;
    void setCausedPromotion(bool promoted);
    bool getCausedPromotion() const;
    std::string toNotation() const;
    void setPlayer(PlayerColor p);
    PlayerColor getPlayer() const;
};

#endif // MOVE_HPP
