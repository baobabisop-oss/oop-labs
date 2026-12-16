#include "AppManager.h"
#include "ConsoleUtils.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <algorithm>
#include <chrono>

AppManager::AppManager() : frequency(3), speed(10), length(10), epilepsyMode(false) {}

void AppManager::printHelp() const {
    std::cout << "Использование: matrix.exe [частота] [скорость] [длина] [режим_эпилепсии]\n\n"
              << "Параметры:\n"
              << "  частота           Целое число от 1 до 30 (линий в секунду)\n"
              << "  скорость          Целое число от 1 до 30 (символов в секунду)\n"
              << "  длина             Целое число от 1 до 30 (символов)\n"
              << "  режим_эпилепсии   Y (включить) или N (выключить)\n\n"
              << "Пример запуска:\n"
              << "  matrix.exe 3 23 8 Y\n\n"
              << "Запуск без параметров открывает интерактивный режим.\n";
}

bool AppManager::validateParams(int freq, int spd, int len, char epi) {
    char upperEpi = static_cast<char>(std::toupper(static_cast<unsigned char>(epi)));
    if (freq < 1 || freq > 30) return false;
    if (spd < 1 || spd > 30) return false;
    if (len < 1 || len > 30) return false;
    if (upperEpi != 'Y' && upperEpi != 'N') return false;

    frequency = freq;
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

    if (argc == 5) {
        try {
            int freq = std::stoi(argv[1]);
            int spd = std::stoi(argv[2]);
            int len = std::stoi(argv[3]);
            std::string epiStr = argv[4];

            if (epiStr.length() == 1 && validateParams(freq, spd, len, epiStr[0])) {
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
        std::cout << "Введите частоту появления линий (1 - 30): ";
        if (std::cin >> frequency && frequency >= 1 && frequency <= 30) {
            break;
        }
        std::cout << "Ошибка! Введите целое число от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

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

void AppManager::generateSpawnSchedule() {
    spawnSchedule.clear();
    std::vector<int> times(frequency);
    for (int i = 0; i < frequency; ++i) {
        times[i] = ConsoleUtils::getRandomInt(0, 1000);
    }
    std::sort(times.begin(), times.end());
    for (int t : times) {
        spawnSchedule.push_back(t);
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

    auto secondStart = std::chrono::steady_clock::now();
    generateSpawnSchedule();

    while (true) {
        auto now = std::chrono::steady_clock::now();
        auto elapsedInSecond = std::chrono::duration_cast<std::chrono::milliseconds>(now - secondStart).count();

        if (elapsedInSecond >= 1000) {
            while (!spawnSchedule.empty()) {
                int w = ConsoleUtils::getConsoleWidth();
                int h = ConsoleUtils::getConsoleHeight();
                activeLines.push_back(std::make_unique<MatrixLine>(speed, length, epilepsyMode, w, h));
                spawnSchedule.pop_front();
            }
            secondStart = now;
            elapsedInSecond = 0;
            generateSpawnSchedule();
        }

        while (!spawnSchedule.empty() && elapsedInSecond >= spawnSchedule.front()) {
            int w = ConsoleUtils::getConsoleWidth();
            int h = ConsoleUtils::getConsoleHeight();
            activeLines.push_back(std::make_unique<MatrixLine>(speed, length, epilepsyMode, w, h));
            spawnSchedule.pop_front();
        }

        for (auto& line : activeLines) {
            line->update(now);
        }

        activeLines.erase(
            std::remove_if(activeLines.begin(), activeLines.end(),
                [](const std::unique_ptr<MatrixLine>& line) {
                    return line->isFinished();
                }),
            activeLines.end()
        );

        ConsoleUtils::sleepMs(5);
    }

    return 0;
}
