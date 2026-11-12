#include <cctype>
#include <iostream>
#include <string>

#include "app_manager.h"

static bool parseIntInRange(const std::string& text, int low, int high, int& result) {
    if (text.empty()) return false;
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
    }
    try {
        const int value = std::stoi(text);
        if (value < low || value > high) return false;
        result = value;
        return true;
    } catch (...) {
        return false;
    }
}

static bool parseEpilepsyFlag(const std::string& text, bool& result) {
    if (text.size() != 1) return false;
    const char flag = static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
    if (flag == 'Y') { result = true; return true; }
    if (flag == 'N') { result = false; return true; }
    return false;
}

static int readInt(const char* prompt, int low, int high) {
    std::string input;
    int value = 0;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (parseIntInRange(input, low, high, value)) return value;
        std::cout << "Некорректное значение. Допустимый диапазон: " << low << '-' << high << ".\n";
    }
}

static Params readParamsInteractively() {
    Params params;
    params.freq = readInt("Введите частоту появления линий (1-30, линий/сек): ", 1, 30);
    params.speed = readInt("Введите скорость линии (1-30, симв/сек): ", 1, 30);
    params.length = readInt("Введите длину линии (1-30, символов): ", 1, 30);

    std::string input;
    while (true) {
        std::cout << "Включить режим эпилепсии? (Y/N): ";
        std::getline(std::cin, input);
        if (parseEpilepsyFlag(input, params.epilepsy)) break;
        std::cout << "Некорректное значение. Введите Y или N.\n";
    }

    params.explosionProbability = readInt("Вероятность взрыва (1-1000 для шага): ", 1, 1000);
    params.minExplosionRadius = readInt("Минимальный радиус взрыва (1-10): ", 1, 10);
    params.maxExplosionRadius = readInt("Максимальный радиус взрыва (минимальный радиус-10): ",
                                        params.minExplosionRadius, 10);
    return params;
}

static bool readParamsFromCli(int argc, char** argv, Params& params) {
    if (argc != 8) return false;
    return parseIntInRange(argv[1], 1, 30, params.freq) &&
           parseIntInRange(argv[2], 1, 30, params.speed) &&
           parseIntInRange(argv[3], 1, 30, params.length) &&
           parseEpilepsyFlag(argv[4], params.epilepsy) &&
           parseIntInRange(argv[5], 1, 1000, params.explosionProbability) &&
           parseIntInRange(argv[6], 1, 10, params.minExplosionRadius) &&
           parseIntInRange(argv[7], params.minExplosionRadius, 10, params.maxExplosionRadius);
}

static void printHelp(const char* programName) {
    std::cout <<
        "Matrix - лабораторная работа по ООП\n\n"
        "Использование:\n"
        "  " << programName << "                    запуск в диалоговом режиме\n"
        "  " << programName << " <частота линий> <скорость> <длина> <Y|N> <вероятность> <мин-радиус> <макс-радиус> запуск в режиме CLI\n"
        "  " << programName << " --help | /?         вывод этой справки\n\n"
        "Параметры:\n"
        "  скорость, длина, частота: целое число 1..30\n"
        "  вероятность: 1..1000 на каждом шаге\n"
        "  мин-радиус, макс-радиус: 1..10, макс-радиус >= мин-радиус\n"
        "  Y|N -  режим эпилепсии (вкл/выкл)\n\n"
        "Пример:\n"
        "  " << programName << " 3 23 8 Y 100 1 3\n";
}

int main(int argc, char** argv) {
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?")) {
        printHelp(argv[0]);
        return 0;
    }

    Params params;
    if (argc == 1) {
        params = readParamsInteractively();
    } else if (!readParamsFromCli(argc, argv, params)) {
        std::cerr << "Ошибка: некорректные аргументы командной строки.\n\n";
        printHelp(argv[0]);
        return 1;
    }

    AppManager app(params);
    app.run();
    return 0;
}
