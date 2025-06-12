#ifndef SUDOKUGUIWIDGET_H
#define SUDOKUGUIWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QInputDialog>
#include <QMessageBox>
#include <QColor>
#include "sudokumodel.h"
#include "sudokugenerator.h"

class SudokuGUIWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SudokuGUIWidget(QWidget *parent = nullptr);
    ~SudokuGUIWidget();
    void keyPressed(QKeyEvent* e);
    bool newGame();

protected:
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);

private:
    SudokuModel* chooseModel();
    void numberPressed(int n);
    void changeValue(int x,int y,int n);
    SudokuModel* model;
    int selx = -1; //current selected case
    int sely = -1;
    int selval = -1; //value of the current selected case
    int zero;
    int size;
    int sizesqrt;
    const int l = 30;
    bool fixed = false;
    bool note = false;
    int annotationFontSize;
    bool showErrors = true;
    bool showRect = true;

public slots:
    void switchNote(int state);
    void fixNumbers(int state);
    void resetGame(bool);
    void showErrorsToggle(bool state);
    void showRectanglesToggle(bool state);

signals:

};

#endif // SUDOKUGUIWIDGET_H
