#pragma once
#include "MatrixChar.h"
#include <deque>
#include <memory>

class MatrixLine {
private:
    int maxLength;
    bool epilepsyMode;
    int screenWidth;
    int yPos;
    int headX;
    std::deque<std::unique_ptr<MatrixChar>> body;

public:
    MatrixLine(int length, bool epilepsy, int width, int height);
    void reset(int width, int height);
    void step();
    bool isFinished() const;
};
