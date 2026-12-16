#include "AppManager.h"
#include "ConsoleUtils.h"
#include "MatrixLine.h"
#include "Explosion.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <algorithm>
#include <chrono>

AppManager::AppManager()
    : frequency(3), speed(10), length(10), epilepsyMode(false),
      explosionProb(50), minRadius(1), maxRadius(3) {}

void AppManager::printHelp() const {
    std::cout << "Использование: matrix.exe [частота] [скорость] [длина] [эпилепсия] [вероятность] [мин_радиус] [макс_радиус]\n\n"
              << "Параметры:\n"
              << "  частота        Целое число от 1 до 30 (линий в секунду)\n"
              << "  скорость       Целое число от 1 до 30 (символов в секунду)\n"
              << "  длина          Целое число от 1 до 30 (символов)\n"
              << "  эпилепсия      Y (включить) или N (выключить)\n"
              << "  вероятность    Целое число от 1 до 1000 (вероятность взрыва на каждом шаге)\n"
              << "  мин_радиус     Целое число от 1 до 10 (минимальный радиус взрыва)\n"
              << "  макс_радиус    Целое число от мин_радиус до 10 (максимальный радиус взрыва)\n\n"
              << "Пример запуска:\n"
              << "  matrix.exe 3 23 8 Y 100 1 4\n\n"
              << "Запуск без параметров открывает интерактивный режим.\n";
}

bool AppManager::validateParams(int freq, int spd, int len, char epi, int prob, int minR, int maxR) {
    char upperEpi = static_cast<char>(std::toupper(static_cast<unsigned char>(epi)));
    if (freq < 1 || freq > 30) return false;
    if (spd < 1 || spd > 30) return false;
    if (len < 1 || len > 30) return false;
    if (upperEpi != 'Y' && upperEpi != 'N') return false;
    if (prob < 1 || prob > 1000) return false;
    if (minR < 1 || minR > 10) return false;
    if (maxR < minR || maxR > 10) return false;

    frequency = freq;
    speed = spd;
    length = len;
    epilepsyMode = (upperEpi == 'Y');
    explosionProb = prob;
    minRadius = minR;
    maxRadius = maxR;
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

    if (argc == 8) {
        try {
            int freq = std::stoi(argv[1]);
            int spd = std::stoi(argv[2]);
            int len = std::stoi(argv[3]);
            std::string epiStr = argv[4];
            int prob = std::stoi(argv[5]);
            int minR = std::stoi(argv[6]);
            int maxR = std::stoi(argv[7]);

            if (epiStr.length() == 1 && validateParams(freq, spd, len, epiStr[0], prob, minR, maxR)) {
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
        if (std::cin >> frequency && frequency >= 1 && frequency <= 30) break;
        std::cout << "Ошибка! Введите целое число от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    while (true) {
        std::cout << "Введите скорость линий (1 - 30): ";
        if (std::cin >> speed && speed >= 1 && speed <= 30) break;
        std::cout << "Ошибка! Введите целое число от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    while (true) {
        std::cout << "Введите длину линий (1 - 30): ";
        if (std::cin >> length && length >= 1 && length <= 30) break;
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

    while (true) {
        std::cout << "Введите вероятность взрыва (1 - 1000): ";
        if (std::cin >> explosionProb && explosionProb >= 1 && explosionProb <= 1000) break;
        std::cout << "Ошибка! Введите целое число от 1 до 1000.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    while (true) {
        std::cout << "Введите минимальный радиус взрыва (1 - 10): ";
        if (std::cin >> minRadius && minRadius >= 1 && minRadius <= 10) break;
        std::cout << "Ошибка! Введите целое число от 1 до 10.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    while (true) {
        std::cout << "Введите максимальный радиус взрыва (" << minRadius << " - 10): ";
        if (std::cin >> maxRadius && maxRadius >= minRadius && maxRadius <= 10) break;
        std::cout << "Ошибка! Введите целое число от " << minRadius << " до 10.\n";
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
                figures.push_back(std::make_unique<MatrixLine>(speed, length, epilepsyMode, explosionProb, w, h));
                spawnSchedule.pop_front();
            }
            secondStart = now;
            elapsedInSecond = 0;
            generateSpawnSchedule();
        }

        while (!spawnSchedule.empty() && elapsedInSecond >= spawnSchedule.front()) {
            int w = ConsoleUtils::getConsoleWidth();
            int h = ConsoleUtils::getConsoleHeight();
            figures.push_back(std::make_unique<MatrixLine>(speed, length, epilepsyMode, explosionProb, w, h));
            spawnSchedule.pop_front();
        }

        std::vector<std::unique_ptr<Figure>> newExplosions;

        for (auto& fig : figures) {
            fig->update(now);

            if (auto* line = dynamic_cast<MatrixLine*>(fig.get())) {
                int expX, expY;
                if (line->consumeExplosion(expX, expY)) {
                    int w = ConsoleUtils::getConsoleWidth();
                    int h = ConsoleUtils::getConsoleHeight();
                    int radius = ConsoleUtils::getRandomInt(minRadius, maxRadius);
                    newExplosions.push_back(std::make_unique<Explosion>(expX, expY, radius, w, h));
                }
            }
        }

        for (auto& exp : newExplosions) {
            figures.push_back(std::move(exp));
        }

        figures.erase(
            std::remove_if(figures.begin(), figures.end(),
                [](const std::unique_ptr<Figure>& fig) {
                    return fig->isFinished();
                }),
            figures.end()
        );

        ConsoleUtils::sleepMs(5);
    }

    return 0;
}
