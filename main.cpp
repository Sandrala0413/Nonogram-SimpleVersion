#include "FileMgr.h"
#include "BackTracking.h"
#include "config.h"
#include <time.h>
#include <vector>
#include <iostream>

using namespace std;

int main(){
    int q = 1;
    FileMgr fileMgr;
    int status;
    double start, end, time, total[1001] = {0};

    while(q != 1000){
        vector<vector<int>> description = fileMgr.getQuestion(q);
        vector<vector<char>> ansPuzzle(SIZE, vector<char>(SIZE, 'u'));

        start = clock();
        BackTracking backTracking(ansPuzzle, description);

        backTracking.backtracking(ansPuzzle);

        ansPuzzle = backTracking.getG();
        status = backTracking.getStatus();

        if(status == CONFLICT){
            cout << "Question " << q << " is unsolvable." << endl;
        }
        else if(status == SOLVED){
            cout << "Question " << q << " is solved." << endl; 
            fileMgr.writeFile(ansPuzzle, q);
        }

        q++;

        end = clock();
        time = (end - start) / CLOCKS_PER_SEC;
        fileMgr.writeFile(time);
        total[q] = time;
    }

    double sum = 0;
    for(int i = 1; i < 1001; i++){
        sum += total[i];
    }
    cout << "Total time: " << sum << " SEC" << endl;
}