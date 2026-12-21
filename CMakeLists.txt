cmake_minimum_required(VERSION 3.19)
project(CheckersGameProject LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(CheckersGameProject
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    data_structures/LinkedList.hpp
    data_structures/Stack.hpp
    data_structures/Queue.hpp
    core/Types.hpp
    core/Piece.hpp
    core/Piece.cpp
    core/Move.hpp
    core/Move.cpp
    core/Board.hpp
    core/Board.cpp
    core/MoveGenerator.hpp
    core/MoveGenerator.cpp
    game/Game.hpp
    game/Game.cpp
)

target_link_libraries(CheckersGameProject
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS CheckersGameProject
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET CheckersGameProject
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
