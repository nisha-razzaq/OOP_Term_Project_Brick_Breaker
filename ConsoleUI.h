#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <windows.h>

enum Colors {
    DARK_GRAY = 8,
    BLUE = 9,
    GREEN = 10,
    CYAN = 11,
    RED = 12,
    MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

class ConsoleUI {
public:
    static void gotoXY(int x, int y);
    static void setColor(int colorCode);
    static void hideCursor();
    static void playSound(int freq, int duration);
};

#endif
