#pragma once
#include "Figure.h"
#include <string>
#include <vector>
#include <deque>
#include <memory>

class AppManager {
private:
    int frequency;
    int speed;
    int length;
    bool epilepsyMode;
    int explosionProb;
    int minRadius;
    int maxRadius;

    std::vector<std::unique_ptr<Figure>> figures;
    std::deque<int> spawnSchedule;

    void printHelp() const;
    bool parseCLI(int argc, char* argv[]);
    void runInteractiveInput();
    bool validateParams(int freq, int spd, int len, char epi, int prob, int minR, int maxR);
    void generateSpawnSchedule();

public:
    AppManager();
    int run(int argc, char* argv[]);
};
