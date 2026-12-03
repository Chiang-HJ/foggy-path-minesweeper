@echo off
chcp 65001 >nul
cd /d "%~dp0"

where gcc >nul 2>nul
if %errorlevel% neq 0 (
    set "PATH=C:\Users\user\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin;%PATH%"
)

echo [編譯] 正在編譯 Windows 版 my_game.exe ...
gcc -Wall -Wextra -O2 -static main.c map.c render.c utilwin32.c -o my_game.exe
if %errorlevel% neq 0 (
    echo [錯誤] 編譯失敗，請確認已安裝 GCC (MinGW-w64)。
    pause
    exit /b 1
)

cls
my_game.exe
