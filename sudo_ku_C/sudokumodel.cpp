#include "sudokumodel.h"

#include <iostream>
#include <chrono>

unsigned long long getTimeMilis(){
    auto now = std::chrono::system_clock::now();
    auto d = now.time_since_epoch();
    unsigned long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
    return ms;
}

//should not be used
SudokuModel::SudokuModel(){
    std::cout<<"no"<<std::endl;
}

//temporary function, do not use
void tmpPrint(SudokuModel* model){
    int size = model->getSize();
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j) std::cout<<(*model)[i][j]->getNumber()<<" ";
        std::cout<<std::endl;
    }
}

//normal constructor for the sudoku
SudokuModel::SudokuModel(int s)
{
    size = s;
    sizesqrt = sqrt(s);
    cases = new Case**[s];
    for(int i=0;i<s;++i){
        cases[i] = new Case*[s];
        for(int j=0;j<s;++j){
            cases[i][j] = new Case(s);
        }
    }
}

//copy constructor
SudokuModel::SudokuModel(SudokuModel* model){
    size = model->getSize();
    sizesqrt = sqrt(size);
    cases = new Case**[size];
    for(int i=0;i<size;++i){
        cases[i] = new Case*[size];
        for(int j=0;j<size;++j){
            cases[i][j] = new Case(size,model->cases[i][j]->getNumber());
        }
    }
}

//destructor
SudokuModel::~SudokuModel(){
    for(int i=0; i<size; ++i) delete[] cases[i];
    delete[] cases;
}

//direct access to the case grid
Case** SudokuModel::operator[](int id){
    return cases[id];
}

int SudokuModel::getSize(){
    return size;
}

//return if the grid is full of numbers
bool SudokuModel::isFull(){
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            if(cases[i][j]->getNumber()==-1) return false;
        }
    }
    return true;
}

//check a column to see if there is a duplicate number (if the column is valid)
bool SudokuModel::checkCol(int i){
    std::vector<int>* list = new std::vector<int>();
    int n = -1;
    for(int j = 0; j < sizesqrt; j++) {
        n = cases[i][j]->getNumber();
        if(n == -1){
            delete list;
            return false;
        }
        for(auto & elt : *list){
            if(elt==n){
                delete list;
                return false;
            }
        }
        list->push_back(n);
    }
    delete list;
    return true;
}

//check a row to see if there is a duplicate number (if the row is valid)
bool SudokuModel::checkRow(int i){
    std::vector<int>* list = new std::vector<int>();
    int n = -1;
    for(int j = 0; j < sizesqrt; j++) {
        n = cases[j][i]->getNumber();
        if(n == -1){
            delete list;
            return false;
        }
        for(auto & elt : *list){
            if(elt==n){
                delete list;
                return false;
            }
        }
        list->push_back(n);
    }
    delete list;
    return true;
}

//check a big case to see if there is a duplicate number (if the big case is valid)
bool SudokuModel::checkBigCase(int i) {
    std::vector<int>* list = new std::vector<int>();
    int n = -1;
    for (int j = 0; j < sizesqrt; j++) {
        for (int k = 0; k < sizesqrt; k++) {
            n = cases[(i / sizesqrt) * sizesqrt + j][(i % sizesqrt) * sizesqrt + k]->getNumber();
            if(n == -1){
                delete list;
                return false;
            }
            for(auto & elt : *list){
                if(elt==n){
                    delete list;
                    return false;
                }
            }
            list->push_back(n);
        }
    }
    delete list;
    return true;
}

//return all the possible valid numbers for a case
std::vector<int> SudokuModel::validValues(int x,int y){
    std::vector<int> values = std::vector<int>();
    std::vector<int> res = std::vector<int>();
    int n,j,k;
    int sqx = x/sizesqrt;
    int sqy = y/sizesqrt;
    //check the numbers in the row, column and the big case at the same time
    for(int i=0;i<size;++i){
        res.push_back(i);
        n=cases[i][y]->getNumber();
        if(n!=-1) values.push_back(n);
        n=cases[x][i]->getNumber();
        if(n!=-1) values.push_back(n);
        j=sqx*sizesqrt+i/sizesqrt;
        k=sqy*sizesqrt+i%sizesqrt;
        n = cases[j][k]->getNumber();
        if(n!=-1) values.push_back(n);
    }

    //remove the numbers that have been found in the row, column and big case
    for(int elt : values){
        std::vector<int>::iterator end = res.end();
        for(std::vector<int>::iterator it=res.begin();it!=end;++it) if(*it==elt) res.erase(it);
    }
    return res;
}

