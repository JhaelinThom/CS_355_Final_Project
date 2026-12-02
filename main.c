#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int main(void) {
    int luigiX = 10;
    int luigiY = GROUND_Y;
    int key;
    int menuChoice;
    int maxY, maxX;
    int boxX = 20;
    int boxY = GROUND_Y - 1;
    int coins = loadCoins();
    bool boxOpened = false;
    bool starPower = false;
    long long starStart = 0;
    bool jumping = false;
    long long jumpStart = 0;
    long long currentTime;
    long long hitUntil = 0;
    int phase = PLAYING;
    long long phaseTimer = 0;
    int poleTotal = 0;

    srand(time(NULL));

    initscr();
    noecho();
    keypad(stdscr, TRUE);
    timeout(5000);

    while (1) {                                   // main menu loop
        drawMainMenu(coins);
        menuChoice = getch();

        if (menuChoice == '3') {
            break;
        }
        if (menuChoice == '2') {
            showCoinStore();
        }
        if (menuChoice == '1') {
            // Reset game variables
            luigiX = 10;
            luigiY = GROUND_Y;
            jumping = false;
            boxOpened = false;
            starPower = false;
            starStart = 0;
            hitUntil = 0;
            phase = PLAYING;
            phaseTimer = 0;
            poleTotal = 0;
            resetMonsters();

            showIntro(coins);
            timeout(50);                          // game loop ticks every 50 ms

            while (1) {                           // game loop
                currentTime = getTimeMs();

                // Timers
                if (jumping && (currentTime - jumpStart >= 1000 ||
                                luigiY >= luigiCurrentRow(luigiX))) {
                    jumping = false;
                    luigiY = luigiCurrentRow(luigiX);
                }
                if (starPower && currentTime - starStart >= 5000) {
                    starPower = false;
                }
                updateMonsters(currentTime);

                // Draw
                clear();
                getmaxyx(stdscr, maxY, maxX);
                mvprintw(0, 0, "A: Left | D: Right | SPACE: Jump | Q: Menu");
                mvprintw(1, 0, "Coins: %d", coins);
                if (boxX < maxX && boxY < maxY) {
                    mvprintw(boxY, boxX, boxOpened ? "[ ]" : "[?]");
                }
                if (starPower) {
                    mvprintw(2, 0, "STAR POWER ACTIVE!");
                }
                drawObstacles(maxX, maxY);
                drawMonsters(maxX, maxY);
                drawCastle(maxX);
                drawStairsAndPole();
                mvprintw(luigiY, luigiX, "L");
                refresh();

                // Input
                key = getch();
                if (phase != PLAYING) {
                    key = ERR;
                }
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
                if (phase == PLAYING && !jumping) {
                    luigiY = luigiCurrentRow(luigiX);
                }

                // Collisions
                if (hitObstacle(luigiX, luigiY) && !starPower) {
                    luigiX = 10;
                    luigiY = GROUND_Y;
                    jumping = false;
                }

                int kills = 0;
                if (checkMonsters(luigiX, luigiY, starPower, currentTime, hitUntil, &kills)) {
                    luigiX = 10;
                    luigiY = GROUND_Y;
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
                if (!boxOpened && jumping && luigiX == boxX && luigiY == boxY) {
                    boxOpened = true;
                    if (rand() % 2 == 0) {
                        coins += 10;
                        saveCoins(coins);
                        mvprintw(3, 0, "You received 10 gold coins!");
                    } else {
                        starPower = true;
                        starStart = currentTime;
                        mvprintw(3, 0, "You received Star Power!");
                    }
                    refresh();
                }

                // Pole and castle sequence
                if (phase == PLAYING && luigiX == poleX) {
                    poleTotal = (GROUND_Y - luigiY + 1) * 10;
                    coins += poleTotal;
                    saveCoins(coins);
                    jumping = false;
                    phase = SLIDING;
                    phaseTimer = currentTime;
                }
                if (phase == SLIDING) {
                    if (currentTime - phaseTimer >= 200) {
                        phaseTimer = currentTime;
                        if (luigiY < GROUND_Y) {
                            luigiY++;
                        } else {
                            phase = WALKING;
                        }
                    }
                } else if (phase == WALKING) {
                    if (currentTime - phaseTimer >= 100) {
                        phaseTimer = currentTime;
                        luigiX++;
                    }
                    if (luigiX >= castleX + 5) {
                        coins += 50;
                        saveCoins(coins);
                        showWinScreen(poleTotal, coins);
                        break;
                    }
                }

                if (key == 'q' || key == 'Q') {
                    break;
                }
            }                                     // end game loop

            timeout(5000);                        // menu waits for input again
        }
    }                                             // end menu loop

    endwin();
    return 0;
}