#ifndef SUDOKUGUIWINDOW_H
#define SUDOKUGUIWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class SudokuGUIWindow; }
QT_END_NAMESPACE

class SudokuGUIWindow : public QMainWindow
{
    Q_OBJECT

public:
    SudokuGUIWindow(QWidget *parent = nullptr);
    ~SudokuGUIWindow();

protected:
    void keyPressEvent(QKeyEvent* e) override;

private:
    Ui::SudokuGUIWindow *ui;

public slots:
    void newGame(bool);
};
#endif // SUDOKUGUIWINDOW_H
