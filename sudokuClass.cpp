#include "sudokuClass.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <set>
#include <list>
using namespace std;

sudoku::sudoku() {

    int input;
    cout << "Give input(1) or Use Values(2): "; cin >> input;
    switch (input)
    {
    case 1:
        getMapInput();
        break;
    case 2:
        assignMap();
        break;
    default:
        break;
    }
    printMap();
}

void sudoku::assignMap(){
    int initialMap[9][9] = { // Usta Level
        {0, 6, 0, 0, 4, 0, 8, 0, 0}, 
        {8, 0, 0, 7, 2, 0, 3, 0, 9}, 
        {4, 0, 0, 0, 0, 0, 0, 0, 6}, 
        {7, 0, 0, 1, 0, 0, 0, 9, 0}, 
        {0, 0, 8, 0, 7, 0, 0, 0, 2}, 
        {0, 9, 0, 5, 0, 0, 0, 0, 4}, 
        {0, 0, 6, 0, 0, 0, 0, 0, 0}, 
        {0, 0, 4, 0, 0, 7, 0, 1, 5}, 
        {1, 0, 9, 2, 0, 4, 6, 8, 0}};
    makeAllPossible();
    
    for(int r = 0; r < 9; r++){
        for(int c = 0; c < 9; c++){
            int val = initialMap[r][c];
            if(val == 0){
                map[r][c] = 0;
            } else{
                assignPoint((r * 9 + c), val, "AssignMap");
            }
        }
    }
}

void sudoku::makeAllPossible() {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            for (int v = 0; v < 9; v++)
                options[r][c][v] = true;
}

void sudoku::nakedOnes() {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++) {
            int count = 0, tempVal = 0;
            for (int v = 0; v < 9; v++) {
                if (options[i][j][v]) {
                    count++;
                    tempVal = v + 1;
                }
            }
            if (count == 1) {
                assignPoint(i*9 + j, tempVal, "NakedOnes");
            }
        }
}

bool sudoku::isFull() {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (map[r][c] == 0)
                return false;
    return true;
}

void sudoku::printOptions() {
    for (int r = 0; r < 9; r++) {
        cout << "--------------------------------" << endl;
        cout << "row: " << r << endl;
        cout << "    | 1| 2| 3| 4| 5| 6| 7| 8| 9|" << endl;
        for (int c = 0; c < 9; c++) {
            cout << "col: " << c;
            for (int v = 0; v < 9; v++) {
                cout << "  " << (options[r][c][v] ? "1" : "0");
            }
            cout << endl;
        }
    }
}

void sudoku::printMap() {
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0)
            cout << "  -----------------------" << endl;
        for (int c = 0; c < 9; c++) {
            if (c % 3 == 0)
                cout << " |";
            cout << setw(2) << map[r][c];
        }
        cout << " |" << endl;
    }
    cout << "  -----------------------" << endl;
}

void sudoku::oneInSquares() {
    for (int b = 0; b < 9; b++) {
        int boxStartRow = (b / 3) * 3;
        int boxStartCol = (b % 3) * 3;

        for (int v = 0; v < 9; v++) {
            int count = 0;
            int pos;
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    int row = boxStartRow + r;
                    int col = boxStartCol + c;
                    if (options[row][col][v]) {
                        count++;
                        pos = row * 9 + col;
                        if (count > 1)
                            goto skip;
                    }
                }
            }
            if (count == 1) {
                assignPoint(pos, v + 1, "OneInSquares");
            }
        skip:
            continue;
        }
    }
}

void sudoku::oneInRows() {
    int pos;
    for (int r = 0; r < 9; r++) // Her Satır için
    {
        for(int v = 0; v < 9; v++){ // Her Değer için
            int times = 0;
            for (int c = 0; c < 9; c++) // Her Sütun için
            {
                if(options[r][c][v] == true){
                    times++;
                    pos = r * 9 + c;
                    if(times > 1){
                        goto skip;
                    }
                }
            }
            if(times == 1){
                assignPoint(pos, v + 1, "OneInRows");
            }
            skip:
                continue;
        }
    }
}

