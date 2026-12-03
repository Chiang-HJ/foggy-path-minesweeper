#include "utilwin32.h"

void gotoxy(int x, int y) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = (SHORT)(x > 0 ? x - 1 : 0);
    pos.Y = (SHORT)(y > 0 ? y - 1 : 0);
    SetConsoleCursorPosition(hOut, pos);
}

void clrscr(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    DWORD cellCount;
    COORD homeCoords = { 0, 0 };

    if (hOut == INVALID_HANDLE_VALUE) return;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

    cellCount = (DWORD)csbi.dwSize.X * (DWORD)csbi.dwSize.Y;
    if (!FillConsoleOutputCharacterA(hOut, ' ', cellCount, homeCoords, &count)) return;
    if (!FillConsoleOutputAttribute(hOut, csbi.wAttributes, cellCount, homeCoords, &count)) return;
    SetConsoleCursorPosition(hOut, homeCoords);
}

void delay(int milliSecond) {
    if (milliSecond > 0) {
        Sleep((DWORD)milliSecond);
    }
}

WORD setTextColor(WORD color) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    WORD oldAttr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        oldAttr = csbi.wAttributes;
    }
    if (color == 0) {
        color = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    }
    SetConsoleTextAttribute(hOut, color);
    return oldAttr;
}

void hideCursor(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    if (GetConsoleCursorInfo(hOut, &cursorInfo)) {
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    }
}

void enableMouseInput(void) {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hIn, &mode)) {
        mode |= ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
        mode &= ~ENABLE_QUICK_EDIT_MODE;
        SetConsoleMode(hIn, mode);
    }
}
