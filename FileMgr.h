#ifndef FILEMGR_H
#define FILEMGR_H

#include <vector>
#include <string>

class FileMgr{
public:
    FileMgr();

    // std::vector<std::vector<int>> readFile();
    std::vector<std::vector<int>> getQuestion(int);
    void writeFile(std::vector<std::vector<char>>, int);
    void writeFile(double);

private:
    std::vector<std::vector<int>> rawData;
};

#endif