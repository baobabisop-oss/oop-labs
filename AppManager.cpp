#include "AppManager.h"
#include "ConsoleUtils.h"
#include "MatrixLine.h"
#include <iostream>
#include <limits>
#include <memory>
#include <cctype>

AppManager::AppManager() : speed(10), length(10), epilepsyMode(false) {}

void AppManager::printHelp() const {
    std::cout << "Использование: matrix.exe [скорость] [длина] [режим_эпилепсии]\n\n"
              << "Параметры:\n"
              << "  скорость          Целое число от 1 до 30 (символов в секунду)\n"
              << "  длина             Целое число от 1 до 30 (символов)\n"
              << "  режим_эпилепсии   Y (включить) или N (выключить)\n\n"
              << "Пример запуска:\n"
              << "  matrix.exe 23 8 Y\n\n"
              << "Запуск без параметров открывает интерактивный режим.\n";
}

bool AppManager::validateParams(int spd, int len, char epi) {
    char upperEpi = static_cast<char>(std::toupper(static_cast<unsigned char>(epi)));
    if (spd < 1 || spd > 30) return false;
    if (len < 1 || len > 30) return false;
    if (upperEpi != 'Y' && upperEpi != 'N') return false;

    speed = spd;
    length = len;
    epilepsyMode = (upperEpi == 'Y');
    return true;
}

bool AppManager::parseCLI(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "/?") {
            printHelp();
            return false;
        }
    }

    if (argc == 4) {
        try {
            int spd = std::stoi(argv[1]);
            int len = std::stoi(argv[2]);
            std::string epiStr = argv[3];

            if (epiStr.length() == 1 && validateParams(spd, len, epiStr[0])) {
                return true;
            }
        } catch (...) {
        }
    }

    std::cerr << "Ошибка: неверные параметры командной строки.\n"
              << "Используйте --help или /? для справки.\n";
    return false;
}

void AppManager::runInteractiveInput() {
    while (true) {
        std::cout << "Введите скорость линий (1 - 30): ";
        if (std::cin >> speed && speed >= 1 && speed <= 30) {
            break;
        }
        std::cout << "Ошибка! Введите целое число от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    while (true) {
        std::cout << "Введите длину линий (1 - 30): ";
        if (std::cin >> length && length >= 1 && length <= 30) {
            break;
        }
        std::cout << "Ошибка! Введите целое число от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    char epiInput;
    while (true) {
        std::cout << "Включить режим эпилепсии? (Y/N): ";
        if (std::cin >> epiInput) {
            char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(epiInput)));
            if (upper == 'Y' || upper == 'N') {
                epilepsyMode = (upper == 'Y');
                break;
            }
        }
        std::cout << "Ошибка! Введите Y или N.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }
}

int AppManager::run(int argc, char* argv[]) {
    if (argc > 1) {
        if (!parseCLI(argc, argv)) {
            return 1;
        }
    } else {
        runInteractiveInput();
    }

    ConsoleUtils::clearScreen();
    ConsoleUtils::initConsole();

    int width = ConsoleUtils::getConsoleWidth();
    int height = ConsoleUtils::getConsoleHeight();
    int delayMs = 1000 / speed;

    auto line = std::make_unique<MatrixLine>(length, epilepsyMode, width, height);

    while (true) {
        line->step();
        if (line->isFinished()) {
            width = ConsoleUtils::getConsoleWidth();
            height = ConsoleUtils::getConsoleHeight();
            line->reset(width, height);
        }
        ConsoleUtils::sleepMs(delayMs);
    }

    return 0;
}
