#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"
#include "stats.h"
#include "ui.h"

#define STATS_FILE "stats.txt"

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // 清空緩衝區多餘字元
    }
}

static int getBetAmount(int currentChips) {
    int bet = 0;
    while (1) {
        printf("目前籌碼：%d，請輸入本局下注金額 (1 ~ %d): ", currentChips, currentChips);
        if (scanf("%d", &bet) != 1) {
            clearInputBuffer();
            setColor(COLOR_RED);
            printf("請輸入有效的整數金額。\n");
            setColor(COLOR_DEFAULT);
            continue;
        }
        clearInputBuffer();

        if (bet >= 1 && bet <= currentChips) {
            return bet;
        }
        setColor(COLOR_RED);
        printf("金額超出範圍，請重新輸入。\n");
        setColor(COLOR_DEFAULT);
    }
}

static void playRound(Card deck[], Stats *s) {
    if (s->chips <= 0) {
        setColor(COLOR_YELLOW);
        printf("籌碼已歸零，系統免費補給 1000 籌碼。\n");
        setColor(COLOR_DEFAULT);
        s->chips = 1000;
    }

    int bet = getBetAmount(s->chips);

    fillDeck(deck);
    shuffle(deck);

    Card playerHand[MAX_HAND];
    Card dealerHand[MAX_HAND];
    int playerCount = 0;
    int dealerCount = 0;
    int topIndex = 0;

    // 初始各發 2 張牌
    playerHand[playerCount++] = deck[topIndex++];
    dealerHand[dealerCount++] = deck[topIndex++];
    playerHand[playerCount++] = deck[topIndex++];
    dealerHand[dealerCount++] = deck[topIndex++];
    playCardSound();

    // 玩家回合
    while (1) {
        int pVal = calcHandValue(playerHand, playerCount);

        printf("\n莊家手牌：");
        printHand(dealerHand, dealerCount, 1);
        printf("你的手牌（%d 點）：", pVal);
        printHand(playerHand, playerCount, 0);

        if (pVal > 21) {
            setColor(COLOR_RED);
            printf("\n爆牌！你輸掉了 %d 籌碼。\n\n", bet);
            setColor(COLOR_DEFAULT);
            playLoseSound();
            recordResult(s, (double)(-bet), -1);
            return;
        }

        if (pVal == 21 || playerCount >= MAX_HAND) {
            break;
        }

        printf("請選擇 [1] 要牌 (Hit)  [2] 停牌 (Stand): ");
        int action = 0;
        if (scanf("%d", &action) != 1) {
            clearInputBuffer();
            setColor(COLOR_RED);
            printf("請輸入 1 或 2。\n");
            setColor(COLOR_DEFAULT);
            continue;
        }
        clearInputBuffer();

        if (action == 1) {
            playerHand[playerCount++] = deck[topIndex++];
            playCardSound();
        } else if (action == 2) {
            break;
        } else {
            setColor(COLOR_RED);
            printf("無效選擇，請輸入 1 或 2。\n");
            setColor(COLOR_DEFAULT);
        }
    }

    // 莊家回合：點數小於 17 必須補牌
    while (calcHandValue(dealerHand, dealerCount) < 17 && dealerCount < MAX_HAND) {
        dealerHand[dealerCount++] = deck[topIndex++];
        playCardSound();
    }

    int pFinal = calcHandValue(playerHand, playerCount);
    int dFinal = calcHandValue(dealerHand, dealerCount);

    printf("\n--- 開牌結算 ---\n");
    printf("莊家手牌（%d 點）：", dFinal);
    printHand(dealerHand, dealerCount, 0);
    printf("你的手牌（%d 點）：", pFinal);
    printHand(playerHand, playerCount, 0);

    if (dFinal > 21 || pFinal > dFinal) {
        setColor(COLOR_GREEN);
        printf("\n你贏了！獲得 %d 籌碼。\n\n", bet);
        setColor(COLOR_DEFAULT);
        playWinSound();
        recordResult(s, (double)bet, 1);
    } else if (pFinal < dFinal) {
        setColor(COLOR_RED);
        printf("\n莊家獲勝，你輸掉了 %d 籌碼。\n\n", bet);
        setColor(COLOR_DEFAULT);
        playLoseSound();
        recordResult(s, (double)(-bet), -1);
    } else {
        setColor(COLOR_YELLOW);
        printf("\n平手（Push），籌碼退回。\n\n");
        setColor(COLOR_DEFAULT);
        recordResult(s, 0.0, 0);
    }
}

int main(void) {
    initConsole();
    srand((unsigned int)time(NULL));

    Card deck[DECK_SIZE];
    Stats stats;
    loadStats(STATS_FILE, &stats);

    setColor(COLOR_CYAN);
    printf("====================================\n");
    printf("      終端機版 21 點撲克牌遊戲      \n");
    printf("====================================\n");
    setColor(COLOR_DEFAULT);

    int choice = 0;
    do {
        printf("[1] 開始新局  [2] 查看戰績統計  [3] 存檔並離開\n");
        printf("請選擇功能：");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            setColor(COLOR_RED);
            printf("請輸入數字 1 ~ 3。\n\n");
            setColor(COLOR_DEFAULT);
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                playRound(deck, &stats);
                saveStats(STATS_FILE, &stats); // 每局結束自動存檔
                break;
            case 2:
                showStats(&stats);
                break;
            case 3:
                saveStats(STATS_FILE, &stats);
                setColor(COLOR_GREEN);
                printf("戰績已儲存至 %s，感謝遊玩！\n", STATS_FILE);
                setColor(COLOR_DEFAULT);
                break;
            default:
                setColor(COLOR_RED);
                printf("無效選項，請輸入 1 ~ 3。\n\n");
                setColor(COLOR_DEFAULT);
                break;
        }
    } while (choice != 3);

    return 0;
}