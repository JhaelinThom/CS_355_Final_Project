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