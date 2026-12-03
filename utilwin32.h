#ifndef UTILWIN32_H
#define UTILWIN32_H

#ifndef __EMSCRIPTEN__
#include <windows.h>
#else
typedef unsigned short WORD;
#define FOREGROUND_BLUE      0x0001
#define FOREGROUND_GREEN     0x0002
#define FOREGROUND_RED       0x0004
#define FOREGROUND_INTENSITY 0x0008
#endif

void gotoxy(int x, int y);
void clrscr(void);
void delay(int milliSecond);
WORD setTextColor(WORD color);
void hideCursor(void);
void enableMouseInput(void);

#endif
