#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <unistd.h>
#include <sys/ioctl.h> 

#include "console.h"


void Console::init() {
    termios raw;
    tcgetattr(STDIN_FILENO, &origTermios_);
    raw = origTermios_;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    hideCursor();
    clearScreen();
}

void Console::shutdown() {
    showCursor();
    setColor(White);
    gotoXY(0, getHeight());
    std::cout << std::endl;
    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios_);
}

void Console::clearScreen() { std::cout << "\x1b[2J\x1b[H"; std::cout.flush(); }
void Console::hideCursor()  { std::cout << "\x1b[?25l"; std::cout.flush(); }
void Console::showCursor()  { std::cout << "\x1b[?25h"; std::cout.flush(); }

void Console::gotoXY(int x, int y) {
    std::cout << "\x1b[" << (y + 1) << ";" << (x + 1) << "H";
}

void Console::setColor(int colorCode) {
    std::cout << "\x1b[" << colorCode << "m";
}

void Console::resetColor() { std::cout << "\x1b[0m"; }

void Console::putChar(int x, int y, char ch, int colorCode) {
    gotoXY(x, y);
    setColor(colorCode);
    std::cout << ch;
    resetColor();
    std::cout.flush();
}

void Console::eraseChar(int x, int y) {
    gotoXY(x, y);
    std::cout << ' ';
    std::cout.flush();
}

void Console::sleepMs(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

bool Console::escPressed() {
    unsigned char c;
    int n = read(STDIN_FILENO, &c, 1);
    return (n == 1 && c == 27);
}

int Console::getWidth()  { return getSize(true); }
int Console::getHeight() { return getSize(false); }

int Console::randomBrightColor() {
    static const int palette[] = { Red, Yellow, Blue, Magenta, Cyan, White };
    return palette[std::rand() % 6];
}

int Console::getSize(bool width) {
    struct winsize ws {};
    int w = 80, h = 24;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        if (ws.ws_col > 0) w = ws.ws_col;
        if (ws.ws_row > 0) h = ws.ws_row;
    }
    return width ? w : h;
}
