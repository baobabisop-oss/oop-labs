#pragma once
#include "MatrixChar.h"
#include "LinkedList.h"
#include <memory>
#include <chrono>

class MatrixLine {
private:
    int maxLength;
    bool epilepsyMode;
    int screenWidth;
    int yPos;
    int headX;
    int stepIntervalMs;
    std::chrono::steady_clock::time_point lastStepTime;
    LinkedList<std::unique_ptr<MatrixChar>> body;

    void step();

public:
    MatrixLine(int speed, int length, bool epilepsy, int width, int height);
    void update(std::chrono::steady_clock::time_point currentTime);
    bool isFinished() const;
};
