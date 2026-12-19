#ifndef BOARD_HPP
#define BOARD_HPP

#include "Types.hpp"
#include "Piece.hpp"
#include "Move.hpp"

class Board
{
private:
    Piece grid[8][8];
    int redCount;
    int blackCount;
public:
    Board();

    void reset(); // Places 12 Red pieces on rows 5–7 and 12 Black pieces on rows 0–2 on dark squares only
    Piece getPiece(Position pos) const;
    void setPiece(Position pos, Piece piece);

    bool isInsideBoard(int row, int col) const;
    bool isDarkSquare(int row, int col) const;
    bool isEmptySquare(Position pos) const;
    bool isPromotionRow(Position pos, PlayerColor color) const;

    int getPieceCount(PlayerColor color) const;
    void recountPieces();

    void applyMove(const Move& move);
    void revertMove(const Move& move);
};

#endif // BOARD_HPP
