#include <stdio.h>
#include "game.h"

int loadCoins(void) {
    FILE *file = fopen("coins.txt", "r");
    int coins = 0;
    if (file != NULL) {
        if (fscanf(file, "%d", &coins) != 1) {
            coins = 0;
        }
        fclose(file);
    }
    return coins;
}

void saveCoins(int coins) {
    FILE *file = fopen("coins.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d", coins);
        fclose(file);
    }
}

void loadShop(bool *marioUnlocked, bool *marioSelected,
              bool *permanentStarPurchased, bool *permanentStarEnabled) {
    FILE *file = fopen("shop.txt", "r");
    int unlocked = 0, selected = 0, purchased = 0, enabled = 0;

    if (file != NULL) {
        if (fscanf(file, "%d %d %d %d", &unlocked, &selected, &purchased, &enabled) != 4) {
            unlocked = selected = purchased = enabled = 0;
        }
        fclose(file);

        *marioUnlocked = unlocked;
        *marioSelected = selected;
        *permanentStarPurchased = purchased;
        *permanentStarEnabled = enabled;
    }
}

void saveShop(bool marioUnlocked, bool marioSelected,
              bool permanentStarPurchased, bool permanentStarEnabled) {
    FILE *file = fopen("shop.txt", "w");

    if (file != NULL) {
        fprintf(file, "%d %d %d %d", marioUnlocked, marioSelected,
                permanentStarPurchased, permanentStarEnabled);
        fclose(file);
    }
}