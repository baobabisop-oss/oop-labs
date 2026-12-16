#pragma once
#include <chrono>

class Figure {
public:
    virtual ~Figure() = default;
    virtual void update(std::chrono::steady_clock::time_point currentTime) = 0;
    virtual void draw() const = 0;
    virtual void erase() const = 0;
    virtual bool isFinished() const = 0;
};
