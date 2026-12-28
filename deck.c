#include <stdio.h>
#include <stdlib.h>
#include "deck.h"
#include "ui.h"

static const char *FACES[13] = {
    "Ace", "2", "3", "4", "5", "6", "7",
    "8", "9", "10", "Jack", "Queen", "King"
};

static const char *SUITS[4] = {
    "Hearts", "Diamonds", "Clubs", "Spades"
};

// 填入 52 張牌與對應的 21 點數值
void fillDeck(Card * const wDeck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int rank = i % 13; // 0=Ace, 1=2, ..., 9=10, 10=J, 11=Q, 12=K
        wDeck[i].face = FACES[rank];
        wDeck[i].suit = SUITS[i / 13];

        if (rank == 0) {
            wDeck[i].value = 11;       // Ace 預設算 11 點
        } else if (rank >= 9) {
            wDeck[i].value = 10;       // 10, J, Q, K 都算 10 點
        } else {
            wDeck[i].value = rank + 1;
        }
    }
}

// 交換洗牌法：固定執行 52 次，零重複、免重抽
void shuffle(Card * const wDeck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = wDeck[i];
        wDeck[i] = wDeck[j];
        wDeck[j] = temp;
    }
}

// 計算手牌點數：若爆牌且手上有 Ace，自動將 Ace 從 11 降為 1
int calcHandValue(const Card hand[], int count) {
    int total = 0;
    int aceCount = 0;

    for (int i = 0; i < count; i++) {
        total += hand[i].value;
        if (hand[i].value == 11) {
            aceCount++;
        }
    }

    while (total > 21 && aceCount > 0) {
        total -= 10;
        aceCount--;
    }
    return total;
}

// 印出手牌（hideFirst = 1 時隱藏莊家第一張暗牌）
void printHand(const Card hand[], int count, int hideFirst) {
    for (int i = 0; i < count; i++) {
        if (i == 0 && hideFirst) {
            setColor(COLOR_GRAY);
            printf("[Hidden Card]  ");
            setColor(COLOR_DEFAULT);
        } else {
            if (hand[i].suit[0] == 'H' || hand[i].suit[0] == 'D') {
                setColor(COLOR_RED);
            } else {
                setColor(COLOR_DEFAULT);
            }
            printf("[%s of %s]  ", hand[i].face, hand[i].suit);
            setColor(COLOR_DEFAULT);
        }
    }
    printf("\n");
}