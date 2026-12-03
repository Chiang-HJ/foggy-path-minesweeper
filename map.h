#ifndef MAP_H
#define MAP_H

/* 地圖與遊戲常數定義 */
#define MAP_SIZE 10     /* 地圖大小：10x10 */
#define MINE_COUNT 8    /* 預設地雷數量 */
#define CHEST_COUNT 2   /* 每層寶箱總數 */
#define MAX_FLOORS 3    /* 地牢總層數：共 3 層 */

/*
 * 計算指定座標 (r, c) 周圍 3x3 九宮格內的地雷數量
 * 參數：
 *   r: 目標列 (Row, Y 軸)
 *   c: 目標行 (Col, X 軸)
 *   mineMap: 10x10 地雷陣列 (1: 地雷, 0: 安全)
 * 回傳值：周圍 8 格的地雷總數
 */
int countNearbyMines(int r, int c, const int mineMap[MAP_SIZE][MAP_SIZE]);

/*
 * 保證有解的隨機地圖與寶箱生成演算法
 * 參數：
 *   mineMap: 10x10 地雷陣列
 *   chestMap: 10x10 寶箱陣列
 *   mineCount: 要埋設的地雷總數
 *   chestCount: 要放置的寶箱總數
 */
void generateMap(int mineMap[MAP_SIZE][MAP_SIZE], int chestMap[MAP_SIZE][MAP_SIZE], int mineCount, int chestCount);

#endif /* MAP_H */
