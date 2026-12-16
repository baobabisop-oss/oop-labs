#pragma once
#include "Figure.h"
#include "MatrixChar.h"
#include <vector>
#include <memory>
#include <chrono>

class Explosion : public Figure {
private:
    int centerX;
    int centerY;
    int maxRadius;
    int currentRadius;
    int screenWidth;
    int screenHeight;
    int stepIntervalMs;
    std::chrono::steady_clock::time_point lastStepTime;
    std::vector<std::unique_ptr<MatrixChar>> particles;

    void buildRing();

public:
    Explosion(int x, int y, int radius, int width, int height);
    void update(std::chrono::steady_clock::time_point currentTime) override;
    void draw() const override;
    void erase() const override;
    bool isFinished() const override;
};
