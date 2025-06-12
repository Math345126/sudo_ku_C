#include "case.h"

Case::Case(){
    fixed = false;
    number = -1;
}

Case::Case(int size)
{
    fixed = false;
    annotations = new bool[size];
    for(int i=0;i<size;++i){
        annotations[i]=false;
    }
    number = -1;
}

Case::Case(int size, int val) : number(val)
{
    fixed = false;
    annotations = new bool[size];
}

Case::~Case(){
    delete annotations;
}

int Case::getNumber(){
    return number;
}

bool Case::isFixed(){
    return fixed;
}

void Case::setNumber(int n){
    if(!fixed) number=n;
}

void Case::fixe(){
    fixed = true;
}

bool* Case::getAnnotations(){
    return annotations;
}

bool Case::getAnnotation(int i){
    return annotations[i];
}

void Case::addAnnotation(int i){
    annotations[i] = !annotations[i];
}
