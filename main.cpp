#include "mainwindow.h"
#include "game/Game.hpp"
#include <QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    Game g;

    // 1. Selecting (5,0) should highlight (4,1)
    bool picked = g.selectSquare({5, 0});
    std::cout << "Pick (5,0): " << picked
              << " | Dots (expect 1): " << g.getHighlightedDestinations().size() << std::endl;

    // 2. Move to (4,1) -> turn switches to Black, undoStack size = 1
    bool moved = g.selectSquare({4, 1});
    std::cout << "Move to (4,1): " << moved
              << " | Turn is Black (expect 1): " << (g.getCurrentTurn() == PlayerColor::Black)
              << " | Undo size (expect 1): " << g.getUndoStack().size() << std::endl;

    // 3. Undo -> back to Red, piece back at (5,0)
    bool undone = g.undoTurn();
    std::cout << "Undo: " << undone
              << " | Turn is Red (expect 1): " << (g.getCurrentTurn() == PlayerColor::Red)
              << " | (5,0) is Red (expect 1): " << (g.getBoard().getPiece({5, 0}).getType() == PieceType::Red)
              << " | (4,1) empty (expect 1): " << g.getBoard().getPiece({4, 1}).isEmpty() << std::endl;

    // 4. Redo -> move re-applied cleanly
    bool redone = g.redoTurn();
    std::cout << "Redo: " << redone
              << " | Turn is Black (expect 1): " << (g.getCurrentTurn() == PlayerColor::Black)
              << " | (4,1) is Red (expect 1): " << (g.getBoard().getPiece({4, 1}).getType() == PieceType::Red) << std::endl;

    // 5. Undo twice -> second call must safely return false
    g.undoTurn();
    std::cout << "Undo past start (expect 0): " << g.undoTurn() << std::endl;

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
