#include "sudokuguiwidget.h"

#include<iostream>

//constructor
SudokuGUIWidget::SudokuGUIWidget(QWidget *parent) : QWidget(parent)
{
    model = chooseModel();
    if(model==nullptr) exit(0);
}

// ask for the size and difficulty (TODO) and generate the model
SudokuModel* SudokuGUIWidget::chooseModel(){
    QStringList items;
    items << "4x4" << "9x9" << "16x16";

    bool ok;
    //ask the size of the sudoku
    QString item = QInputDialog::getItem(this, "Sudoku", "Size:", items, 0, false, &ok);
    if(!ok) return nullptr;

    sizesqrt=items.indexOf(item)+2;
    size = sizesqrt*sizesqrt;
    zero = (16-size)*15+20;
    annotationFontSize = 23/sizesqrt;

    SudokuGenerator gen = SudokuGenerator();
    return gen.generateSudoku(size,size*size*0.4/**0.57*/);
}

//destructor
SudokuGUIWidget::~SudokuGUIWidget(){
    delete model;
}

//draw the interface & sudoku grid
void SudokuGUIWidget::paintEvent(QPaintEvent*){
    QPainter painter(this);

    QFont font = painter.font();
    font.setPointSize(15);
    painter.setFont(font);

    //draw lines,col and big square rectangles
    if(!fixed && showRect){
        for(int i=0;i<size;++i){
            for(int j=0;j<size;++j){
                if(selval!=-1 && i==selx && j==sely){
                    painter.fillRect(zero,zero+(l*j),size*l,l,QBrush(QColor({56,201,255})));
                    painter.fillRect(zero+(l*i),zero,l,size*l,QBrush(QColor({56,201,255})));
                    painter.fillRect(zero+(l*(i/sizesqrt)*sizesqrt),zero+(l*(j/sizesqrt)*sizesqrt),sizesqrt*l,sizesqrt*l,QBrush(QColor({56,201,255})));
                }
            }
        }
    }

    //draw numbers & same number rectangle
    std::vector<std::array<int,2>> err = model->getErrors();
    QColor color;
    bool* annot;
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            //draw same number rectangle & selected case rectangle
            if((selval!=-1 && (*model)[i][j]->getNumber()==selval && !fixed) || (i==selx && j==sely) || (fixed && selval!=-1 && (*model)[i][j]->getNumber()==selval)){
                color = QColor({20,130,255});
                if(showErrors && (i!=selx || j!=sely)){
                    for(auto elt: err){//draw error cases
                        if(elt[0]==i && elt[1]==j){
                            color = QColor({255,128,128});
                        }
                    }
                }
                painter.fillRect(zero+(l*i),zero+(l*j),l,l,QBrush(color));
            }
            if((*model)[i][j]->getNumber()!=-1){
                //draw number
                if((*model)[i][j]->isFixed()){
                    painter.setPen(QPen(Qt::black, 1));
                }else{
                    painter.setPen(QPen(Qt::blue, 1));
                    if(showErrors){
                        for(auto elt: err){//draw error numbers in red
                            if(elt[0]==i && elt[1]==j){
                                painter.setPen(QPen(Qt::red, 1));
                            }
                        }
                    }
                }
                painter.drawText(l*i+zero+9, l*j+zero+22,QString(model->getSymbol(i,j)));
            }else{
                //draw annotations
                painter.setPen(QPen(Qt::black, 1));
                font.setPointSize(annotationFontSize);
                painter.setFont(font);
                annot = (*model)[i][j]->getAnnotations();
                for(int k=0;k<size;++k){
                    if(annot[k]){
                        if(k==selval){
                            painter.setPen(QPen(Qt::blue, 1));
                            font.setBold(true);
                        }else{
                            painter.setPen(QPen(Qt::black, 1));
                            font.setBold(false);
                        }
                        painter.setFont(font);
                        painter.drawText(l*i+zero+3+((l/sizesqrt)*(k%sizesqrt)), l*j+zero+(annotationFontSize)+2+((l/sizesqrt)*(k/sizesqrt)),QString(model->getSymbol(k)));
                    }
                }
                font.setPointSize(15);
                font.setBold(false);
                painter.setFont(font);
            }
        }
    }

    //draw grid lines
    painter.setPen(QPen(Qt::black, 1));
    painter.drawRect(zero, zero, l*size, l*size);
    for(int i=1; i<size; ++i){
        if(i%sizesqrt==0){
            painter.setPen(QPen(Qt::black, 3));
            painter.drawLine(zero+1, zero+(l*i), zero+l*size-1, zero+(l*i));
            painter.drawLine(zero+(l*i), zero+1, zero+(l*i), zero+l*size-1);
        }else{
            painter.setPen(QPen(Qt::black, 1));
            painter.drawLine(zero, zero+(l*i), zero+l*size, zero+(l*i));
            painter.drawLine(zero+(l*i), zero, zero+(l*i), zero+l*size);
        }
    }

    //draw buttons
    int c,a,b;
    for(int i=0;i<size;++i){
        c = model->count(i);
        if(c<size){
            painter.setPen(QPen(Qt::black, 1));
            if(c>0){
                a = zero+size*l+l/2+l*(size-c)/size;
                b = zero+size*l+l/2+l-2-a;
                painter.fillRect(zero+i*l+1, a, l-3, b,QColor({46,191,255}));
            }
            if(fixed && selval==i){
                painter.setPen(QPen(Qt::blue, 3));
                painter.drawRoundedRect(zero+i*l,zero+size*l+l/2,l-2,l-2,2,2);
                painter.setPen(QPen(Qt::black, 1));
            }else{
                painter.drawRoundedRect(zero+i*l,zero+size*l+l/2,l-2,l-2,2,2);
            }
            painter.drawText(zero+i*l+9,zero+size*l+l/2+22,QString(model->getSymbol(i)));
        }else{
            painter.setPen(QPen(Qt::darkGray, 1));
            painter.drawRoundedRect(zero+i*l,zero+size*l+l/2,l-2,l-2,2,2);
            painter.drawText(zero+i*l+9,zero+size*l+l/2+22,QString(model->getSymbol(i)));
        }
    }
}

