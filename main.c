#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#include <conio.h>
#include <io.h>
#include <windows.h>
#endif

#include "game.h"
#include "map.h"
#include "render.h"
#include "utilwin32.h"

static void playBeep(int freq, int durationMs) {
#ifdef __EMSCRIPTEN__
    EM_ASM({
        if (typeof window !== 'undefined' && typeof window.playTone === 'function') {
            window.playTone($0, $1);
        }
    }, freq, durationMs);
#else
    Beep((DWORD)freq, (DWORD)durationMs);
#endif
}

/* 依層數計算該層地雷數量 (第 1 層 6 顆、第 2 層 9 顆、第 3 層 12 顆) */
static int getMinesForFloor(int floor) {
    return 3 + floor * 3;
}

/* 初始化單層地圖與迷霧狀態 */
static void setupFloorMap(struct GameState *game) {
    memset(game->revealed, 0, sizeof(game->revealed));
    memset(game->triggeredMines, 0, sizeof(game->triggeredMines));
    game->revealed[0][0] = 1;
    generateMap(game->mineMap, game->chestMap,
                getMinesForFloor(game->currentFloor), CHEST_COUNT);
}

/* 初始化全新一局遊戲狀態 */
static void initGame(struct GameState *game) {
    memset(game, 0, sizeof(*game));
    game->playerHP = 2;
    game->currentFloor = 1;
    game->goalX = MAP_SIZE - 1;
    game->goalY = MAP_SIZE - 1;
    game->isRunning = 1;
    snprintf(game->eventMsg, sizeof(game->eventMsg),
             "探索第 1 層中... 祝你好運！");
    setupFloorMap(game);
}

/* 繪製當前完整遊戲畫面 */
static void drawFrame(const struct GameState *game) {
    gotoxy(1, 1);

    int playerMines = countNearbyMines(game->playerY, game->playerX, game->mineMap);

    renderHUD(game, playerMines);
    renderMap(game, playerMines);

    if (game->isGameOver == 1) {
        setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        printf("\n💥 遊戲結束！你踩爆了地雷，生命值已歸零。\n");
        printf(">> 請按 [R] 鍵重新挑戰，或按 [Q] 鍵退出遊戲...\n");
    } else if (game->isGameWon == 1) {
        setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        printf("\n🎉 恭喜通關！你征服了全部 %d 層地牢！收集了 %d 顆幸運星！\n",
               MAX_FLOORS, game->starCount);
        printf(">> 請按 [R] 鍵再玩一局，或按 [Q] 鍵退出遊戲...\n");
    } else {
        setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        printf("\n>> [W/A/S/D] 移動，[B] 寶箱，[R] 重新開始，[Q] 退出遊戲\n");
    }

    fflush(stdout);
}

/*
 * 處理單一按鍵輸入
 * 回傳值：
 *   0: 無須重繪 (無效按鍵或撞牆)
 *   1: 狀態已更新 (須重繪畫面)
 *   2: 玩家選擇退出遊戲
 */
