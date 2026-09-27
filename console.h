#ifndef CONSOLE_H
#define CONSOLE_H

#include <termios.h>

class Console {
public:
    enum Color {
        Black = 30, Red = 31, Green = 32, Yellow = 33,
        Blue = 34, Magenta = 35, Cyan = 36, White = 37
    };
        
    static void init();
    static void shutdown();
    static void clearScreen();
    static void hideCursor();
    static void showCursor();
    static void gotoXY(int x, int y);
    static void setColor(int colorCode);
    static void resetColor();
    static void putChar(int x, int y, char ch, int colorCode);
    static void eraseChar(int x, int y);
    static void sleepMs(int ms);
    static bool escPressed();
    static int getWidth();
    static int getHeight();
    static int randomBrightColor();
    
private:
    static int getSize(bool width);
    static inline termios origTermios_{};
};

#endif
