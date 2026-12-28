#include <windows.h>
#include "ui.h"

void initConsole(void) {
    // 設定 Windows 終端機輸出入為 UTF-8，避免中文亂碼
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

void setColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (WORD)colorCode);
}

void playWinSound(void) {
    Beep(523, 120); // Do
    Beep(659, 120); // Mi
    Beep(784, 220); // Sol
}

void playLoseSound(void) {
    Beep(350, 180);
    Beep(260, 280);
}

void playCardSound(void) {
    Beep(880, 50);
}