void sudoku::oneInCols(){
    int pos;
    for (int c = 0; c < 9; c++) // Her sütun için
    {
        for(int v = 0; v < 9; v++){ // Her Değer için
            int times = 0;
            for (int r = 0; r < 9; r++) // Her Sütun için
            {
                if(options[r][c][v] == true){
                    times++;
                    pos = r * 9 + c;
                    if(times > 1){
                        goto skip;
                    }
                }
            }
            if(times == 1){
                assignPoint(pos, v + 1, "OneInCol");
            }
            skip:
                continue;
        }
    }
}

void sudoku::assignPoint(int pos, int value, string str){
    int row = pos / 9;
    int col = pos % 9;
    map[row][col] = value;
    isChanged = true;
    checkOptions(row, col, value);    
    if(needLog){
        cout << "Assigned value at " << str << " stage(" << pos / 9 << ", " << pos % 9 << ") = " << value << endl;
    }
}

void sudoku::checkOptions(int row, int col, int value){
    for (int v = 0; v < 9; v++){
        options[row][col][v] = false;
    }

    for (int rc = 0; rc < 9; rc++) {
        options[row][rc][value - 1] = false;
        options[rc][col][value - 1] = false;
    }

    int boxStartRow = (row / 3) * 3;
    int boxStartCol = (col / 3) * 3;
    for (int r = 0; r < 3; r++){
        for (int c = 0; c < 3; c++){
            options[boxStartRow + r][boxStartCol + c][value - 1] = false;
        }
    }
}

void sudoku::getMapInput(){
    string input;
    makeAllPossible();
    for (int r = 0; r < 9; r++) {
        cout <<"Enter row (use 0 for empty): ";
        cin >> input;
        for (int c = 0; c < 9; c++) {
            int val = input[c] - '0';
            if (val == 0) {
                map[r][c] = 0;
            } else {
                assignPoint(r * 9 + c, val, "Input");
            }
        }
    }
}

void sudoku::openTwosThrees(){
    for (int b = 0; b < 9; b++) {
        int boxStartRow = (b / 3) * 3;
        int boxStartCol = (b % 3) * 3;

        for (int v = 0; v < 9; v++) {
            int count = 0;
            int pos[3];
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) {
                    int row = boxStartRow + r;
                    int col = boxStartCol + c;
                    if (options[row][col][v]) {
                        pos[count] = row * 9 + col;
                        count++;
                        if (count > 3)
                            goto skip;
                    }
                }
            }
            if (count == 2) {
                if(pos[0] / 9 == pos[1] / 9){
                    for(int i = 0; i < 9; i++){
                        options[pos[0] / 9][i][v] = false;
                    }
                    options[pos[0] / 9][pos[0] % 9][v] = true;
                    options[pos[1] / 9][pos[1] % 9][v] = true;
                }
                else if (pos[0] % 9 == pos[1] % 9){
                    for(int i = 0; i < 9; i++){
                        options[i][pos[0] % 9][v] = false;
                    }
                    options[pos[0] / 9][pos[0] % 9][v] = true;
                    options[pos[1] / 9][pos[1] % 9][v] = true;
                }
            }
            else if (count == 3){
                if(pos[0] / 9 == pos[1] / 9 && pos[1] / 9 == pos[2] / 9){
                    for(int i = 0; i < 9; i++){
                        options[pos[0] / 9][i][v] = false;
                    }
                    options[pos[0] / 9][pos[0] % 9][v] = true;
                    options[pos[1] / 9][pos[1] % 9][v] = true;
                    options[pos[2] / 9][pos[2] % 9][v] = true;
                }
                else if (pos[0] % 9 == pos[1] % 9 && pos[1] % 9 == pos[2] % 9){
                    for(int i = 0; i < 9; i++){
                        options[i][pos[0] % 9][v] = false;
                    }
                    options[pos[0] / 9][pos[0] % 9][v] = true;
                    options[pos[1] / 9][pos[1] % 9][v] = true;
                    options[pos[2] / 9][pos[2] % 9][v] = true;
                }
            }
        skip:
            continue;
        }
    }
}

