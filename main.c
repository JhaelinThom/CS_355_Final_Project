/*
* CS 355 Final Project
* Luigi Game - Version 1
* Made by Jhaelin Thomas and Tim Gairing
* Main Functions: Manual movement, jumping, obstacles, stars, invincibility and castle ending
*/
#define _POSIX_C_SOURCE 199309L
#include <ncurses.h>
#include <stdio.h> 
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
// Defines the pits in the level
#define MAX_PITS 3

typedef struct {
    int start;
    int end;
} Pit;

Pit pits[MAX_PITS] = {
    {30, 33},
    {50, 53},
    {75, 78}
};
// Function: Gets current time in milliseconds.
long long getTimeMs() {
    struct timespec ts; // Stores current time
    clock_gettime(CLOCK_MONOTONIC, &ts);    // Gets elapsed time
    return(long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000; // Converts time to milliseconds
}
// Function: Loads the saved coin total from a file.
int loadCoins() {
    FILE *file = fopen("coins.txt", "r"); // Opens the coin file for reading
    int coins = 0; // Sets the default coin total to zero
    if (file != NULL) { // Checks whether the file exists
        fscanf(file, "%d", &coins); // Reads the saved coin total
        fclose(file); // Closes the file
    }
    return coins; // Returns the saved coin total
}
// Function: Saves the current coin total to a file.
void saveCoins(int coins) {
    FILE *file = fopen("coins.txt", "w"); // Opens the coin file for writing
    if (file != NULL) { // Checks whether the file opened successfully
        fprintf(file, "%d", coins); // Writes the current coin total
        fclose(file); // Closes the file
    }
}
// Function: Loads saved shop purchases and character selection.
void loadShop(bool *marioUnlocked, bool *marioSelected,
              bool *permanentStarPurchased, bool *permanentStarEnabled) {
    FILE *file = fopen("shop.txt", "r");
    int unlocked = 0, selected = 0, purchased = 0, enabled = 0;
    if (file != NULL) {
        fscanf(file, "%d %d %d %d", &unlocked, &selected, &purchased, &enabled);
        fclose(file);
        *marioUnlocked = unlocked;
        *marioSelected = selected;
        *permanentStarPurchased = purchased;
        *permanentStarEnabled = enabled;
    }
}
// Function: Saves shop purchases and character selection.
void saveShop(bool marioUnlocked, bool marioSelected,
              bool permanentStarPurchased, bool permanentStarEnabled) {
    FILE *file = fopen("shop.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d %d %d %d", marioUnlocked, marioSelected,
                permanentStarPurchased, permanentStarEnabled);
        fclose(file);
    }
}
// Function: Checks whether the player is standing over a pit.
bool isPit(int x) {
    for (int i = 0; i < MAX_PITS; i++) {
        if (x >= pits[i].start && x <= pits[i].end) {
            return true;
        }
    }
    return false;
}
// Main Function: Starts Game and Handles Movement
int main() { 
    int luigiX = 10;    // Stores Horizontal position
    int luigiY = 5;      // Stores Vertical Position
    int groundY = 5;    // Stores Ground Position
    int key;         // Stores Keyboard Input
    int menuChoice; // Stores the main menu selection
    int shopChoice;
    int maxY, maxX;  // Stores Terminal height and width
    int boxX = 20;   // Stores the reward box horizontal position
    int boxY = 4;    // Stores the reward box vertical position
    int coins = loadCoins();   // Loads the player's saved coin total
    bool boxOpened = false; // Tracks whether the reward box has been opened
    bool starPower = false; // Tracks whether Luigi received star power
    bool marioUnlocked = false;
    bool marioSelected = false;
    bool permanentStarPurchased = false;
    bool permanentStarEnabled = false;
    bool jumping = false;   // Tracks whether Luigi is jumping
    bool leaveShop = false;
    long long starStart = 0; // Stores when star power began
    long long jumpStart = 0;  // Stores when Luigi began jumping
    long long currentTime;  // Stores current time

    loadShop(&marioUnlocked, &marioSelected,
             &permanentStarPurchased, &permanentStarEnabled);

    srand(time(NULL)); // Seeds the random number generator

    initscr();        // Initializes the ncurses screen
    noecho();        // Prevents typed keys from appearing on the screen
    keypad(stdscr, TRUE); // Enables special keyboard keys such as arrow keys
    timeout(100);    // Waits briefly for keyboard input

    while (1) {     // Main Menu
        clear();    // Clears the screen

        mvprintw(2, 10, "LUIGI GAME");    // Displays game title
        mvprintw(4, 10, "Coins: %d", coins);    // Displays saved coins
        mvprintw(6, 10, "1. Play");    // Play option
        mvprintw(7, 10, "2. Coin Store");    // Coin Store option
        mvprintw(8, 10, "3. Quit");    // Quit option
        mvprintw(10, 10, "Select an option:");    // Prompts user
        refresh();    // Updates screen
        menuChoice = getch();    // Gets menu selection

        if (menuChoice == '3') {
            break;  // Quit the game
        }
        // Coin Store
        if (menuChoice == '2') {
            leaveShop = false;
            while (leaveShop == false) {
                clear();
                mvprintw(2, 10, "COIN STORE");
                mvprintw(4, 10, "Coins: %d", coins);
                // Displays Mario's purchase or selection option
                if (marioUnlocked) {
                    mvprintw(6, 10, "1. Switch Character (%s)",
                             marioSelected ? "Luigi" : "Mario");
                }
                else {
                    mvprintw(6, 10, "1. Unlock Mario - 100 Coins");
                }
                // Displays Star Power purchase or toggle option
                if (permanentStarPurchased) {
                    mvprintw(8, 10, "2. Permanent Star Power: %s",
                             permanentStarEnabled ? "ON" : "OFF");
                }
                else {
                    mvprintw(8, 10, "2. Permanent Star Power - 1000 Coins");
                }

                mvprintw(10, 10, "Current Character: %s",
                         marioSelected ? "Mario" : "Luigi");
                mvprintw(12, 10, "Q. Return to Main Menu");
                mvprintw(14, 10, "Select an option:");
                refresh();
                shopChoice = getch();
                // Mario purchase or character switching
                if (shopChoice == '1') {
                    if (marioUnlocked) {
                        marioSelected = !marioSelected;
                        saveShop(marioUnlocked, marioSelected,
                                 permanentStarPurchased, permanentStarEnabled);
                        mvprintw(16, 10, "Character switched!");
                        refresh();
                        getch();
                    }
                    else if (coins >= 100) {
                        coins -= 100;
                        marioUnlocked = true;
                        marioSelected = true;
                        saveCoins(coins);
                        saveShop(marioUnlocked, marioSelected,
                                 permanentStarPurchased, permanentStarEnabled);
                        mvprintw(16, 10, "Mario unlocked!");
                        refresh();
                        getch();
                    }
                    else {
                        clear();
                        mvprintw(2, 10, "COIN STORE");
                        mvprintw(4, 10, "Coins: %d", coins);
                        mvprintw(8, 10, "NOT ENOUGH COINS!");
                        mvprintw(10, 10, "You need 100 coins.");
                        mvprintw(12, 10, "Press any key to continue...");
                        refresh();
                        getch();
                    }
                }
                // Permanent Star Power purchase or toggle
                if (shopChoice == '2') {
                    if (permanentStarPurchased) {
                        permanentStarEnabled = !permanentStarEnabled;
                        saveShop(marioUnlocked, marioSelected,
                                 permanentStarPurchased, permanentStarEnabled);
                        mvprintw(16, 10, "Permanent Star Power %s!",
                                 permanentStarEnabled ? "enabled" : "disabled");
                        refresh();
                        getch();
                    }
                    else if (coins >= 1000) {
                        coins -= 1000;
                        permanentStarPurchased = true;
                        permanentStarEnabled = true;
                        saveCoins(coins);
                        saveShop(marioUnlocked, marioSelected,
                                 permanentStarPurchased, permanentStarEnabled);
                        mvprintw(16, 10, "Permanent Star Power purchased!");
                        refresh();
                        getch();
                    }
                    else {
                        clear();
                        mvprintw(2, 10, "COIN STORE");
                        mvprintw(4, 10, "Coins: %d", coins);
                        mvprintw(8, 10, "NOT ENOUGH COINS!");
                        mvprintw(10, 10, "You need 1000 coins.");
                        mvprintw(12, 10, "Press any key to continue...");
                        refresh();
                        getch();
                    }
                }
                // Returns to the main menu
                if (shopChoice == 'q' || shopChoice == 'Q') {
                    leaveShop = true;
                }
            }
        }
        // Starts the game
        if (menuChoice == '1') {
            // Reset game variables
            luigiX = 10;
            luigiY = groundY;
            jumping = false;
            boxOpened = false;
            starPower = permanentStarEnabled;
            starStart = 0;

            if (marioSelected) {
                printw("ITS a ME MARIO!\n");
            }
            else {
                printw("ITS a ME MAR- You mean Luigi.\n");
            }
            printw("(PRESS ANY KEY TO CONTINUE)\n");
            printw("Coins Held: %d\n", coins); // Displays the saved coin total
            refresh();
            getch();
            while (1) {
                currentTime = getTimeMs(); // Gets current real time
                // Ends Luigi's jump
                if (jumping && currentTime - jumpStart >= 1500) {
                    jumping = false;    // Ends Luigi's jump
                    luigiY = groundY;   // Returns Luigi to the ground
                }
                // Ends star power after five seconds
                if (starPower && permanentStarEnabled == false &&
                    currentTime - starStart >= 5000) {
                    starPower = false; // Ends star power after five seconds
                }
                // Checks if Luigi has fallen into a pit
                if (jumping == false && isPit(luigiX)) {
                    clear();
                    mvprintw(5, 10, "You fell into a pit!");
                    mvprintw(7, 10, "Press any key to return to the game.");
                    refresh();
                    getch();

                    luigiX = 10;
                    luigiY = groundY;
                    jumping = false;
                }
                clear();
                getmaxyx(stdscr, maxY, maxX); // Gets current terminal height and width
                mvprintw(0, 0, "A: Left | D: Right | SPACE: Jump | Q: Menu");    // Displays Movement Instructions
                mvprintw(1, 0, "Coins: %d", coins); // Displays the player's coin total
                // Draws the ground and leaves spaces for pits
                for (int x = 0; x < maxX; x++) {
                    if (isPit(x) == false && groundY + 1 < maxY) {
                        mvaddch(groundY + 1, x, '#');
                    }
                }
                if (boxOpened == false && boxX < maxX && boxY < maxY) {
                    mvprintw(boxY, boxX, "[?]"); // Displays the unopened reward box
                }
                if (boxOpened == true && boxX < maxX && boxY < maxY) {
                    mvprintw(boxY, boxX, "[ ]"); // Displays the opened reward box
                }
                if (starPower) {
                    mvprintw(2, 0, "STAR POWER ACTIVE!"); // Displays active star power
                }
                mvprintw(luigiY, luigiX, "%s", marioSelected ? "M" : "L"); // Displays selected character
                refresh();    // Updates screen display
                key = getch();  // Reads keyboard input

                if (key == 'a' || key == 'A') {
                    if (luigiX > 0) {    // Makes sure player does not move past the left boundary
                        luigiX--;     // Moves player one position to the left
                    }
                }
                if (key == 'd' || key == 'D') {
                    if (luigiX < maxX - 1) {    // Makes sure boundary was not crossed
                        luigiX++;    // Moves player one position to the right
                    }
                }
                if (key == ' ' && jumping == false) {
                    jumping = true; // Starts player's jump
                    jumpStart = getTimeMs();    // Records the time the jump began
                    luigiY = groundY - 1;   // Moves player up one row
                }
                // Checks if Luigi has fallen into a pit
                if (jumping == false && isPit(luigiX)) {
                    clear();
                    mvprintw(5, 10, "You fell into a pit!");
                    mvprintw(7, 10, "Press any key to return to the game.");
                    refresh();
                    getch();

                    luigiX = 10;
                    luigiY = groundY;
                    jumping = false;
                }

                if (boxOpened == false && jumping == true &&
                    luigiX == boxX && luigiY == boxY) {
                    boxOpened = true; // Opens the reward box
                    if (rand() % 2 == 0) {
                        coins += 10; // Awards ten gold coins
                        saveCoins(coins); // Saves the updated coin total
                        mvprintw(3, 0, "You received 10 gold coins!"); // Displays the coin reward
                    }
                    else {
                        starPower = true; // Activates star power
                        starStart = getTimeMs(); // Records when star power began
                        mvprintw(3, 0, "You received Star Power!"); // Displays the star reward
                    }
                    refresh(); // Updates the screen with the reward message
                }

                if (key == 'q' || key == 'Q') {
                    break;    // Exits Game
                }
            }
        }
    }
    endwin();
    return 0;
}
