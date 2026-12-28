#ifndef UI_H
#define UI_H

#define COLOR_DEFAULT 7
#define COLOR_GRAY    8
#define COLOR_GREEN   10
#define COLOR_CYAN    11
#define COLOR_RED     12
#define COLOR_YELLOW  14

void initConsole(void);
void setColor(int colorCode);
void playWinSound(void);
void playLoseSound(void);
void playCardSound(void);

#endif