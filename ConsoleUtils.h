#pragma once
#include <string>

class ConsoleUtils {
public:
    static void initConsole();
    static void setCursorPosition(int x, int y);
    static void setColor(int color);
    static void clearScreen();
    static int getConsoleWidth();
    static int getConsoleHeight();
    static int getRandomInt(int min, int max);
    static char getRandomPrintableChar();
    static int getRandomColor();
    static void sleepMs(int milliseconds);
};
