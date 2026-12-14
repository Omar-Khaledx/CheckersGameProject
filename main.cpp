#include "mainwindow.h"
#include "data_structures/LinkedList.hpp"
#include <QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    // --- Quick LinkedList test ---
    sLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);

    std::cout << "Size: " << list.size() << std::endl;
    std::cout << "Front: " << list.front() << ", Back: " << list.back() << std::endl;
    std::cout << "Contains 20? " << (list.contains(20) ? "Yes" : "No") << std::endl;
    // -----------------------------

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
