#include <vector>
#include <string>
#include <deque>
#include <iostream>
#include "LineSolver.h"
#include "config.h"
using namespace std;

    
LineSolver::LineSolver(vector<vector<char>> puzzle, vector<vector<int>> description){
    this->G = puzzle;
    this->description = description;
}

int LineSolver::getStatus(){
    return status;
}

vector<vector<char>> LineSolver::getG(){
    return this->G;
}

void LineSolver::propagate(){
    newSolved = 0;
    deque<int> L;
    bool lineInQueue[50];
    fill_n(lineInQueue, 50, true);

    for(int i = 0; i < SIZE*2; i++){         //to record the line need to paint
        L.push_back(i);                      //col:0-24  row:25-49
    }

    while(!L.empty()){
        int index = L.front();
        L.pop_front();
        lineInQueue[index] = false;
        line = getPuzzleLine(index);
        line.insert(line.begin(), 'u');
        descrip = description[index];

        if(!Fix(SIZE, descrip.size()-1)){
            status = CONFLICT;
            return;
        }
        
        //paint a line
        string newLine = Paint(SIZE, descrip.size()-1);
        string originLine(line.begin(), line.end());

        if(originLine.substr(1) != newLine.substr(1)){
            for(int i = 1; i < SIZE + 1; i++){
                if(originLine[i] != newLine[i]){
                    if(index >= SIZE){
                        int tmp = index - SIZE;
                        G[tmp][i-1] = newLine[i];
                        if (!lineInQueue[i - 1]) {
                            L.push_back(i - 1);
                        }
                    }
                    else{
                        G[i-1][index] = newLine[i];
                        if (!lineInQueue[i + SIZE - 1]) {
                            L.push_back(i + SIZE - 1);
                        }
                    }
                }
                
            }
            
        }
    }

    //test
    // for(int i = 0; i < SIZE; i++){
    //     for(int j = 0; j < SIZE; j++){
    //         cout << G.getCellState(i, j);
    //     }
    //     cout << endl;
    // }
    
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            if(G[i][j] == 'u'){
                status = UNSOLVED;
                return;
            }
        }
    }

    status = SOLVED;
    return;
}

//i = index of pixel
//j = number of description
bool LineSolver::Fix(int i, int j){
    if(i < -1) return false;
    else if((i == -1 || i == 0) && j  == -1)    return true;    //sloved
    else if((i == -1 || i == 0) && j >= 0)  return false;       //conflict
    else    return Fix0(i, j) || Fix1(i, j);
}

bool LineSolver::Fix0(int i, int j){
    if(line[i] != '1')   return Fix(i-1, j);
    return false;
}

bool LineSolver::Fix1(int i, int j){
    if(j >= 0 && i >= descrip[j]){
        for(int k = i; k  > i - descrip[j]; k--){
            if(line[k] == '0')    return false;
        }
        if(line[i - descrip[j]] != '1')  return Fix(i - descrip[j] - 1, j - 1);
    }
    return false;
}

//paint pixel
//return painted line
string LineSolver::Paint(int i, int j){
    if(i >= 0){     //_Paint(i, j)
        return _Paint(i, j);
    }
    return "";
}

string LineSolver::_Paint(int i, int j){
    bool f0 = Fix0(i, j), f1 = Fix1(i, j);
    if(f0 && !f1)   return Paint0(i, j);
    if(!f0 && f1)   return Paint1(i, j);
    else    return merge(Paint0(i, j), Paint1(i, j));
}

string LineSolver::Paint0(int i, int j){
    return Paint(i-1, j) + '0';
}

string LineSolver::Paint1(int i, int j){
    string tmp = "0";
    for(int k = 1; k <= descrip[j]; k++){
        tmp += '1';
    }
    // cout << tmp << endl;
    return Paint(i - descrip[j] - 1, j - 1) + tmp;
}

string LineSolver::merge(string s0, string s1){
    string tmp = "";
    for(int i = 0; i < s0.length(); i++){
        if(s0[i] == '0' && s1[i] == '0'){
            tmp += '0';
        }
        else if(s0[i] == '1' && s1[i] == '1'){
            tmp += '1';
        }
        else tmp += 'u';
    }
    // cout << tmp << endl;
    return tmp;
}

vector<char> LineSolver::getPuzzleLine(int line){
    if(line >= SIZE){
        return G[line - SIZE];
    }
    else{
        vector<char> tmp;
        for(vector<char> s : G){
            tmp.push_back(s[line]);
        }
        return tmp;
    }
}

// int LineSolver::getNewSolved(){
//     return newSolved;
// }
