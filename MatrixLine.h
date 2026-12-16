#pragma once
#include "Figure.h"
#include "MatrixChar.h"
#include <deque>
#include <memory>
#include <chrono>

class MatrixLine : public Figure {
private:
    int maxLength;
    bool epilepsyMode;
    int screenWidth;
    int screenHeight;
    int yPos;
    int headX;
    int stepIntervalMs;
    int explosionProb;
    bool justExploded;
    int lastExplosionX;
    int lastExplosionY;
    std::chrono::steady_clock::time_point lastStepTime;
    std::deque<std::unique_ptr<MatrixChar>> body;

    void step();

public:
    MatrixLine(int speed, int length, bool epilepsy, int prob, int width, int height);
    void update(std::chrono::steady_clock::time_point currentTime) override;
    void draw() const override;
    void erase() const override;
    bool isFinished() const override;

    bool consumeExplosion(int& outX, int& outY);
};
