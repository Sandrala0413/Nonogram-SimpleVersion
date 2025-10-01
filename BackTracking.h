#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#include <vector>
// #include "Puzzle.h"
#include "LineSolver.h"
#include "FullyProbing.h"

class BackTracking{
public:
    BackTracking(std::vector<std::vector<char>>, std::vector<std::vector<int>>);
    std::vector<std::vector<char>> getG();
    int getStatus();
    int backtracking(std::vector<std::vector<char>>);
    // Puzzle FP1(Puzzle);
    // int probe(Puzzle, int, int);

private:
    std::vector<std::vector<char>> G;
    int status;
    int probeStatus;
    std::vector<std::vector<int>> description;
    int newSolved;
    std::vector<int> choosePixel(std::vector<std::vector<char>> _G);
    int probeG(std::vector<std::vector<char>> _G, int i, int j);
};

#endif
