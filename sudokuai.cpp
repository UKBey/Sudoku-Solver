#include<iostream>
#include <iomanip>
#include <array>
#include "sudokuClass.h"

using namespace std;


int main(){
    sudoku sudoku1;
    sudoku1.needLog = false;
    bool isFinished = false;
    int step = 0;
    while(!isFinished){
        sudoku1.isChanged = false;
        step++;
        sudoku1.solve();

        if(sudoku1.isFull()){
            isFinished = true;
            printf("Sudoku has been solved in %d steps\n", step);
        } 
        if (sudoku1.isChanged == false){
            isFinished = true;
            printf("Could not solve after %d steps\n", step);
        }
    }
    sudoku1.printMap();
    return 0;
}