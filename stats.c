#include <stdio.h>
#include <math.h>
#include "stats.h"
#include "ui.h"

void loadStats(const char *filename, Stats *s) {
    // 找不到存檔時的預設初始值
    s->wins = 0;
    s->losses = 0;
    s->draws = 0;
    s->chips = 1000;
    s->historyCount = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return;
    }

    if (fscanf(fp, "%d %d %d %d %d",
               &s->wins, &s->losses, &s->draws, &s->chips, &s->historyCount) == 5) {
        if (s->historyCount < 0) s->historyCount = 0;
        if (s->historyCount > MAX_HISTORY) s->historyCount = MAX_HISTORY;

        for (int i = 0; i < s->historyCount; i++) {
            if (fscanf(fp, "%lf", &s->profits[i]) != 1) {
                s->historyCount = i;
                break;
            }
        }
    } else {
        // 檔案內容異常時重設為預設值
        s->wins = 0;
        s->losses = 0;
        s->draws = 0;
        s->chips = 1000;
        s->historyCount = 0;
    }

    if (s->chips <= 0) {
        s->chips = 1000;
    }
    fclose(fp);
}

void saveStats(const char *filename, const Stats *s) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        setColor(COLOR_RED);
        printf("存檔失敗：無法寫入 %s\n", filename);
        setColor(COLOR_DEFAULT);
        return;
    }

    fprintf(fp, "%d %d %d %d %d\n",
            s->wins, s->losses, s->draws, s->chips, s->historyCount);
    for (int i = 0; i < s->historyCount; i++) {
        fprintf(fp, "%.2f ", s->profits[i]);
    }
    fprintf(fp, "\n");
    fclose(fp);
}

// outcome: 1 = 勝, -1 = 敗, 0 = 平手
void recordResult(Stats *s, double profit, int outcome) {
    if (outcome == 1) {
        s->wins++;
    } else if (outcome == -1) {
        s->losses++;
    } else {
        s->draws++;
    }

    s->chips += (int)profit;

    if (s->historyCount < MAX_HISTORY) {
        s->profits[s->historyCount++] = profit;
    } else {
        for (int i = 1; i < MAX_HISTORY; i++) {
            s->profits[i - 1] = s->profits[i];
        }
        s->profits[MAX_HISTORY - 1] = profit;
    }
}

// 使用 <math.h> 的 pow() 與 sqrt() 計算盈虧標準差
double calcStdDev(const double profits[], int n) {
    if (n <= 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += profits[i];
    }
    double mean = sum / n;

    double var = 0.0;
    for (int i = 0; i < n; i++) {
        var += pow(profits[i] - mean, 2);
    }
    return sqrt(var / n);
}

void showStats(const Stats *s) {
    int totalGames = s->wins + s->losses + s->draws;
    double winRate = (totalGames > 0) ? (100.0 * s->wins / totalGames) : 0.0;
    double stdDev = calcStdDev(s->profits, s->historyCount);

    setColor(COLOR_CYAN);
    printf("\n========== 歷史戰績與統計 ==========\n");
    setColor(COLOR_DEFAULT);
    printf("目前籌碼：%d\n", s->chips);
    printf("總場數  ：%d（%d 勝 / %d 敗 / %d 平手）\n",
           totalGames, s->wins, s->losses, s->draws);
    printf("勝率    ：%.1f%%\n", winRate);
    printf("近 %2d 場盈虧波動標準差：%.2f\n", s->historyCount, stdDev);
    setColor(COLOR_CYAN);
    printf("====================================\n\n");
    setColor(COLOR_DEFAULT);
}