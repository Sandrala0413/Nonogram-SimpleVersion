#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include "FileMgr.h"
#include "config.h"
using namespace std;


ifstream in;
string line;
ofstream out;

FileMgr::FileMgr(){
    in.open("input.txt");
    out.open("output.txt");
    if(!in.is_open()){
        cout << "Failed to open file.\n";
        return; // EXIT_FAILURE
    }

    while(getline(in, line)){
        istringstream lineStream(line);
        vector<int> row;
        int value;

        while(lineStream >> value){
            row.push_back(value);   //讀取一row的每個數字
        }

        rawData.push_back(row);    //放一row進去
    }

    in.close();
}

vector<vector<int>> FileMgr::getQuestion(int q){
    vector<vector<int>> temp;
    for(int i = (q-1)*51+1; i < q*51; i++){
        temp.push_back(rawData[i]);
    }

    return temp;
}

void FileMgr::writeFile(vector<vector<char>> puzzle, int q){
    out << "Question " << q << endl;
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            out << puzzle[i][j];
        }
        out << endl;
    }
}

void FileMgr::writeFile(double time){
    out << "Execution time: " << time << endl << endl;
}