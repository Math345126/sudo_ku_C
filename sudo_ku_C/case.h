#ifndef CASE_H
#define CASE_H

class Case
{
private:
    int number;
    bool* annotations;
    bool fixed;
public:
    Case();
    Case(int size);
    Case(int size, int val);
    ~Case();
    int getNumber();
    bool isFixed();
    void setNumber(int n);
    void fixe();
    bool* getAnnotations();
    bool getAnnotation(int i);
    void addAnnotation(int i);
};

#endif // CASE_H
