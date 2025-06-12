#ifndef SUDOKUTERMINAL_H
#define SUDOKUTERMINAL_H

#include <cmath>
#include <iostream>
#include "sudokumodel.h"
#include "sudokugenerator.h"

class SudokuTerminal
{
public:
    SudokuTerminal();
    ~SudokuTerminal();
    void printGrid();
private:
    SudokuModel* model;
};

#endif // SUDOKUTERMINAL_H
