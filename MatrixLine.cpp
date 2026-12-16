#include "MatrixLine.h"
#include "ConsoleUtils.h"

MatrixLine::MatrixLine(int speed, int length, bool epilepsy, int prob, int width, int height)
    : maxLength(length), epilepsyMode(epilepsy), screenWidth(width), screenHeight(height),
      headX(0), explosionProb(prob), justExploded(false), lastExplosionX(0), lastExplosionY(0) {
    stepIntervalMs = 1000 / speed;
    yPos = ConsoleUtils::getRandomInt(0, height - 2);
    lastStepTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(stepIntervalMs);
}

void MatrixLine::update(std::chrono::steady_clock::time_point currentTime) {
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastStepTime).count();
    if (elapsed >= stepIntervalMs && !isFinished()) {
        step();
        lastStepTime = currentTime;
    }
}

void MatrixLine::step() {
    if (maxLength <= 0) {
        erase();
        body.clear();
        return;
    }

    if (headX < screenWidth) {
        char sym = ConsoleUtils::getRandomPrintableChar();
        int color = epilepsyMode ? ConsoleUtils::getRandomColor() : 10;

        auto newChar = std::make_unique<MatrixChar>(sym, color, headX, yPos);
        newChar->draw();
        body.push_front(std::move(newChar));
    }

    while (static_cast<int>(body.size()) > maxLength || (headX >= screenWidth && !body.empty())) {
        body.back()->erase();
        body.pop_back();
    }

    if (!body.empty() && ConsoleUtils::getRandomInt(1, 1000) <= explosionProb) {
        lastExplosionX = body.front()->getX();
        lastExplosionY = body.front()->getY();
        justExploded = true;
        maxLength--;

        if (maxLength <= 0) {
            erase();
            body.clear();
        } else if (static_cast<int>(body.size()) > maxLength) {
            body.back()->erase();
            body.pop_back();
        }
    }

    headX++;
}

void MatrixLine::draw() const {
    for (const auto& ch : body) {
        ch->draw();
    }
}

void MatrixLine::erase() const {
    for (const auto& ch : body) {
        ch->erase();
    }
}

bool MatrixLine::isFinished() const {
    return maxLength <= 0 || (headX >= screenWidth && body.empty());
}

bool MatrixLine::consumeExplosion(int& outX, int& outY) {
    if (justExploded) {
        outX = lastExplosionX;
        outY = lastExplosionY;
        justExploded = false;
        return true;
    }
    return false;
}
