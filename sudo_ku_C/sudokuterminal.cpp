#include "sudokuterminal.h"

SudokuTerminal::SudokuTerminal()
{
    int s=9;
    SudokuGenerator gen = SudokuGenerator();
    model = gen.generateSudoku(s,5);
    printGrid();
}

SudokuTerminal::~SudokuTerminal(){
    delete model;
}

void SudokuTerminal::printGrid(){
    int size = model->getSize();
    int sizesqrt = (int)sqrt(size);
    int number;
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            number = (*model)[i][j]->getNumber();
            if(number==-1) std::cout<<"-";
            else std::cout<<model->getSymbol(i,j);
            if((j+1)%sizesqrt==0 && j+1!=size) std::cout<<"|";
            else std::cout<<" ";
        }
        std::cout << std::endl;
        if((i+1)%sizesqrt==0 && i+1!=size){
            for(int j=0;j<size*2-1;j++){
                if(j%(sizesqrt*2)==sizesqrt*2-1) std::cout<<"|";
                else std::cout<<"-";
            }
            std::cout << std::endl;
        }
    }
}