//return all the possible valid numbers for a case
void SudokuModel::validValues2(bool* vv,int x,int y){
    int n;
    int sqx = x/sizesqrt;
    int sqy = y/sizesqrt;
    for(int i=0;i<size;++i){
        vv[i]=true;
    }
    //check the numbers in the row, column and the big case at the same time
    for(int i=0;i<size;++i){
        n=cases[i][y]->getNumber();
        if(n!=-1) vv[n]=false;
        n=cases[x][i]->getNumber();
        if(n!=-1) vv[n]=false;
    }
    for(int i=sqx*sizesqrt;i<(sqx+1)*sizesqrt;++i){
        for(int j=sqy*sizesqrt;j<(sqy+1)*sizesqrt;++j){
            n = cases[i][j]->getNumber();
            if(n!=-1) vv[n]=false;
        }
    }
}

//check if the sudoku has an unique solution
int SudokuModel::isSolvable(int c){
    int x,y;
    bool* vv = new bool[size];
    //check all the cases until an empty case is found
    for(int i=0;i<size*size;++i){
        x=i/size;
        y=i%size;
        //if the case is empty try a number among the valid number for this case
        if(cases[x][y]->getNumber()==-1){
            this->validValues2(vv,x,y);
            for(int j=0;j<size;++j){
                if(vv[j]){
                    cases[x][y]->setNumber(j);
                    //if the grid is full since it is a valid number the sudoku is valid
                    if(this->isFull()){
                        ++c;
                        break;
                    }
                    //if the grid is not full, try another case
                    c+=this->isSolvable(c);
                    cases[x][y]->setNumber(-1);
                }
            }
            break;
        }
    }
    delete[] vv;
    return c;
}

//return the symbol corresponding to the number on the case
char SudokuModel::getSymbol(int x,int y){
    switch(size){
        case(4): return t2[cases[x][y]->getNumber()];
        case(9): return t3[cases[x][y]->getNumber()];
        case(16): return t4[cases[x][y]->getNumber()];
        default: return ' ';
    }
}

//return the symbol for the number i
char SudokuModel::getSymbol(int i){
    switch(size){
        case(4): return t2[i];
        case(9): return t3[i];
        case(16): return t4[i];
        default: return ' ';
    }
}

//return a list of all the cases where there is an error
std::vector<std::array<int,2>> SudokuModel::getErrors(){
    std::vector<std::array<int,2>> err = std::vector<std::array<int,2>>();
    std::vector<std::array<int,2>> row;
    std::vector<std::array<int,2>> col;
    int n;
    bool b;
    //check each rows and columns
    for(int i=0;i<size;++i){
        row = std::vector<std::array<int,2>>();
        col = std::vector<std::array<int,2>>();
        for(int j=0;j<size;++j){
            n = cases[i][j]->getNumber();
            if(n!=-1){
                b = true;
                for(std::array<int,2> elt : row){
                    if(elt[0]==n){
                        err.push_back({{i,j}});
                        err.push_back({{i,elt[1]}});
                        b = false;
                    }
                }
                if(b) row.push_back({{n,j}});
            }
            n = cases[j][i]->getNumber();
            if(n!=-1){
                b = true;
                for(std::array<int,2> elt : col){
                    if(elt[0]==n){
                        err.push_back({{j,i}});
                        err.push_back({{elt[1],i}});
                        b = false;
                    }
                }
                if(b) col.push_back({{n,j}});
            }
        }
    }
    //check each big cases
    std::vector<std::array<int,3>> bigCase;
    for(int i=0;i<size;i+=sizesqrt){
        for(int j=0;j<size;j+=sizesqrt){
            bigCase = std::vector<std::array<int,3>>();
            for(int k=0;k<sizesqrt;++k){
                for(int l=0;l<sizesqrt;++l){
                    n = cases[i+k][j+l]->getNumber();
                    if(n!=-1){
                        b = true;
                        for(std::array<int,3> elt : bigCase){
                            if(elt[0]==n){
                                err.push_back({{i+k,j+l}});
                                err.push_back({{elt[1],elt[2]}});
                                b = false;
                            }
                        }
                        if(b) bigCase.push_back({{n,i+k,j+l}});
                    }
                }
            }
        }
    }
    return err;
}

//count the number of occurrence of the number n
int SudokuModel::count(int n){
    int c=0;
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            if(cases[i][j]->getNumber()==n) ++c;
        }
    }
    return c;
}

//remove the annotations on the row, col and big square when a number is placed
void SudokuModel::removeAnnotations(int x,int y,int n){
    for(int i=0;i<size;++i){
        if(cases[x][i]->getAnnotation(n)) cases[x][i]->addAnnotation(n);
        if(cases[i][y]->getAnnotation(n)) cases[i][y]->addAnnotation(n);
    }
    int sqx = x/sizesqrt;
    int sqy = y/sizesqrt;
    for(int i = sqx*sizesqrt; i < (sqx+1)*sizesqrt; ++i) {
        for(int j = sqy*sizesqrt; j < (sqy+1)*sizesqrt; ++j) {
            if(cases[i][j]->getAnnotation(n)) cases[i][j]->addAnnotation(n);
        }
    }
}
