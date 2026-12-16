#pragma once
#include <string>

class AppManager {
private:
    int speed;
    int length;
    bool epilepsyMode;

    void printHelp() const;
    bool parseCLI(int argc, char* argv[]);
    void runInteractiveInput();
    bool validateParams(int spd, int len, char epi);

public:
    AppManager();
    int run(int argc, char* argv[]);
};
