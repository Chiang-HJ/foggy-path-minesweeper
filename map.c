#include <stdlib.h>
#include "map.h"

/*
 * 計算指定座標 (r, c) 周圍 3x3 九宮格內的地雷數量
 */
int countNearbyMines(int r, int c, const int mineMap[MAP_SIZE][MAP_SIZE]) {
    int count = 0;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue; /* 排除自己中心點 */
            }

            int nr = r + dr;
            int nc = c + dc;

            /* 邊界檢查：確保鄰居座標在合法區間 0~9 內 */
            if (nr >= 0 && nr < MAP_SIZE && nc >= 0 && nc < MAP_SIZE) {
                if (mineMap[nr][nc] == 1) {
                    count++;
                }
            }
        }
    }

    return count;
}

/*
 * 保證有解的隨機地圖與寶箱生成演算法
 */
void generateMap(int mineMap[MAP_SIZE][MAP_SIZE], int chestMap[MAP_SIZE][MAP_SIZE], int mineCount, int chestCount) {
    int safePath[MAP_SIZE][MAP_SIZE] = {0};

    /* 1. 清空地雷與寶箱陣列 */
    for (int r = 0; r < MAP_SIZE; r++) {
        for (int c = 0; c < MAP_SIZE; c++) {
            mineMap[r][c] = 0;
            chestMap[r][c] = 0;
        }
    }

    /* 2. 隨機漫步 (Random Walk) 鋪設一條通往終點的安全路徑 */
    int curR = 0;
    int curC = 0;
    safePath[curR][curC] = 1; /* 起點標記為安全 */

    while (curR < MAP_SIZE - 1 || curC < MAP_SIZE - 1) {
        if (curR == MAP_SIZE - 1) {
            curC++; /* 已到底部邊界，只能往右移動 */
        } else if (curC == MAP_SIZE - 1) {
            curR++; /* 已到右側邊界，只能往下移動 */
        } else {
            /* 隨機決定往右走還是往下走 (50% 機率) */
            if (rand() % 2 == 0) {
                curR++;
            } else {
                curC++;
            }
        }
        safePath[curR][curC] = 1; /* 沿途所有格子獲得安全保護，絕不放雷 */
    }

    /* 3. 在非安全路徑區域隨機埋設地雷 */
    int placedMines = 0;
    while (placedMines < mineCount) {
        int r = rand() % MAP_SIZE;
        int c = rand() % MAP_SIZE;

        /* 條件：不是安全路徑、不是起點終點、且該格尚未埋雷 */
        if (safePath[r][c] == 0 && mineMap[r][c] == 0) {
            mineMap[r][c] = 1;
            placedMines++;
        }
    }

    /* 4. 在無雷空地上隨機散落寶箱 */
    int placedChests = 0;
    while (placedChests < chestCount) {
        int r = rand() % MAP_SIZE;
        int c = rand() % MAP_SIZE;

        /* 條件：不能有地雷、不能在起點終點、且該處尚未放置寶箱 */
        if (mineMap[r][c] == 0 && (r != 0 || c != 0) && (r != MAP_SIZE - 1 || c != MAP_SIZE - 1) && chestMap[r][c] == 0) {
            chestMap[r][c] = 1;
            placedChests++;
        }
    }
}
