#ifndef DECK_H
#define DECK_H

#define DECK_SIZE 52
#define MAX_HAND  12

typedef struct {
    const char *face;
    const char *suit;
    int value;
} Card;

void fillDeck(Card * const wDeck);
void shuffle(Card * const wDeck);
int calcHandValue(const Card hand[], int count);
void printHand(const Card hand[], int count, int hideFirst);

#endif