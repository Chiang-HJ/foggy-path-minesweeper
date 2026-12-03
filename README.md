# 迷霧路徑踩地雷 (Foggy Path Minesweeper)

本儲存庫完整收錄《迷霧路徑踩地雷》的 **C99 原始碼（`.c` / `.h`）** 與 **GitHub Actions 自動編譯部署腳本**：

- 每次推送程式碼（或在 GitHub 網頁端直接編輯 `.c` / `.h` 檔案並 Commit），GitHub Actions 都會自動執行：
  1. 使用 `emcc`（Emscripten）即時將 `main.c`、`map.c`、`render.c`、`utilweb.c` 編譯為 **WebAssembly**，部署到 **GitHub Pages** 供瀏覽器直接遊玩。
  2. 使用 MinGW-w64 GCC 將 `main.c`、`map.c`、`render.c`、`utilwin32.c` 編譯為 Windows 執行檔 `my_game.exe`，並打包成 Workflow Artifact 供下載。

## 線上遊玩

完成 GitHub Pages 設定（`Settings` -> `Pages` -> `Source: GitHub Actions`）並跑完首次 Workflow 後，即可透過以下網址開啟（依您的儲存庫名稱而定）：

- `https://Chiang-HJ.github.io/foggy-path-minesweeper/`

## 專案檔案架構

| 檔案 | 說明 |
| :--- | :--- |
| `game.h` | 定義 `struct GameState` 全局遊戲狀態結構體 |
| `map.h` / `map.c` | 九宮格地雷計算 `countNearbyMines` 與保證有解的隨機路徑生成 `generateMap` |
| `render.h` / `render.c` | 頂部狀態面板 `renderHUD` 與六層優先級渲染 `renderMap` |
| `main.c` | 遊戲核心狀態機，同時支援 Windows 主控台 (`_getch`) 與 WebAssembly 事件呼叫 (`webOnKey` / `webRestart`) |
| `utilwin32.h` | 跨平台終端機顏色常數與介面抽象標頭檔 |
| `utilwin32.c` | Windows Console API 實作 (`SetConsoleTextAttribute`、`SetConsoleCursorPosition`) |
| `utilweb.c` | 瀏覽器 ANSI SGR 跳脫序列實作，將 Win32 色彩旗標轉換為 `\x1b[...m` |
| `web/index.html` | 瀏覽器終端機介面、鍵盤/按鈕控制與 Web Audio 音效 |
| `.github/workflows/deploy.yml` | GitHub Actions 自動編譯 WASM + Windows `.exe` 與部署流程 |
| `run.bat` | Windows 本機一鍵編譯與啟動腳本 |

## 本機編譯與執行（Windows）

直接雙擊 `run.bat`，或於終端機執行：

```bat
gcc -Wall -Wextra -O2 -static main.c map.c render.c utilwin32.c -o my_game.exe
my_game.exe
```

## 本機編譯 WebAssembly（若本機已安裝 Emscripten）

```bash
mkdir -p dist
cp web/index.html dist/index.html
emcc main.c map.c render.c utilweb.c \
  -O2 -Wall -Wextra \
  -s EXIT_RUNTIME=0 \
  -s EXPORTED_FUNCTIONS='["_main","_webOnKey","_webRestart"]' \
  -s EXPORTED_RUNTIME_METHODS='["ccall"]' \
  -o dist/game.js
```
