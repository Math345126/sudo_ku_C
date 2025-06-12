#include "sudokuGUIWindow.h"

#include <QApplication>
#include "sudokuterminal.h"

int main(int argc, char *argv[])
{
    //SudokuTerminal();
    QApplication a(argc, argv);
    SudokuGUIWindow w;
    w.show();
    return a.exec();
}
