#include "MatrixLine.h"
#include "ConsoleUtils.h"

MatrixLine::MatrixLine(int speed, int length, bool epilepsy, int width, int height)
    : maxLength(length), epilepsyMode(epilepsy), screenWidth(width), headX(0) {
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
    if (headX < screenWidth) {
        char sym = ConsoleUtils::getRandomPrintableChar();
        int color = epilepsyMode ? ConsoleUtils::getRandomColor() : 10;

        auto newChar = std::make_unique<MatrixChar>(sym, color, headX, yPos);
        newChar->draw();
        body.insert(0, std::move(newChar));
    }

    if (static_cast<int>(body.size()) > maxLength || (headX >= screenWidth && !body.isEmpty())) {
        size_t lastIdx = body.size() - 1;
        body.get(lastIdx)->erase();
        body.removeAt(lastIdx);
    }

    headX++;
}

bool MatrixLine::isFinished() const {
    return headX >= screenWidth && body.isEmpty();
}
