#include <stdio.h>
#include "game.h"

// Loads the number of coins from a file named "coins.txt". If the file does not exist or cannot be read, it returns 0.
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

//  Saves the number of coins to a file named "coins.txt". If the file cannot be opened for writing, it does nothing.
void saveCoins(int coins) {
    FILE *file = fopen("coins.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d", coins);
        fclose(file);
    }
}

// Loads the shop state from shop.txt, which can be edited by the user.  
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
// Saves the shop state to shop.txt, which can be edited by the user.
void saveShop(bool marioUnlocked, bool marioSelected,
              bool permanentStarPurchased, bool permanentStarEnabled) {
    FILE *file = fopen("shop.txt", "w");

    if (file != NULL) {
        fprintf(file, "%d %d %d %d", marioUnlocked, marioSelected,
                permanentStarPurchased, permanentStarEnabled);
        fclose(file);
    }
}