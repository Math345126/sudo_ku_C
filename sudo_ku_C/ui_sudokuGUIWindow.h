/********************************************************************************
** Form generated from reading UI file 'sudokuGUIWindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SUDOKUGUIWINDOW_H
#define UI_SUDOKUGUIWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "sudokuguiwidget.h"

QT_BEGIN_NAMESPACE

class Ui_SudokuGUIWindow
{
public:
    QAction *actionNew_Game;
    QAction *actionUndo;
    QAction *actionRedo;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    SudokuGUIWidget *sudokuwidget;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *checkBox_2;
    QCheckBox *checkBox;
    QMenuBar *menubar;
    QMenu *menuGame;
    QMenu *menuEdit;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *SudokuGUIWindow)
    {
        if (SudokuGUIWindow->objectName().isEmpty())
            SudokuGUIWindow->setObjectName(QString::fromUtf8("SudokuGUIWindow"));
        SudokuGUIWindow->resize(540, 643);
        actionNew_Game = new QAction(SudokuGUIWindow);
        actionNew_Game->setObjectName(QString::fromUtf8("actionNew_Game"));
        actionUndo = new QAction(SudokuGUIWindow);
        actionUndo->setObjectName(QString::fromUtf8("actionUndo"));
        actionRedo = new QAction(SudokuGUIWindow);
        actionRedo->setObjectName(QString::fromUtf8("actionRedo"));
        centralwidget = new QWidget(SudokuGUIWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        sudokuwidget = new SudokuGUIWidget(centralwidget);
        sudokuwidget->setObjectName(QString::fromUtf8("sudokuwidget"));
        sudokuwidget->setMinimumSize(QSize(522, 550));

        verticalLayout->addWidget(sudokuwidget);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        checkBox_2 = new QCheckBox(centralwidget);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));
        checkBox_2->setMaximumSize(QSize(100, 16777215));

        horizontalLayout_2->addWidget(checkBox_2);

        checkBox = new QCheckBox(centralwidget);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));
        checkBox->setEnabled(true);
        checkBox->setMaximumSize(QSize(100, 16777215));

        horizontalLayout_2->addWidget(checkBox);


        verticalLayout->addLayout(horizontalLayout_2);

        SudokuGUIWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(SudokuGUIWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 540, 22));
        menubar->setToolTipDuration(3);
        menuGame = new QMenu(menubar);
        menuGame->setObjectName(QString::fromUtf8("menuGame"));
        menuEdit = new QMenu(menubar);
        menuEdit->setObjectName(QString::fromUtf8("menuEdit"));
        SudokuGUIWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(SudokuGUIWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        SudokuGUIWindow->setStatusBar(statusbar);

        menubar->addAction(menuGame->menuAction());
        menubar->addAction(menuEdit->menuAction());
        menuGame->addAction(actionNew_Game);
        menuEdit->addAction(actionUndo);
        menuEdit->addAction(actionRedo);

        retranslateUi(SudokuGUIWindow);

        QMetaObject::connectSlotsByName(SudokuGUIWindow);
    } // setupUi

    void retranslateUi(QMainWindow *SudokuGUIWindow)
    {
        SudokuGUIWindow->setWindowTitle(QCoreApplication::translate("SudokuGUIWindow", "Sudoku", nullptr));
        actionNew_Game->setText(QCoreApplication::translate("SudokuGUIWindow", "New Game", nullptr));
        actionUndo->setText(QCoreApplication::translate("SudokuGUIWindow", "Undo", nullptr));
#if QT_CONFIG(shortcut)
        actionUndo->setShortcut(QCoreApplication::translate("SudokuGUIWindow", "Ctrl+Z", nullptr));
#endif // QT_CONFIG(shortcut)
        actionRedo->setText(QCoreApplication::translate("SudokuGUIWindow", "Redo", nullptr));
#if QT_CONFIG(shortcut)
        actionRedo->setShortcut(QCoreApplication::translate("SudokuGUIWindow", "Ctrl+Shift+Z", nullptr));
#endif // QT_CONFIG(shortcut)
        checkBox_2->setText(QCoreApplication::translate("SudokuGUIWindow", "Fix number", nullptr));
        checkBox->setText(QCoreApplication::translate("SudokuGUIWindow", "Notes", nullptr));
        menuGame->setTitle(QCoreApplication::translate("SudokuGUIWindow", "Game", nullptr));
        menuEdit->setTitle(QCoreApplication::translate("SudokuGUIWindow", "Edit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SudokuGUIWindow: public Ui_SudokuGUIWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SUDOKUGUIWINDOW_H
