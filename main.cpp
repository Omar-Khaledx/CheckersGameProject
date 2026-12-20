#include "mainwindow.h"
#include "core/Board.hpp"
#include "core/MoveGenerator.hpp"
#include <QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    // Test 1: Opening board (Red should have exactly 7 simple moves)
    Board b;
    sLinkedList<Move> openingMoves = MoveGenerator::getAllLegalMoves(b, PlayerColor::Red);
    std::cout << "Test 1 (Opening moves, expect 7): " << openingMoves.size() << std::endl;

    // Test 2: Mandatory capture (place a Black piece at (4,1); Red should have ONLY 2 captures)
    b.setPiece({4, 1}, Piece(PieceType::Black));
    sLinkedList<Move> forcedCaptures = MoveGenerator::getAllLegalMoves(b, PlayerColor::Red);
    std::cout << "Test 2 (Forced captures, expect 2): " << forcedCaptures.size() << std::endl;
    for (int i = 0; i < forcedCaptures.size(); i++)
        std::cout << "  " << forcedCaptures.at(i).toNotation() << std::endl;

    // Test 3: Double jump + King promotion cutoff
    // Clear the board manually
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            b.setPiece({r, c}, Piece(PieceType::Empty));

    b.setPiece({4, 1}, Piece(PieceType::Red));
    b.setPiece({3, 2}, Piece(PieceType::Black));
    b.setPiece({1, 4}, Piece(PieceType::Black));
    b.setPiece({1, 6}, Piece(PieceType::Black)); // Extra Black piece after row 0 (must NOT be jumped!)

    sLinkedList<Move> promoJumps = MoveGenerator::getAllLegalMoves(b, PlayerColor::Red);
    std::cout << "Test 3 (Double jump + King stop, expect 1): " << promoJumps.size() << std::endl;
    for (int i = 0; i < promoJumps.size(); i++)
        std::cout << "  " << promoJumps.at(i).toNotation() << std::endl;

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