//manage when the mouse button is being pressed
void SudokuGUIWidget::mousePressEvent(QMouseEvent* e){
    int x = (e->x()-zero)/l;
    int y = (e->y()-zero)/l;
    if(x<size && e->x()>zero && y<size && e->y()>zero){ // select a case in the grid
        if(fixed && selval!=-1){// change the value on the selected case
            changeValue(x,y,selval);
        }// change the selected case
        selx = x;
        sely = y;
        if(!fixed) selval = (*model)[x][y]->getNumber();
    }else if((e->x()<zero+l*size && e->x()>zero && e->y()<zero+l*size+l/2+l-2 && e->y()>zero+l*size+l/2)){ // press a number button
        if((selx>=0 && selx<size && !(*model)[selx][sely]->isFixed()) || fixed) numberPressed(x);
    }else{ // unselect the case
        selx = -1;
        sely = -1;
        if(!fixed) selval = -1;
    }
    update();
}

//manage when the mouse is being moved
void SudokuGUIWidget::mouseMoveEvent(QMouseEvent* e){
    if(e->buttons()==1){
        int x = (e->x()-zero)/l;
        int y = (e->y()-zero)/l;
        if(x<size && x>=0 && y<size && y>=0){
            if(fixed && selval!=-1 && (selx!=x || sely!=y)){
                changeValue(x,y,selval);
            }
            selx = x;
            sely = y;
            if(!fixed) selval = (*model)[x][y]->getNumber();
        }else{// if the mous is outside the grid
            selx = -1;
            sely = -1;
            if(!fixed) selval = -1;
        }
        update();
    }
}

//change the selected case to the number n
void SudokuGUIWidget::numberPressed(int n){
    if(!fixed){// change the value on the selected case
        changeValue(selx,sely,n);
    }else{// select a fixed number
        if(selval==n){
            selval = -1;
        }else{
            selval = n;
        }
        selx = -1;
        sely = -1;
        //selval = -1;
    }
    update();
}

