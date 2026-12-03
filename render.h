#ifndef RENDER_H
#define RENDER_H

#include "game.h"

/*
 * 繪製頂部狀態 HUD 面板 (樓層、生命、護盾、星星、座標與即時事件)
 */
void renderHUD(const struct GameState *game, int playerMines);

/*
 * 繪製 10x10 地圖 (六層優先級渲染管道)
 */
void renderMap(const struct GameState *game, int playerMines);

#endif /* RENDER_H */
