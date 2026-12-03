#ifndef GAME_H
#define GAME_H

#include "map.h"

/*
 * 遊戲全局狀態結構體 (整合玩家數值、關卡進度、四張地圖圖層與事件訊息)
 */
struct GameState {
    /* 玩家座標與冒險數值 */
    int playerX;
    int playerY;
    int playerHP;       /* 生命值 (初始 2 點) */
    int hasShield;      /* 能量護盾 (0: 無, 1: 啟動中) */
    int starCount;      /* 收集到的星星總數 */

    /* 關卡與流程控制 */
    int currentFloor;   /* 目前所在樓層 (1 ~ MAX_FLOORS) */
    int goalX;
    int goalY;
    int isRunning;      /* 主迴圈執行開關 (1: 進行中, 0: 退出) */
    int isGameOver;     /* 失敗旗標 */
    int isGameWon;      /* 全層通關旗標 */

    /* 地圖四層狀態二維陣列 */
    int mineMap[MAP_SIZE][MAP_SIZE];         /* 地雷分布 (1: 地雷) */
    int triggeredMines[MAP_SIZE][MAP_SIZE];  /* 已引爆地雷紀錄 */
    int revealed[MAP_SIZE][MAP_SIZE];        /* 迷霧揭開狀態 (1: 已探索) */
    int chestMap[MAP_SIZE][MAP_SIZE];        /* 寶箱分布 (1: 寶箱) */

    /* 頂部狀態欄事件提示文字 */
    char eventMsg[80];
};

#endif /* GAME_H */