//manage when a key is being pressed
void SudokuGUIWidget::keyPressed(QKeyEvent* e){
    if((selx!=-1 && !(*model)[selx][sely]->isFixed()) || fixed){
        if(size==4){
            switch(e->key()){
                case Qt::Key_1: numberPressed(0); break;
                case Qt::Key_2: numberPressed(1); break;
                case Qt::Key_3: numberPressed(2); break;
                case Qt::Key_4: numberPressed(3); break;
            }
        }else if(size==9){
            switch(e->key()){
                case Qt::Key_1: numberPressed(0); break;
                case Qt::Key_2: numberPressed(1); break;
                case Qt::Key_3: numberPressed(2); break;
                case Qt::Key_4: numberPressed(3); break;
                case Qt::Key_5: numberPressed(4); break;
                case Qt::Key_6: numberPressed(5); break;
                case Qt::Key_7: numberPressed(6); break;
                case Qt::Key_8: numberPressed(7); break;
                case Qt::Key_9: numberPressed(8); break;
            }
        }else if(size==16){
            switch(e->key()){
                case Qt::Key_0: numberPressed(0); break;
                case Qt::Key_1: numberPressed(1); break;
                case Qt::Key_2: numberPressed(2); break;
                case Qt::Key_3: numberPressed(3); break;
                case Qt::Key_4: numberPressed(4); break;
                case Qt::Key_5: numberPressed(5); break;
                case Qt::Key_6: numberPressed(6); break;
                case Qt::Key_7: numberPressed(7); break;
                case Qt::Key_8: numberPressed(8); break;
                case Qt::Key_9: numberPressed(9); break;
                case Qt::Key_A: numberPressed(10); break;
                case Qt::Key_B: numberPressed(11); break;
                case Qt::Key_C: numberPressed(12); break;
                case Qt::Key_D: numberPressed(13); break;
                case Qt::Key_E: numberPressed(14); break;
                case Qt::Key_F: numberPressed(15); break;
            }
        }
    }
}

// change to annotation or back to number
void SudokuGUIWidget::switchNote(int state){
    note = state==2;
}

// change to multifill of cases
void SudokuGUIWidget::fixNumbers(int state){
    fixed = state==2;
    selx = -1;
    sely = -1;
    selval = -1;
    update();
}

// change the number or the annotation of the case x,y to the number n
void SudokuGUIWidget::changeValue(int x, int y, int n){
    if(!note){ //add or remove number
        if((*model)[x][y]->getNumber()==n){ //remove number
            (*model)[x][y]->setNumber(-1);
            if(!fixed) selval = -1;
        }else{ //add number
            (*model)[x][y]->setNumber(n);
            model->removeAnnotations(x,y,n);
            if(!fixed) selval = n;
            if(model->isFull() && model->getErrors().size()==0){ //check if the game is over
                update();
                QMessageBox bravo;
                bravo.setWindowTitle("bravo");
                bravo.setText("Sudoku completed!");
                bravo.exec();
            }
        }
    }else{// add/remove annotation
        if((*model)[x][y]->getNumber()==-1){
            (*model)[x][y]->addAnnotation(n);
        }
    }
}

// launch a new game of sudoku
bool SudokuGUIWidget::newGame(){
    SudokuModel* tmpmodel = chooseModel();
    if(tmpmodel==nullptr) return false;
    delete model;
    model = tmpmodel;

    selx = -1;
    sely = -1;
    selval = -1;
    fixed = false;
    note = false;
    update();
    return true;
}

// reset the current game to zero
void SudokuGUIWidget::resetGame(bool){
    for(int i=0;i<size;++i){
        for(int j=0;j<size;++j){
            if((*model)[i][j]->getNumber()==-1){
                for(int k=0;k<size;++k){
                    if((*model)[i][j]->getAnnotation(k)) (*model)[i][j]->addAnnotation(k);
                }
            }else{
                (*model)[i][j]->setNumber(-1);
            }
        }
    }
    selx = -1;
    sely = -1;
    selval = -1;
    update();
}

//toggle the the errors on/off
void SudokuGUIWidget::showErrorsToggle(bool state){
    showErrors = state;
    update();
}

//toggle the help rectangles for the rows, columns and big square
void SudokuGUIWidget::showRectanglesToggle(bool state){
    showRect = state;
    update();
}
