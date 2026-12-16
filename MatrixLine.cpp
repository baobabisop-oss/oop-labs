#include "MatrixLine.h"
#include "ConsoleUtils.h"

MatrixLine::MatrixLine(int length, bool epilepsy, int width, int height)
    : maxLength(length), epilepsyMode(epilepsy) {
    reset(width, height);
}

void MatrixLine::reset(int width, int height) {
    for (const auto& ch : body) {
        if (ch->getX() >= 0 && ch->getX() < screenWidth) {
            ch->erase();
        }
    }
    body.clear();
    screenWidth = width;
    yPos = ConsoleUtils::getRandomInt(0, height - 2);
    headX = 0;
}

void MatrixLine::step() {
    if (headX < screenWidth) {
        char sym = ConsoleUtils::getRandomPrintableChar();
        int color = epilepsyMode ? ConsoleUtils::getRandomColor() : 10;

        auto newChar = std::make_unique<MatrixChar>(sym, color, headX, yPos);
        newChar->draw();
        body.push_front(std::move(newChar));
    }

    if (static_cast<int>(body.size()) > maxLength || (headX >= screenWidth && !body.empty())) {
        body.back()->erase();
        body.pop_back();
    }

    headX++;
}

bool MatrixLine::isFinished() const {
    return headX >= screenWidth && body.empty();
}
