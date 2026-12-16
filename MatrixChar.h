#pragma once

class MatrixChar {
private:
    char value;
    int color;
    int x;
    int y;

public:
    MatrixChar(char val, int col, int posX, int posY);
    void draw() const;
    void erase() const;
    int getX() const;
    int getY() const;
};
