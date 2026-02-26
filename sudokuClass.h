#ifndef SUDOKUCLASS_H
#define SUDOKUCLASS_H

#include <array>
#include <string>
using namespace std;
class sudoku
{
public:
    int map[9][9];
    bool options[9][9][9];
    bool isChanged;
    bool needLog;
    sudoku();

    void assignMap();
    void makeAllPossible();
    void nakedOnes();
    bool isFull();
    void printOptions();
    void printMap();
    void oneInSquares();
    void oneInRows();
    void oneInCols();
    void assignPoint(int pos, int value, string str);
    void checkOptions(int, int, int);
    void getMapInput();
    void openTwosThrees();
    void secretTwosThrees();
    void solve();
};

#endif // SUDOKUCLASS_H