#include "sudokuGUIWindow.h"
#include "ui_sudokuGUIWindow.h"

SudokuGUIWindow::SudokuGUIWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SudokuGUIWindow)
{
    ui->setupUi(this);
    connect(ui->checkBox,SIGNAL(stateChanged(int)),ui->sudokuwidget,SLOT(switchNote(int)));
    connect(ui->checkBox_2,SIGNAL(stateChanged(int)),ui->sudokuwidget,SLOT(fixNumbers(int)));
    connect(ui->actionNew_Game,SIGNAL(triggered(bool)),this,SLOT(newGame(bool)));
    connect(ui->actionReset,SIGNAL(triggered(bool)),ui->sudokuwidget,SLOT(resetGame(bool)));
    connect(ui->actionShow_errors,SIGNAL(toggled(bool)),ui->sudokuwidget,SLOT(showErrorsToggle(bool)));
    connect(ui->actionShow_help_rectangles,SIGNAL(toggled(bool)),ui->sudokuwidget,SLOT(showRectanglesToggle(bool)));
}

SudokuGUIWindow::~SudokuGUIWindow()
{
    delete ui;
}

void SudokuGUIWindow::keyPressEvent(QKeyEvent* e){
    ui->sudokuwidget->keyPressed(e);
}

void SudokuGUIWindow::newGame(bool){
    if(ui->sudokuwidget->newGame()){
        ui->checkBox->setChecked(false);
        ui->checkBox_2->setChecked(false);
    }
}
