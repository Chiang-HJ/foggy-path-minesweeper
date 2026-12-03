#include <stdio.h>
#ifndef __EMSCRIPTEN__
#include <windows.h>
#endif
#include "render.h"
#include "utilwin32.h"

/*
 * 繪製頂部狀態 HUD 面板
 */
void renderHUD(const struct GameState *game, int playerMines) {
    /* 標題橫幅 */
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("====================================================\n");
    printf("           【迷霧路徑踩地雷 - 第 %d/%d 層】           \n",
           game->currentFloor, MAX_FLOORS);
    printf("====================================================\n");

    /* 顯示生命值 */
    printf("生命: ");
    if (game->playerHP >= 2) {
        setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        printf("[♥ ♥] ");
    } else if (game->playerHP == 1) {
        setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        printf("[♥ ] ");
    } else {
        setTextColor(FOREGROUND_RED);
        printf("[X] ");
    }

    /* 顯示護盾 */
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("| 護盾: ");
    if (game->hasShield == 1) {
        setTextColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        printf("[啟動中] ");
    } else {
        setTextColor(FOREGROUND_INTENSITY);
        printf("[無]     ");
    }

    /* 顯示星星 */
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("| 星星: ");
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("[%d 顆]\n", game->starCount);

    /* 座標與雷達偵測 */
    setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("座標: (%d, %d) | 腳下偵測: [%d 顆地雷] ➔ 目標: (%d, %d)\n",
           game->playerX, game->playerY, playerMines, game->goalX, game->goalY);

    /* 即時事件動態訊息 */
    setTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("事件: %-45s\n\n", game->eventMsg);
}

/*
 * 繪製 10x10 地圖 (六層優先級渲染管道)
 */
void renderMap(const struct GameState *game, int playerMines) {
    for (int row = 0; row < MAP_SIZE; row++) {
        for (int col = 0; col < MAP_SIZE; col++) {
            if (row == game->playerY && col == game->playerX) {
                /* 優先級 1：玩家位置 (亮黃色直接顯示該格內容) */
                setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                if (row == game->goalY && col == game->goalX) {
                    putchar('G');
                } else if (game->triggeredMines[row][col] == 1) {
                    /* 玩家正踩在剛引爆的地雷上 */
                    setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
                    putchar('*');
                } else if (playerMines > 0) {
                    putchar('0' + playerMines);
                } else {
                    putchar('.');
                }
            } else if (row == game->goalY && col == game->goalX) {
                /* 優先級 2：終點位置 (亮綠色 G) */
                setTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                putchar('G');
            } else if (game->isGameOver == 1 && game->mineMap[row][col] == 1) {
                /* 優先級 3A：踩雷陣亡時，全圖所有地雷強制現形為亮紅色 * */
                setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
                putchar('*');
            } else if (game->triggeredMines[row][col] == 1) {
                /* 優先級 3B：遊戲中已踩中引爆的地雷，永久顯現為亮紅色 * */
                setTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
                putchar('*');
            } else if (game->chestMap[row][col] == 1) {
                /* 優先級 4：寶箱！在迷霧中散發金光，讓玩家看得到目標去探索 */
                setTextColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                putchar('B');
            } else if (game->revealed[row][col] == 0) {
                /* 優先級 5：未探索迷霧 (深灰色 #) */
                setTextColor(FOREGROUND_INTENSITY);
                putchar('#');
            } else {
                /* 優先級 6：已揭開的安全地面或數字線索 */
                int minesAround = countNearbyMines(row, col, game->mineMap);
                if (minesAround > 0) {
                    setTextColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                    putchar('0' + minesAround);
                } else {
                    setTextColor(FOREGROUND_BLUE | FOREGROUND_GREEN);
                    putchar('.');
                }
            }
            putchar(' ');
        }
        putchar('\n');
    }
}
