#ifndef FULLYPROBING_H
#define FULLYPROBING_H

// #include "Puzzle.h"
#include "LineSolver.h"
#include "config.h"
#include <vector>


class FullyProbing{
public:
    FullyProbing(std::vector<std::vector<char>>, std::vector<std::vector<int>>);
    std::vector<std::vector<char>> getG();
    int getStatus();

    void FP1();
    int probe(int, int);

private:
    std::vector<std::vector<char>> G;
    int status;
    std::vector<std::vector<int>> description;

};


#endif