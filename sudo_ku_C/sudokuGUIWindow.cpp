#include "sudokuGUIWindow.h"
#include "ui_sudokuGUIWindow.h"

#include <iostream>

SudokuGUIWindow::SudokuGUIWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SudokuGUIWindow)
{
    ui->setupUi(this);
    connect(ui->checkBox,SIGNAL(stateChanged(int)),ui->sudokuwidget,SLOT(switchNote(int)));
    connect(ui->checkBox_2,SIGNAL(stateChanged(int)),ui->sudokuwidget,SLOT(fixNumbers(int)));
    connect(ui->actionNew_Game,SIGNAL(triggered(bool)),ui->sudokuwidget,SLOT(newGame(bool)));
}

SudokuGUIWindow::~SudokuGUIWindow()
{
    delete ui;
}



void SudokuGUIWindow::keyPressEvent(QKeyEvent* e){
    ui->sudokuwidget->keyPressed(e);
}
