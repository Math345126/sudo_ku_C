#ifndef SUDOKUGENERATOR_H
#define SUDOKUGENERATOR_H

#include <algorithm>
#include <random>
#include <cstdlib>
#include <ctime>
#include "sudokumodel.h"

class SudokuGenerator
{
public:
    SudokuGenerator();
    SudokuModel* generateSudoku(int size, int diff);
private:
    bool fillGrid(SudokuModel* model);
    void emptyGrid(SudokuModel* model, int diff);
};

#endif // SUDOKUGENERATOR_H
