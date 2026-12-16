#include "MatrixChar.h"
#include "ConsoleUtils.h"
#include <iostream>

MatrixChar::MatrixChar(char val, int col, int posX, int posY)
    : value(val), color(col), x(posX), y(posY) {}

void MatrixChar::draw() const {
    ConsoleUtils::setCursorPosition(x, y);
    ConsoleUtils::setColor(color);
    std::cout << value;
}

void MatrixChar::erase() const {
    ConsoleUtils::setCursorPosition(x, y);
    std::cout << ' ';
}

int MatrixChar::getX() const { return x; }
int MatrixChar::getY() const { return y; }
