#ifndef LINESOLVER_H
#define LINESOLVER_H

#include <vector>
#include <string>
#include "config.h"

// enum char{
//     EMPTY,  //空白
//     FILLED, //填黑
//     UNKNOWN //未決定
// };

class LineSolver{
public:
    LineSolver(std::vector<std::vector<char>>, std::vector<std::vector<int>>);
    int getStatus();
    std::vector<std::vector<char>> getG();
    void propagate();
    bool Fix(int i, int j);
    bool Fix0(int i, int j);
    bool Fix1(int i, int j);
    std::string Paint(int i, int j);
    std::string _Paint(int i, int j);
    std::string Paint0(int i, int j);
    std::string Paint1(int i, int j);
    std::string merge(std::string, std::string);
    // int getNewSolved();
private:
    std::vector<std::vector<char>> G;
    int status;
    std::vector<std::vector<int>> description;
    std::vector<char> getPuzzleLine(int);
    std::vector<char> line;
    std::vector<int> descrip;
    int newSolved;
};

#endif