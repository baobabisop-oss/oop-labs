#pragma once
#include "MatrixLine.h"
#include "LinkedList.h"
#include "ArrayList.h"
#include <string>
#include <memory>

class AppManager {
private:
    int frequency;
    int speed;
    int length;
    bool epilepsyMode;

    LinkedList<std::unique_ptr<MatrixLine>> activeLines;
    ArrayList<int> spawnSchedule;

    void printHelp() const;
    bool parseCLI(int argc, char* argv[]);
    void runInteractiveInput();
    bool validateParams(int freq, int spd, int len, char epi);
    void generateSpawnSchedule();

public:
    AppManager();
    int run(int argc, char* argv[]);
};
