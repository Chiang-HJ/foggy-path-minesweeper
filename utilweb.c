#include <stdio.h>
#include "utilwin32.h"

static WORD g_currentColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

void gotoxy(int x, int y) {
    if (x == 1 && y == 1) {
        printf("\x1b[H\n");
    } else {
        printf("\x1b[%d;%dH\n", y, x);
    }
}

void clrscr(void) {
    printf("\x1b[2J\n");
    fflush(stdout);
}

void delay(int milliSecond) {
    (void)milliSecond;
}

WORD setTextColor(WORD color) {
    static const int ansiMap[8] = { 30, 34, 32, 36, 31, 35, 33, 37 };
    WORD oldColor = g_currentColor;
    int sgrCode;

    if (color == 0) {
        sgrCode = 97;
        g_currentColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    } else {
        sgrCode = ansiMap[color & 0x07] + ((color & FOREGROUND_INTENSITY) ? 60 : 0);
        g_currentColor = color;
    }

    printf("\x1b[%dm", sgrCode);
    return oldColor;
}

void hideCursor(void) {
    /* 瀏覽器終端機無須操作系統游標 */
}

void enableMouseInput(void) {
    /* 瀏覽器端由網頁按鈕與鍵盤事件驅動 */
}
