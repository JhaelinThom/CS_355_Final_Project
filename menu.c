#include <ncurses.h>
#include "game.h"
 

// Draws the main menu with the current coin count.
void drawMainMenu(int coins) {
    clear();
    mvprintw(2, 10, "LUIGI GAME");
    mvprintw(4, 10, "Coins: %d", coins);
    mvprintw(6, 10, "1. Play");
    mvprintw(7, 10, "2. Coin Store");
    mvprintw(8, 10, "3. Quit");
    mvprintw(10, 10, "Select an option:");
    refresh();
}

// Displays the coin store screen with a message indicating that the store is coming soon.
void showCoinStore(void) {
    clear();
    mvprintw(5, 10, "COIN STORE");
    mvprintw(7, 10, "Store coming soon!");
    mvprintw(9, 10, "Press any key to return.");
    refresh();
    getch();
}

// Displays the introductory screen with a message and the current coin count.
void showIntro(int coins) {
    clear();
    printw("ITS a ME MAR- You mean Luigi.\n\n");
    printw("Press any key to start the game!\n\n");
    printw("Coins Held: %d", coins);
    refresh();
    getch();
}
// Displays the win screen with the pole bonus, castle bonus, and total coins.
void showWinScreen(int poleTotal, int coins) {
    clear();
    mvprintw(5, 10, "Congratulations! YOU REACHED THE CASTLE!");
    mvprintw(7, 10, "Pole Bonus: %d coins", poleTotal);
    mvprintw(8, 10, "Castle Bonus: 50 coins");
    mvprintw(10, 10, "Total coins: %d", coins);
    mvprintw(12, 10, "Press any key to return to the main menu.");
    refresh();
    timeout(-1);   // wait for a real key press
    getch();
}

// Displays the pit screen with a game over message and prompts the player to return to the main menu.
void showPitScreen(void) { 
    clear(); 
    mvprintw(5, 10, "You fell into a pit! Game Over.");
    mvprintw(7, 10, "Press any key to return."); 
    refresh(); 
    timeout(-1); 
    getch(); 
    timeout(TICK_MS); 
}