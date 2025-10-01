//backtracking FP1 probe
#include <vector>
#include "LineSolver.h"
#include "config.h"
#include "BackTracking.h"
#include "FullyProbing.h"
#include <iostream>
using namespace std;

BackTracking::BackTracking(vector<vector<char>> puzzle, vector<vector<int>> description){
    this->G = puzzle;
    this->description = description;
}

vector<vector<char>> BackTracking::getG(){
    return this->G;
}

int BackTracking::getStatus(){
    return this->status;
}

vector<int> BackTracking::choosePixel(vector<vector<char>> _G){        //p = argmax((m0+1) * (m1+1))
    // vector<vector<char>> Gp0 = _G;
    // vector<vector<char>> Gp1 = _G;
    // vector<vector<cellState>> puzzle = _G.getPuzzleTable();
    vector<int> pixel = {0, 0};
    // int max = -1;
    // for(int i = 0; i < SIZE; i++){
    //     for(int j = 0; j < SIZE; j++){
    //         if(puzzle[i][j] == UNKNOWN){
    //             Gp0 = _G;
    //             Gp0.setCellState(i, j, EMPTY);
    //             probe(Gp0, i, j);
    //             int m0 = newSolved;
    //             Gp1.setCellState(i, j, FILLED);
    //             probe(Gp1, i, j);
    //             int m1 = newSolved;
    //             int temp = (m0+1) * (m1+1);
    //             if(temp > max){
    //                 max = temp;
    //                 pixel[0] = i;
    //                 pixel[1] = j;
    //             }
    //         }
    //     }
    // }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (_G[i][j] == 'u') {
                pixel[0] = i;
                pixel[1] = j;
                return pixel;
            }
        }
    }

    return pixel;
}

int BackTracking::backtracking(vector<vector<char>> _G){
    FullyProbing fullyProbing(_G, description);
    fullyProbing.FP1();
    status = fullyProbing.getStatus();


    if(status == CONFLICT || status == SOLVED){
        G = fullyProbing.getG();
        return status;
    }

    _G = fullyProbing.getG();

    vector<int> p = choosePixel(_G);
    
    vector<vector<char>> Gp0 = _G;
    Gp0[p[0]][p[1]] = '0';
    vector<vector<char>> Gp1 = _G;
    Gp1[p[0]][p[1]] = '1';

    if(backtracking(Gp0) == SOLVED){
        // G = Gp0;
        return SOLVED;
    }

    if(backtracking(Gp1) == SOLVED){
        // G = Gp1;
        return SOLVED;
    }

    return UNSOLVED;
}





