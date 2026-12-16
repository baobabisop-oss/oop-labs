#include "Explosion.h"
#include "ConsoleUtils.h"
#include <cmath>

Explosion::Explosion(int x, int y, int radius, int width, int height)
    : centerX(x), centerY(y), maxRadius(radius), currentRadius(1),
      screenWidth(width), screenHeight(height), stepIntervalMs(500) {
    lastStepTime = std::chrono::steady_clock::now();
    buildRing();
    draw();
}

void Explosion::buildRing() {
    particles.clear();
    for (int dy = -currentRadius; dy <= currentRadius; ++dy) {
        for (int dx = -currentRadius; dx <= currentRadius; ++dx) {
            if (std::abs(dx) + std::abs(dy) == currentRadius) {
                int px = centerX + dx;
                int py = centerY + dy;
                if (px >= 0 && px < screenWidth && py >= 0 && py < screenHeight - 1) {
                    char sym = ConsoleUtils::getRandomPrintableChar();
                    int color = ConsoleUtils::getRandomColor();
                    particles.push_back(std::make_unique<MatrixChar>(sym, color, px, py));
                }
            }
        }
    }
}

void Explosion::update(std::chrono::steady_clock::time_point currentTime) {
    if (isFinished()) return;

    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastStepTime).count();
    if (elapsed >= stepIntervalMs) {
        erase();
        currentRadius++;
        lastStepTime = currentTime;

        if (currentRadius <= maxRadius) {
            buildRing();
            draw();
        } else {
            particles.clear();
        }
    }
}

void Explosion::draw() const {
    for (const auto& p : particles) {
        p->draw();
    }
}

void Explosion::erase() const {
    for (const auto& p : particles) {
        p->erase();
    }
}

bool Explosion::isFinished() const {
    return currentRadius > maxRadius;
}
