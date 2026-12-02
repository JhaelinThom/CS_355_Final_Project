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

typedef struct {  //Creating a profile that will add obstacles at the x and y axis
    int x;
    int y;
}
Obstacle;

typedef struct {  //Creating a profile that will add monsters
    int x;
    int y;
    int dir;
    bool alive; // Tracks whether the monster is alive
    long long lastMove; // Stores the last time the monster moved
    int minX, maxX; // Stores the horizontal movement boundaries for the monster
} Monster;

#define GROUND_Y 12 // Sets the ground position for the blocks

#define MAX_OBSTACLES 7
//Setting position of the obstacles on the x and y axis
Obstacle obstacles[MAX_OBSTACLES] = {
    {30, GROUND_Y}, {31, GROUND_Y}, {45, GROUND_Y},
    {60, GROUND_Y}, {80, GROUND_Y}, {82, GROUND_Y},
    {95, GROUND_Y}
};

#define MAX_MONSTERS 3
Monster monsters[MAX_MONSTERS] =
{
    {20, GROUND_Y - 1, 1, true, 0, 12, 28},
    {50, GROUND_Y - 1, -1, true, 0, 46, 58},
    {70, GROUND_Y - 1, 1, true, 0, 67, 75}
};
//Setting the position of the stairs and pole.
#define STAIR_STEPS 4
#define POLE_HEIGHT 8
int stairX = 105;
int poleX = 113;
//Castle position and size
#define CASTLE_ROWS 6
#define CASTLE_COLS 11
int castleX = 118;
const char *castle[CASTLE_ROWS] = {

    "# # # # # #",
    "###########",
    "###########",
    "###########",
    "####   ####",
    "####   ####"
};
// Function: Gets current time in milliseconds.
long long getTimeMs() {
    struct timespec ts; // Stores current time
    clock_gettime(CLOCK_MONOTONIC, &ts);    // Gets elapsed time
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000; // Converts time to milliseconds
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
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (x == obstacles[i].x) {
            return true;
        }
    }
    return false;
}
//Determines the height of the stairs at a given x position.
int luigiCurrentHeight(int x) {
    if (x >= stairX && x < stairX + STAIR_STEPS) {
        return x - stairX + 1;
    }
    return 0;
}
int luigiCurrentRow(int x) {
    return GROUND_Y - 1 - luigiCurrentHeight(x);
}
// Main Function: Starts Game and Handles Movement
int main() {

    int luigiX = 10;    // Stores Horizontal position
    int luigiY = GROUND_Y - 1;      // Stores Vertical Position
    int groundY = GROUND_Y;    // Stores Ground Position
    int key;         // Stores Keyboard Input
    int menuChoice; // Stores the main menu selection
    int shopChoice; // Stores the coin store selection
    int maxY, maxX;  // Stores Terminal height and width
    int boxX = 25;   // Stores the reward box horizontal position
    int boxY = GROUND_Y - 2;    // Stores the reward box vertical position
    int coins = loadCoins();   // Loads the player's saved coin total
    bool boxOpened = false; // Tracks whether the reward box has been opened
    bool starPower = false; // Tracks whether Luigi received star power
    bool marioUnlocked = false;
    bool marioSelected = false;
    bool permanentStarPurchased = false;
    bool permanentStarEnabled = false;
    bool leaveShop = false;
    long long starStart = 0; // Stores when star power began
    bool jumping = false;   // Tracks whether Luigi is jumping
    long long jumpStart = 0;  // Stores when Luigi began jumping
    long long currentTime;  // Stores current time
    long long hitUntil = 0; // Stores when Luigi can be hit again

    loadShop(&marioUnlocked, &marioSelected,
             &permanentStarPurchased, &permanentStarEnabled);

    srand(time(NULL)); // Seeds the random number generator

    initscr();        // Initializes the ncurses screen
    noecho();        // Prevents typed keys from appearing on the screen
    keypad(stdscr, TRUE); // Enables special keyboard keys such as arrow keys
    timeout(100);    // Waits briefly for user input

while (1) {     // Main Menu
    clear();    // Clears the screen

    mvprintw(2, 10, "LUIGI GAME");    // Displays game title
    mvprintw(4, 10, "Coins: %d", coins);    // Displays saved coins
    mvprintw(6, 10, "1. Play");    // Play option
    mvprintw(7, 10, "2. Coin Store");    // Coin Store option
    mvprintw(8, 10, "3. Quit");    // Quit option
    mvprintw(10, 10, "Select an option: \n");    // Prompts user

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

            mvprintw(10, 10, "Current Character: %s", marioSelected ? "Mario" : "Luigi");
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
        luigiY = groundY - 1;
        jumping = false;
        boxOpened = false;
        starPower = permanentStarEnabled;
        starStart = 0;
        hitUntil = 0;

        for (int i = 0; i < MAX_MONSTERS; i++) {
            monsters[i].alive = true;
            monsters[i].x = (monsters[i].minX + monsters[i].maxX) / 2;
            monsters[i].y = groundY - 1;
            monsters[i].lastMove = getTimeMs();
        }

        clear();

        if (marioSelected) {
            printw("ITS a ME MARIO!\n");
        }
        else {
            printw("ITS a ME MAR- You mean Luigi.\n");
        }

        printw("\n");
        printw("Press any key to start the game!");
        printw("\n\n");
        printw("Coins Held: %d", coins);

        refresh();
        getch();

    while (1) {

        currentTime = getTimeMs(); // Gets current real time
        if (jumping && (currentTime - jumpStart >= 1000)) {
            jumping = false;    // Ends Luigi's jump
            luigiY = luigiCurrentRow(luigiX);   // Returns Luigi to the ground
        }
        if (starPower && permanentStarEnabled == false &&
            currentTime - starStart >= 5000) {
            starPower = false; // Ends star power after five seconds
        }
        for (int i = 0; i < MAX_MONSTERS; i++) {
            if (!monsters[i].alive) continue;

            if (currentTime - monsters[i].lastMove >= 400) {
                monsters[i].x += monsters[i].dir;
                monsters[i].lastMove = currentTime;

                if (monsters[i].x <= monsters[i].minX || monsters[i].x >= monsters[i].maxX) {
                    monsters[i].dir = -monsters[i].dir;
                }
            }
        }
        clear();
        getmaxyx(stdscr, maxY, maxX); // Gets current terminal height and width
        // Checks if Luigi has fallen into a pit
        if (!jumping && isPit(luigiX)) {
            mvprintw(5, 10, "You fell into a pit!");
            mvprintw(7, 10, "Press any key to return.");
            refresh();

            timeout(-1);
            getch();
            timeout(100);

            luigiX = 10;
            luigiY = groundY - 1;
            jumping = false;
        }
        mvprintw(0, 0, "A: Left | D: Right | SPACE: Jump | Q: Menu");
        mvprintw(1, 0, "Coins: %d", coins);
        // Draws the ground and leaves gaps where the X positions are
        for (int x = 0; x < maxX; x++) {
            if (!isPit(x) && groundY < maxY) {
                mvaddch(groundY, x, '#');
            }
        }
        if (!boxOpened && boxX < maxX && boxY < maxY) {
            mvprintw(boxY, boxX, "[?]");
        }
        if (boxOpened && boxX < maxX && boxY < maxY) {
            mvprintw(boxY, boxX, "[ ]");
        }
        if (starPower) {
            mvprintw(2, 0, "STAR POWER ACTIVE!");
        }
        // Displays monsters
        for (int i = 0; i < MAX_MONSTERS; i++) {
            if (monsters[i].alive && monsters[i].x < maxX && monsters[i].y < maxY) {
                mvprintw(monsters[i].y, monsters[i].x, "G");
            }
        }

        if (castleX + CASTLE_COLS <= maxX) { //Draw only if it fits on screen
            for (int r = 0; r < CASTLE_ROWS; r++) {
                mvprintw(groundY - CASTLE_ROWS + r, castleX, "%s", castle[r]);
            }
        }
        //Draw the stairs and pole if they fit on the screen
        for (int k = 0; k < STAIR_STEPS; k++) {
            for (int row = luigiCurrentRow(stairX + k) + 1; row <= GROUND_Y; row++) {
                mvaddch(row, stairX + k, '#');
            }
        }
        for (int row = GROUND_Y - POLE_HEIGHT + 1; row < GROUND_Y; row++) {
            mvaddch(row, poleX, '|');
        }
        // Displays the selected character
        mvprintw(luigiY, luigiX, "%s", marioSelected ? "M" : "L");

        refresh();    // Updates screen display
        key = getch();  // Reads keyboard input

        if (key == 'a' || key == 'A') {
            if (luigiX > 0) {
                luigiX--;
            }
        }
        if (key == 'd' || key == 'D') {
            if (luigiX < maxX - 1) {
                luigiX++;
            }
        }
        if (!jumping) {
            luigiY = luigiCurrentRow(luigiX); // Updates character's vertical position based on the stairs
        }
        // Checks for pit after moving
        if (!jumping && isPit(luigiX)) {
            clear();
            mvprintw(5, 10, "You fell into a pit!");
            mvprintw(7, 10, "Press any key to return.");
            refresh();

            timeout(-1);
            getch();
            timeout(100);

            luigiX = 10;
            luigiY = groundY - 1;
            jumping = false;
        }
        //Monster Collision Detection
        for (int i = 0; i < MAX_MONSTERS; i++) {
            if (!monsters[i].alive || luigiX != monsters[i].x) continue;

            if (starPower) {
                monsters[i].alive = false;
                coins += 5;
            }
            else if (luigiY < monsters[i].y) {
                monsters[i].alive = false;
                coins += 5;
            }
            else if (luigiY == monsters[i].y && currentTime >= hitUntil) {
                luigiX = 10;
                luigiY = groundY - 1;
                jumping = false;
                hitUntil = currentTime + 1500;
            }
        }
        if (key == ' ' && jumping == false) {
            jumping = true; // Starts the character's jump
            jumpStart = getTimeMs();    // Records the time the jump began
            luigiY = luigiCurrentRow(luigiX) - 1;   // Moves character up 1 row
        }
        if (!boxOpened && jumping && luigiX >= boxX && luigiX <= boxX + 2 && luigiY <= boxY) {
            boxOpened = true; // Opens the reward box
            if (rand() % 2 == 0) {
                coins += 10; // Awards ten gold coins
                saveCoins(coins); // Saves the updated coin total
                mvprintw(3, 0, "You received 10 gold coins!");
            }
            else {
                starPower = true; // Activates star power
                starStart = getTimeMs(); // Records when star power began
                mvprintw(3, 0, "You received Star Power!");
            }
            refresh();
        }
        if (luigiX >= castleX && luigiX <= castleX + 8 && luigiY == groundY - 1) {
            coins += 50; // Awards fifty gold coins for reaching the castle
            saveCoins(coins);

            clear();
            mvprintw(5, 10, "Congratulations! YOU REACHED THE CASTLE!");
            mvprintw(7, 10, "You received 50 gold coins!");
            mvprintw(9, 10, "Press any key to return to the main menu.");

            refresh();
            timeout(-1);
            getch();
            timeout(100);
            break;
        }
        if (key == 'q' || key == 'Q') {
            break;    // Exits Game
        }
    }
    timeout(100);   // Resets the timeout for gameplay
    }
}
    endwin();
    return 0;
}
