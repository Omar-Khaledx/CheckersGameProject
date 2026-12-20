#include "Board.hpp"

Board::Board() { reset(); }

void Board::reset()
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            grid[row][col] = Piece(PieceType::Empty);

            if (isDarkSquare(row, col))
            {
                if (row <= 2)
                    grid[row][col] = Piece(PieceType::Black);
                else if (row >= 5)
                    grid[row][col] = Piece(PieceType::Red);
            }
        }
    }

    redCount = blackCount = 12;
}

Piece Board::getPiece(Position pos) const
{
    if (!pos.isValid())
        return Piece(PieceType::Empty);
    return grid[pos.row][pos.col];
}

void Board::setPiece(Position pos, Piece piece)
{
    if (!pos.isValid())
        return;
    grid[pos.row][pos.col] = piece;
}

bool Board::isInsideBoard(int row, int col) const { return Position{row, col}.isValid(); }

bool Board::isDarkSquare(int row, int col) const { return (row + col) % 2 == 1; }

bool Board::isEmptySquare(Position pos) const { return pos.isValid() && grid[pos.row][pos.col].isEmpty(); }

bool Board::isPromotionRow(Position pos, PlayerColor color) const
{
    if (color == PlayerColor::Red && pos.row == 0)
        return true;
    if (color == PlayerColor::Black && pos.row == 7)
        return true;
    return false;
}

int Board::getPieceCount(PlayerColor color) const
{
    if (color == PlayerColor::Red)
        return redCount;
    if (color == PlayerColor::Black)
        return blackCount;
    return 0;
}

void Board::recountPieces()
{
    redCount = blackCount = 0;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            PlayerColor color = grid[row][col].getColor();

            if (color == PlayerColor::Red)
                redCount++;
            else if (color == PlayerColor::Black)
                blackCount++;
        }
    }
}

void Board::applyMove(const Move& move)
{
    Position start = move.getStart();
    Position end = move.getEnd();
    if (!start.isValid() || !end.isValid())
        return;

    Piece movingPiece = getPiece(start);
    setPiece(start, Piece(PieceType::Empty));

    const sLinkedList<CapturedPiece>& captures = move.getCapturedPieces();
    for (int i = 0; i < captures.size(); i++)
    {
        CapturedPiece cap = captures.at(i);
        setPiece(cap.pos, Piece(PieceType::Empty));
    }

    if (move.getCausedPromotion())
        movingPiece.promote();

    setPiece(end, movingPiece);
    recountPieces();
}

void Board::revertMove(const Move& move)
{
    Position start = move.getStart();
    Position end = move.getEnd();
    if (!start.isValid() || !end.isValid())
        return;

    Piece movingPiece = getPiece(end);
    setPiece(end, Piece(PieceType::Empty));

    if (move.getCausedPromotion())
        movingPiece.demote();

    setPiece(start, movingPiece);
    const sLinkedList<CapturedPiece>& captures = move.getCapturedPieces();
    for (int i = 0; i < captures.size(); i++)
    {
        CapturedPiece cap = captures.at(i);
        setPiece(cap.pos, Piece(cap.type));
    }

    recountPieces();
}