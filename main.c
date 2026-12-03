#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int main(void) {
    //All integer variables
    int luigiX = 11;
    int luigiY = FLOOR_ROW;
    int key;
    int menuChoice;
    int shopChoice; 

    int maxY, maxX;
    int boxX = 20;
    int boxY = GROUND_Y - 2;
    int coins = loadCoins();
    int poleTotal = 0;
    int phase = PLAYING;


    //All Booleans 
    bool marioUnlocked = false;
    bool marioSelected = false;
    bool permanentStarPurchased = false;
    bool permanentStarEnabled = false;
    bool leaveShop = false;
    bool boxOpened = false;
    bool starPower = false;
    bool jumping = false;


    //All long long (64 bit) variables
    long long starStart = 0;
    long long jumpStart = 0;
    long long currentTime;
    long long hitUntil = 0;
    long long phaseTimer = 0;
    
    loadShop(&marioUnlocked, &marioSelected, &permanentStarPurchased, &permanentStarEnabled);

    srand(time(NULL)); // Seed the random number generator

    initscr(); // Initialize the ncurses screen
    initColors();  // Initialize color pairs
    noecho(); // Don't echo input characters
    keypad(stdscr, TRUE); // Enable special keys (like arrow keys)
    timeout(5000); // Set getch() to wait for 5 seconds for input

    while (1) {                                   // main menu loop
        drawMainMenu(coins);
        menuChoice = getch();

              if (menuChoice == '3') {
            break;  // Quit the game
        }
        // Coin Store
        if (menuChoice == '2') { // Coin Store
            leaveShop = false;

            while (leaveShop == false) { // shop loop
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
                    // Displays the current character and return option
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
                    else if (coins >= 100) { // Unlock Mario
                        coins -= 100;
                        marioUnlocked = true;
                        marioSelected = true;

                        saveCoins(coins); // Save the updated coin count
                        saveShop(marioUnlocked, marioSelected,
                                 permanentStarPurchased, permanentStarEnabled);

                        mvprintw(16, 10, "Mario unlocked!");
                        refresh();
                        getch();
                    }
                    else { // Not enough coins to unlock Mario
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
                        // Save the updated shop state
                        saveShop(marioUnlocked, marioSelected, 
                                 permanentStarPurchased, permanentStarEnabled);

                        mvprintw(16, 10, "Permanent Star Power %s!", 
                                 permanentStarEnabled ? "enabled" : "disabled");
                        refresh();
                        getch();
                    } 
                    // Purchase Permanent Star Power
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
                        clear(); // Not enough coins to purchase Permanent Star Power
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
            }                                    // end of shop while loop
        }                                        // end of if (menuChoice == '2')

        // Starts the game
        if (menuChoice == '1') {
            // Reset game variables
            luigiX = 10;
            luigiY = FLOOR_ROW;                  // was groundY - 1
            jumping = false;
            boxOpened = false;
            starPower = permanentStarEnabled;
            starStart = 0;
            hitUntil = 0;
            phase = PLAYING; // Reset phase to PLAYING
            phaseTimer = 0; // Reset phase timer
            poleTotal = 0;
            resetMonsters();                   

            clear();

            if (marioSelected) { // Display character selection message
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
            timeout(50);                         // game loop ticks every 50 ms
            bkgd(' ' | COLOR_PAIR(2));                 // set background color
            while (1) {                           // game loop starts 
                currentTime = getTimeMs();

                // Timers
                // Handle jump and star power duration
                if (jumping && (currentTime - jumpStart >= 1000 ||
                                luigiY >= luigiCurrentRow(luigiX))) {
                    jumping = false;
                    luigiY = luigiCurrentRow(luigiX);
                }
                // Handle star power duration
                if (starPower  && permanentStarEnabled == false && currentTime - starStart >= 5000) {
                    starPower = false;
                }
                updateMonsters(currentTime);

                // Draw
                clear();
                getmaxyx(stdscr, maxY, maxX);
                // Draw the game elements on the screen
                mvprintw(0, 0, "A: Left | D: Right | SPACE: Jump | Q: Menu");
                mvprintw(1, 0, "Coins: %d", coins);
                if (boxX < maxX && boxY < maxY) {
                    mvprintw(boxY, boxX, boxOpened ? "[ ]" : "[?]");
                }
                if (starPower) {
                    mvprintw(2, 0, "STAR POWER ACTIVE!");
                }
                // Draw the ground, monsters, castle, and stairs/pole
                drawGround(maxX, maxY);
                drawMonsters(maxX, maxY);
                drawCastle(maxX);
                drawStairsAndPole();
                mvprintw(luigiY, luigiX, "%s", marioSelected ? "M" : "L");
                refresh();

                // Input
                key = getch();
                if (phase != PLAYING) {
                    key = ERR;
                }
                // Handle player movement based on input
                if (key == 'a' || key == 'A') {
                    if (luigiX > 0 && luigiY <= luigiCurrentRow(luigiX - 1)) {
                        luigiX--;
                    }
                }
                if (key == 'd' || key == 'D') {
                    if (luigiX < maxX - 1 && luigiY <= luigiCurrentRow(luigiX + 1)) {
                        luigiX++;
                    }
                }
                    // Handle jumping and falling
                if (phase == PLAYING && !jumping) { 
                    luigiY = luigiCurrentRow(luigiX);
                }
                // Handle pit detection and reset player position if they fall into a pit
                if (phase == PLAYING && !jumping && isPit(luigiX)) { 
                    showPitScreen(); 
                    luigiX = 10;
                    luigiY = FLOOR_ROW;
                    jumping = false;
                }

                // Monster Collisions
           
                int kills = 0;
                if (checkMonsters(luigiX, luigiY, starPower, currentTime, hitUntil, &kills)) {
                    luigiX = 10;
                    luigiY = FLOOR_ROW;
                    jumping = false;
                    hitUntil = currentTime + 1500;
                }
                coins += kills * 5;

                // Jump start and reward box
                if (key == ' ' && !jumping) {
                    jumping = true;
                    jumpStart = currentTime;
                    luigiY = luigiCurrentRow(luigiX) - 1;
                }
                // Handle reward box opening and rewards 
                    if (!boxOpened && jumping && luigiX >= boxX && luigiX <= boxX + 2 && luigiY <= boxY) {                    
                        boxOpened = true;
                        if (rand() % 2 == 0) { // Randomly give either coins or star power
                        coins += 10;
                        saveCoins(coins);
                        mvprintw(3, 0, "You received 10 gold coins!");
                    }   else {
                        starPower = true;
                        starStart = currentTime;
                        mvprintw(3, 0, "You received Star Power!");
                    }
                    refresh();
                }

                // Pole and castle sequence
                if (phase == PLAYING && luigiX == poleX) { 
                    poleTotal = (FLOOR_ROW - luigiY + 1) * 10;
                    coins += poleTotal;
                    saveCoins(coins);
                    jumping = false;
                    phase = SLIDING;
                    phaseTimer = currentTime;
                }
                // Handle sliding and walking phases after reaching the pole
                if (phase == SLIDING) {
                    if (currentTime - phaseTimer >= 200) {
                        phaseTimer = currentTime;
                        if (luigiY < FLOOR_ROW) {
                            luigiY++;
                        } else {
                            phase = WALKING;
                        }
                    }
                    // Handle player movement during sliding phase
                } else if (phase == WALKING) {
                    if (currentTime - phaseTimer >= 100) {
                        phaseTimer = currentTime;
                        luigiX++;
                    }
                    // Check if Luigi has reached the castle and display the win screen
                    if (luigiX >= castleX + 5) {
                        coins += 50;
                        saveCoins(coins);
                        showWinScreen(poleTotal, coins);
                        break;
                    }
                }
                // Handle quitting the game and returning to the main menu
                if (key == 'q' || key == 'Q') {
                    break;
                }
            }                                     // end game loop
            bkgd(' '); 
            timeout(5000);                        // menu waits for input again
        }
    }                                             // end menu loop

    endwin();
    return 0;
}