void sudoku::secretTwosThrees(){
    array<set<int>, 9> valPosSet;
    list<int> tempTwos;
    list<int> tempThrees;
    for (int b = 0; b < 9; b++)
    {
        valPosSet = {};
        tempTwos.clear();
        tempThrees.clear();
        int boxStartRow = (b / 3) * 3;
        int boxStartCol = (b % 3) * 3;
        for (int r = 0; r < 3; r++){
            for(int c = 0; c < 3; c++){
                int row = r + boxStartRow;
                int col = c + boxStartCol;
                for(int v = 0; v < 9; v++){
                    if(options[row][col][v]){
                        valPosSet[v].insert(row * 9 + col);
                    }
                }
            }
        }
        for(int v = 0; v < 9; v++){
            if(valPosSet[v].size() == 2){
                tempTwos.push_back(v);
            }
            else if(valPosSet[v].size() == 3){
                tempThrees.push_back(v);
            }
        }
        for(int a : tempTwos){
            for(int b : tempTwos){
                if(b == a){
                    continue;
                }
                if(*valPosSet[a].begin() == *valPosSet[b].begin() && *--valPosSet[a].end() == *--valPosSet[b].end()){
                    for(int i = 0; i < 9; i++){
                        options[*valPosSet[a].begin() / 9][*valPosSet[a].begin() % 9][i] = false;
                        options[*--valPosSet[a].end() / 9][*--valPosSet[a].end() % 9][i] = false;
                    }
                    options[*valPosSet[a].begin() / 9][*valPosSet[a].begin() % 9][a] = true;
                    options[*--valPosSet[a].end() / 9][*--valPosSet[a].end() % 9][a] = true;
                    options[*valPosSet[b].begin() / 9][*valPosSet[b].begin() % 9][b] = true;
                    options[*--valPosSet[b].end() / 9][*--valPosSet[b].end() % 9][b] = true;
                }
            }
        }
        for(int a:tempThrees){
            for(int b : tempThrees){
                if(b == a){
                    continue;
                }
                for(int c : tempThrees){
                    if(b == c || a == c){
                        continue;
                    }
                    if(*valPosSet[a].begin() == *valPosSet[b].begin() && *valPosSet[a].begin() == *valPosSet[c].begin()
                    && *++valPosSet[a].begin() == *++valPosSet[b].begin() && *++valPosSet[a].begin() == *++valPosSet[c].begin()
                    && *--valPosSet[a].end() == *--valPosSet[b].end() && *--valPosSet[a].end() == *--valPosSet[c].end()){
                        for(int i = 0; i < 9; i++){
                            options[*valPosSet[a].begin() / 9][*valPosSet[a].begin() % 9][i] = false;
                            options[*++valPosSet[a].begin() / 9][*++valPosSet[a].begin() % 9][i] = false;
                            options[*--valPosSet[a].end() / 9][*--valPosSet[a].end() % 9][i] = false;
                        }
                        options[*valPosSet[a].begin() / 9][*valPosSet[a].begin() % 9][a] = true;
                        options[*++valPosSet[a].begin() / 9][*++valPosSet[a].begin() % 9][a] = true;
                        options[*--valPosSet[a].end() / 9][*--valPosSet[a].end() % 9][a] = true;
                        options[*valPosSet[b].begin() / 9][*valPosSet[b].begin() % 9][b] = true;
                        options[*++valPosSet[b].begin() / 9][*++valPosSet[b].begin() % 9][b] = true;
                        options[*--valPosSet[b].end() / 9][*--valPosSet[b].end() % 9][b] = true;
                        options[*valPosSet[c].begin() / 9][*valPosSet[c].begin() % 9][c] = true;
                        options[*++valPosSet[c].begin() / 9][*++valPosSet[c].begin() % 9][c] = true;
                        options[*--valPosSet[c].end() / 9][*--valPosSet[c].end() % 9][c] = true;                    }
                }
            }
        }
    }
    
}


void sudoku::solve(){
    nakedOnes();
    oneInSquares();
    oneInRows();
    oneInCols();
    openTwosThrees();
    secretTwosThrees();
}