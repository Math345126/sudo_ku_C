#include "sudokugenerator.h"

#include <iostream>
#include <chrono>

unsigned long long getTimeMilis2(){
    auto now = std::chrono::system_clock::now();
    auto d = now.time_since_epoch();
    unsigned long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
    return ms;
}

//constructor
SudokuGenerator::SudokuGenerator()
{
    srand(time(0));
}

//generate a sudoku of a given size
SudokuModel* SudokuGenerator::generateSudoku(int size, int diff){
    SudokuModel* model = new SudokuModel(size);
    Case* c;
    fillGrid(model);
    unsigned long long t=getTimeMilis2();
    std::cout<<"start empty"<<std::endl;
    emptyGrid(model,diff);
    std::cout<<getTimeMilis2()-t<<"ms"<<std::endl;
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            c = (*model)[i][j];
            if(c->getNumber()!=-1) c->fixe();
        }
    }
    return model;
}

//create a full, valid sudoku grid randomly
bool SudokuGenerator::fillGrid(SudokuModel* model){
    std::vector<int> v;
    int s=model->getSize();
    int x=0;
    int y=0;
    for(int i=0;i<s*s;++i){
        x=i/s;
        y=i%s;
        if((*model)[x][y]->getNumber()==-1){
            v = model->validValues(x,y);
            std::shuffle(v.begin(), v.end(), std::random_device());
            if(v.size()!=0){
                for(auto it=v.begin();it!=v.end();++it){
                    (*model)[x][y]->setNumber(*it);
                    if(model->isFull() || fillGrid(model))return true;
                }
            }
            break;
        }
    }
    (*model)[x][y]->setNumber(-1);
    return false;
}

//remove randomly some numbers from a filled sudoku grid
void SudokuGenerator::emptyGrid(SudokuModel* model, int diff){
    int x,y,n;
    int size = model->getSize();
    SudokuModel* copy;
    int* indices = new int[size*size];
    unsigned long long t;
    for(int i=0;i<size*size;++i){
        indices[i]=i;
    }
    std::shuffle(indices, indices+(size*size), std::random_device());
    for(int i=0;i<size*size;++i){
        x=indices[i]/size;
        y=indices[i]%size;
        n = (*model)[x][y]->getNumber();
        (*model)[x][y]->setNumber(-1);
        copy = new SudokuModel(model);
        t=getTimeMilis2();
        int a = copy->isSolvable();
        std::cout<<i<<", "<<getTimeMilis2()-t<<"ms"<<std::endl;
        if(a!=1){
            (*model)[x][y]->setNumber(n);
        }else{
            --diff;
            std::cout<<i<<", "<<diff<<std::endl;
            if(diff<=0){
                break;
            }
        }
    }
    delete[] indices;
}