static int processKey(struct GameState *game, char key) {
    if (game->isGameOver == 1 || game->isGameWon == 1) {
        if (key == 'q' || key == 'Q') {
            game->isRunning = 0;
            return 2;
        }
        if (key == 'r' || key == 'R') {
            initGame(game);
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "遊戲已重新開始！目前第 1 層。");
            clrscr();
            return 1;
        }
        return 0;
    }

    if (key == 'q' || key == 'Q') {
        game->isRunning = 0;
        return 2;
    }
    if (key == 'r' || key == 'R') {
        initGame(game);
        snprintf(game->eventMsg, sizeof(game->eventMsg),
                 "遊戲已重新開始！目前第 1 層。");
        clrscr();
        return 1;
    }

    int nextX = game->playerX;
    int nextY = game->playerY;
    if (key == 'w' || key == 'W') nextY--;
    else if (key == 's' || key == 'S') nextY++;
    else if (key == 'a' || key == 'A') nextX--;
    else if (key == 'd' || key == 'D') nextX++;
    else return 0;

    if ((nextX == game->playerX && nextY == game->playerY) ||
        nextX < 0 || nextX >= MAP_SIZE ||
        nextY < 0 || nextY >= MAP_SIZE) {
        return 0;
    }

    game->playerX = nextX;
    game->playerY = nextY;
    game->revealed[nextY][nextX] = 1;

    if (game->chestMap[nextY][nextX] == 1) {
        game->chestMap[nextY][nextX] = 0;
        playBeep(784, 80);
        playBeep(1046, 140);

        int loot = rand() % 3;
        if (loot == 0) {
            if (game->hasShield == 0) {
                game->hasShield = 1;
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "🎁 打開寶箱！獲得【能量護盾】！");
            } else {
                game->starCount++;
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "🎁 護盾已有！改獲【幸運星 +1】");
            }
        } else if (loot == 1) {
            if (game->playerHP < 2) {
                game->playerHP++;
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "🎁 打開寶箱！回復 1 點生命值！");
            } else {
                game->starCount++;
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "🎁 生命已滿！改獲【幸運星 +1】");
            }
        } else {
            game->starCount++;
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "🎁 打開寶箱！幸運星 +1 (共%d顆)",
                     game->starCount);
        }
    } else if (game->mineMap[nextY][nextX] == 1) {
        game->triggeredMines[nextY][nextX] = 1;
        playBeep(220, 220);

        if (game->hasShield == 1) {
            game->hasShield = 0;
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "🛡️ 護盾抵銷了地雷傷害！");
        } else {
            game->playerHP--;
            if (game->playerHP <= 0) {
                game->playerHP = 0;
                game->isGameOver = 1;
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "💥 踩爆致命地雷！生命值歸零！");
            } else {
                snprintf(game->eventMsg, sizeof(game->eventMsg),
                         "💥 踩到地雷！生命 -1 (剩%d點)",
                         game->playerHP);
            }
        }
    } else if (nextX == game->goalX && nextY == game->goalY) {
        if (game->currentFloor < MAX_FLOORS) {
            playBeep(587, 90);
            playBeep(784, 140);
            game->currentFloor++;
            game->playerX = 0;
            game->playerY = 0;
            setupFloorMap(game);
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "✨ 進入第 %d 層！(地雷 %d 顆)",
                     game->currentFloor,
                     getMinesForFloor(game->currentFloor));
            clrscr();
        } else {
            playBeep(523, 100);
            playBeep(659, 100);
            playBeep(784, 160);
            game->isGameWon = 1;
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "🏆 全破 %d 層地牢！收集 %d 顆星！",
                     MAX_FLOORS, game->starCount);
        }
    } else {
        int nearby = countNearbyMines(nextY, nextX, game->mineMap);
        if (nearby > 0) {
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "⚠️ 周圍偵測到 %d 顆地雷！", nearby);
        } else {
            snprintf(game->eventMsg, sizeof(game->eventMsg),
                     "安全前進，附近無地雷。");
        }
    }

    return 1;
}

#ifdef __EMSCRIPTEN__

static struct GameState g_webGame;

EMSCRIPTEN_KEEPALIVE
void webRestart(void) {
    initGame(&g_webGame);
    snprintf(g_webGame.eventMsg, sizeof(g_webGame.eventMsg),
             "遊戲已重新開始！目前第 1 層。");
    clrscr();
    drawFrame(&g_webGame);
}

EMSCRIPTEN_KEEPALIVE
void webOnKey(int keyCode) {
    char ch = (char)keyCode;
    if (!g_webGame.isRunning) {
        if (ch == 'r' || ch == 'R') {
            webRestart();
        }
        return;
    }

    int action = processKey(&g_webGame, ch);
    if (action == 1) {
        drawFrame(&g_webGame);
    } else if (action == 2) {
        clrscr();
        setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        printf("遊戲結束，感謝遊玩！\n");
        setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        printf("\n>> 按 [R] 或點擊上方「重新開始」即可再玩一局。\n");
        fflush(stdout);
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    initGame(&g_webGame);
    clrscr();
    drawFrame(&g_webGame);
    return 0;
}

#else

static int readNextKey(void) {
    if (!_isatty(_fileno(stdin))) {
        int c;
        do {
            c = getchar();
        } while (c == '\r' || c == '\n');
        return (c == EOF) ? 'q' : c;
    }

    int raw = _getch();
    if (raw == 0 || raw == 0xE0) {
        int scan = _getch();
        switch (scan) {
            case 72: return 'w';
            case 80: return 's';
            case 75: return 'a';
            case 77: return 'd';
            default: return 0;
        }
    }
    return raw;
}

int main(void) {
    SetConsoleOutputCP(65001);
    hideCursor();
    srand((unsigned int)time(NULL));

    struct GameState game = {0};
    initGame(&game);
    clrscr();
    drawFrame(&game);

    while (game.isRunning) {
        int key = readNextKey();
        int action = processKey(&game, (char)key);
        if (action == 1) {
            drawFrame(&game);
        } else if (action == 2) {
            break;
        }
    }

    clrscr();
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("遊戲結束，感謝遊玩！\n");
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    return 0;
}

#endif
