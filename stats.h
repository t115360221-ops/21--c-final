#ifndef STATS_H
#define STATS_H

#define MAX_HISTORY 20

typedef struct {
    int wins;
    int losses;
    int draws;
    int chips;
    int historyCount;
    double profits[MAX_HISTORY]; // 記錄最近 20 場盈虧，用來計算標準差
} Stats;

void loadStats(const char *filename, Stats *s);
void saveStats(const char *filename, const Stats *s);
void recordResult(Stats *s, double profit, int outcome);
double calcStdDev(const double profits[], int n);
void showStats(const Stats *s);

#endif