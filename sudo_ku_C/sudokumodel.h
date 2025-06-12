#ifndef SUDOKUMODEL_H
#define SUDOKUMODEL_H

#include <cmath>
#include <vector>
#include <array>
#include "case.h"


class SudokuModel
{
public:
    SudokuModel();
    SudokuModel(int s);
    SudokuModel(SudokuModel* model);
    ~SudokuModel();
    Case** operator[](int id);
    int getSize();
    bool isFull();
    bool checkCol(int i);
    bool checkRow(int i);
    bool checkBigCase(int i);
    std::vector<int> validValues(int x,int y);
    void validValues2(bool* vv,int x,int y);
    int isSolvable(int c=0);
    char getSymbol(int x, int y);
    char getSymbol(int i);
    std::vector<std::array<int,2>> getErrors();
    int count(int n);
    void removeAnnotations(int x,int y,int n);
private:
    Case*** cases;
    int size;
    int sizesqrt;
};

const char t2[] = {'1','2','3','4'};
const char t3[] = {'1','2','3','4','5','6','7','8','9'};
const char t4[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};

#endif // SUDOKUMODEL_H
