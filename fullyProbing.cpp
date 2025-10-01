#include <vector>
#include <iostream>
#include "FullyProbing.h"
#include "config.h"
#include "LineSolver.h"

using namespace std;

FullyProbing::FullyProbing(vector<vector<char>> puzzle, vector<vector<int>> descrip){
    G = puzzle;
    description = descrip;
}

vector<vector<char>> FullyProbing::getG(){
    return G;
}

int FullyProbing::getStatus(){
    return status;
}

void FullyProbing::FP1(){
    int i;
    while(true){
        LineSolver lineSolver(G, description);

        lineSolver.propagate();

        status = lineSolver.getStatus();
        // cout << status<<endl;

        G = lineSolver.getG();  //UpdateOnAllG
        if(status == CONFLICT || status == SOLVED){
            return;
        }  

        bool isBreak = false;
        for(i = 0; i < SIZE; i++){
            for(int j = 0; j < SIZE; j++){
                if(G[i][j] == 'u'){
                    status = probe(i, j);
                    if(status == CONFLICT || status == SOLVED)  return;
                    if(status == PAINTED){
                        isBreak = true;
                        break;
                    }
                }
            }
            if(isBreak){
                break;
            }
        }

        if(i == SIZE)   return;
    }
}

int FullyProbing::probe(int i, int j){
    // newSolved = 0;

    vector<vector<char>> Gp0 = G;
    Gp0[i][j] = '0';
    vector<vector<char>> Gp1 = G;
    Gp1[i][j] = '1';

    //probG(p, 0)
    LineSolver lineSolver0(Gp0, description);
    lineSolver0.propagate();
    int Gp0_Status = lineSolver0.getStatus();
    //probG(p, 1)
    LineSolver lineSolver1(Gp1, description);
    lineSolver1.propagate();
    int Gp1_Status = lineSolver1.getStatus();

    vector<vector<char>> _G(SIZE, vector<char>(SIZE, 'u'));

    Gp0 = lineSolver0.getG();
    Gp1 = lineSolver1.getG();
    if(Gp0_Status == CONFLICT && Gp1_Status == CONFLICT){
        return CONFLICT;
    }
    else if(Gp0_Status == CONFLICT){
        _G = Gp1;
        // newSolved += lineSolver0.getNewSolved();
    }
    else if(Gp1_Status == CONFLICT){
        _G = Gp0;
        // newSolved += lineSolver1.getNewSolved();
    }
    else{   //merge
        for(int i = 0; i < SIZE; i++){
            for(int j = 0; j < SIZE; j++){
                if((Gp0[i][j] == '1' && Gp1[i][j] == '1') || (Gp0[i][j] == '0' && Gp1[i][j] == '0')){
                    _G[i][j] = Gp0[i][j];
                    // newSolved++;
                }
                else{
                    _G[i][j] = 'u';
                }
            }
        }
    }

    if(Gp0_Status == SOLVED){   //test
        G = Gp0;
        return SOLVED;
    }
    else if(Gp1_Status == SOLVED){
        G = Gp1;
        return SOLVED;
    }

    bool isUpdate = false;
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            if(_G[i][j] != G[i][j]){
                isUpdate = true;
                break;
            }
        }
        if(isUpdate){
            G = _G;
            return PAINTED;
        }
    }
    

    return INCOMPLETE;
}