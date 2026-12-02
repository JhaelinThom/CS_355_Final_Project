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
Obstacle obstacles[MAX_OBSTACLES] = {{30, GROUND_Y}, {31, GROUND_Y} ,  {45, GROUND_Y} , {60 ,GROUND_Y}, {80, GROUND_Y}, {82,GROUND_Y}, {95, GROUND_Y}}; 

#define MAX_MONSTERS 3 
Monster monsters[MAX_MONSTERS] = 
{{20, GROUND_Y, 1, true, 0, 12, 28},
{50, GROUND_Y, -1, true, 0, 46, 58},
{70, GROUND_Y, 1, true, 0, 67, 75}};

//Setting the position of the stairs and pole. 
#define STAIR_STEPS 8
#define POLE_HEIGHT 10 
int stairX = 100; 
int poleX = 115; 

//Castle position and size 
#define CASTLE_ROWS 6
#define CASTLE_COLS 11
int castleX = 120; 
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
//Determines the height of the stairs at a given x position.
int luigiCurrentHeight(int x) { 
    if (x >= stairX && x < stairX + STAIR_STEPS) { 
        return x - stairX + 1; 
    } 
    return 0; 
}
int luigiCurrentRow(int x) { 
    return GROUND_Y - luigiCurrentHeight(x);
}

enum { PLAYING, SLIDING, WALKING }; // Possible states Luigi can be in. 
//Playing is normal movement, sliding is when he is on the pole, and walking is when he is on the ground.

// Main Function: Starts Game and Handles Movement
int main() { 

    int luigiX = 10;    // Stores Horizontal position
    int luigiY = 5;      // Stores Vertical Position
    int groundY = GROUND_Y;    // Stores Ground Position
    int key;         // Stores Keyboard Input
    int menuChoice; // Stores the main menu selection
    int maxY, maxX;  // Stores Terminal height and width
    int boxX = GROUND_Y - 1;   // Stores the reward box horizontal position
    int boxY = GROUND_Y - 1;    // Stores the reward box vertical position
    int coins = loadCoins();   // Loads the player's saved coin total
    bool boxOpened = false; // Tracks whether the reward box has been opened
    bool starPower = false; // Tracks whether Luigi received star power
    long long starStart = 0; // Stores when star power began
    bool jumping = false;   // Tracks wether Luigi is jumping
    long long jumpStart = 0;  // Stores when Luigi began jumping
    long long currentTime;  // Stores current time
    long long hitUntil = 0; // Stores when Luigi can be hit again
    int phase = PLAYING; // Sets Luigi's initial state to playing

    srand(time(NULL)); // Seeds the random number generator

    initscr();        // Initializes the ncurses screen
    noecho();        // Prevents typed keys from appearing on the screen
    keypad(stdscr, TRUE); // Enables special keyboard keys such as arrow keys
    //timeout(5000);    // Waits 5 seconds for user input before returning ERR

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
    // Coin Store placeholder
    if (menuChoice == '2') {
        clear();    // Clears screen
        mvprintw(5, 10, "COIN STORE");    // Displays store title
        mvprintw(7, 10, "Store coming soon!");    // Placeholder message
        mvprintw(9, 10, "Press any key to return.");    // Return instructions
        refresh();    // Updates screen
        getch();    // Waits for user input
    }
    // Starts the game
    if (menuChoice == '1') {

        // Reset game variables
        luigiX = 10;
        luigiY = groundY;
        jumping = false;
        boxOpened = false;
        starPower = false;
        starStart = 0;
        hitUntil = 0;
        phase = PLAYING;  //Resets so Luigi doesn't keep walking indefinitely 
        long long phaseTimer = 0; // Tracks time spent in the current phase
        int poleTotal = 0; // Tracks the total coins earned from the pole bonus
        for (int i = 0; i < MAX_MONSTERS; i++) { 
            monsters[i].alive = true; 
            monsters[i].x = (monsters[i].minX + monsters[i].maxX) / 2; 
        }
        clear(); 
        printw("ITS a ME MAR- You mean Luigi."); //Changing this since PRESS a key didn't display before 
        printw("\n\n"); 
        printw("Press any key to start the game!"); 
        printw("\n\n"); // Displays a message before starting the game
        printw("Coins Held: %d", coins); // Displays the saved coin total
        refresh();
        getch();
        timeout(50); //To ensure Luigi falls back down 


    while (1) {

        currentTime = getTimeMs(); // Gets current real time
        if (jumping && (currentTime - jumpStart >= 1000 || luigiY >= luigiCurrentRow(luigiX))) { // Checks if jump duration has ended or if Luigi has landed
            jumping = false;    // Ends Luigi's jump
            luigiY = luigiCurrentRow(luigiX);   // Returns Luigi to the ground
        }
        
        if (starPower && currentTime - starStart >= 5000) {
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
        mvprintw(0, 0, "A: Left | D: Right | SPACE: Jump | Q: Menu");    // Displays Movement Instructions
        mvprintw(1, 0, "Coins: %d", coins); // Displays the player's coin total
        if (boxOpened == false && boxX < maxX && boxY < maxY) {
            mvprintw(boxY, boxX, "[?]"); // Displays the unopened reward box
        }

        if (boxOpened == true && boxX < maxX && boxY < maxY) {
            mvprintw(boxY, boxX, "[ ]"); // Displays the opened reward box
        }

        if (starPower) {
            mvprintw(2, 0, "STAR POWER ACTIVE!"); // Displays active star power
        }
        for (int i = 0; i < MAX_OBSTACLES; i++) {   //Making a loop so the obstacles display on the screen 
            if (obstacles[i].x < maxX && obstacles[i].y < maxY) { //If outside of boundary, it won't display. Otherwise, it will
                mvprintw(obstacles[i].y, obstacles[i].x, "X"); //Hashtag will be used to show obstacles. But star power will override them. 
            }
        }
         for (int i = 0; i< MAX_MONSTERS; i++) { 
            if (monsters[i].alive && monsters[i].x < maxX && monsters[i].y < maxY) { 
                 mvprintw(monsters[i].y, monsters[i].x, "M");
            }
        }
        if (castleX  + CASTLE_COLS <= maxX) { //Draw only if it fits on screen 
            for (int r = 0; r < CASTLE_ROWS; r++) { //A loop to draw the castle on the screen. It will draw from the bottom up so that it is on the ground.
                mvprintw(groundY - (CASTLE_ROWS - 1) + r, castleX, "%s", castle[r]); //Draws the castle on the screen
            }
        }


        //Draw the stairs and pole if they fit on the screen
        for(int k = 0; k < STAIR_STEPS; k++) { 
            for (int row = luigiCurrentRow(stairX + k) + 1; row <= GROUND_Y; row++) { 
                mvaddch(row, stairX + k, '#'); 

            }
        }
        for (int row = GROUND_Y - POLE_HEIGHT + 1; row <= GROUND_Y; row++) { 
            mvaddch(row, poleX, '|'); 
        }

        mvprintw(luigiY, luigiX, "L");    // Displays Luigi at his current horizontal position
        refresh();    // Updates screen display
        key = getch();  // Reads keyboard input

        if (phase != PLAYING) { 
            key = ERR; //No input is allowed in these phases. 
        }
        if (key == 'a' || key == 'A'){
            if (luigiX > 0 && luigiY <= luigiCurrentRow(luigiX - 1)) {  // Makes sure Luigi doesn't move out of bounds 
                luigiX--;     // Moves Luigi one position to the left
            }
        }
        if (key == 'd' || key == 'D') {
            if (luigiX < maxX - 1 && luigiY <= luigiCurrentRow(luigiX + 1)) {    // Makes sure boundary was not crossed
                luigiX++;    // Moves Luigi one position to the right
            }
        }
        if (phase == PLAYING && !jumping) { 
            luigiY = luigiCurrentRow(luigiX); // Updates Luigi's vertical position based on the stairs
        }

        for (int i = 0; i < MAX_OBSTACLES; i++) { 
            if(luigiX == obstacles[i].x && luigiY == obstacles[i].y) { 
                if (!starPower) { 
                    luigiX = 10; 
                    luigiY = groundY; 
                    jumping = false; 
                }
            }
        }

    //Monster Collision Detection
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (!monsters[i].alive || luigiX != monsters[i].x) continue; 

        if (starPower) { 
            monsters[i].alive = false; 
            coins +=5; 
        } 
        else if (luigiY < monsters[i].y) { 
            monsters[i].alive = false; 
            coins += 5; 
        } else if (luigiY == monsters[i].y && currentTime >= hitUntil) { 
            luigiX = 10; 
            luigiY = groundY; 
            jumping = false; 
            hitUntil = currentTime + 1500; 
        }
    }

        if (key == ' ' && jumping == false) {
            jumping = true; // Starts Luigi's Jump
            jumpStart = getTimeMs();    // Records the time the jump began
            luigiY = luigiCurrentRow(luigiX) - 1;   // Moves Luigi up 1 row
        }
         if (boxOpened == false && jumping == true && luigiX == boxX && luigiY == boxY) {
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

        // Pole Bonus! 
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
            }
else if (phase == WALKING) { 
                if (currentTime - phaseTimer >= 100) { 
                    phaseTimer = currentTime; 
                    luigiX++; 
                }
                    if (luigiX >= castleX + 5) { 
                        coins+= 50; 
                        saveCoins(coins); 
                        clear(); 
                        mvprintw(5, 10, "Congratulations! YOU REACHED THE CASTLE!"); 
                        mvprintw(7, 10, "Pole Bonus: %d coins", poleTotal); // Displays the total coins earned from the pole bonus
                        mvprintw(8, 10, "Castle Bonus: 50 coins"); // Displays the castle bonus
                        mvprintw(10, 10, "Total coins: %d", coins);
                        mvprintw(12, 10, "Press any key to return to the main menu.");
                        refresh();
                        timeout(-1); 
                        getch(); 
                        break; 
                    }
                }
            

        // if (luigiX >= castleX && luigiX <= castleX + 8 && luigiY == groundY)  { 
        //     coins += 50; // Awards fifty gold coins for reaching the castle
        //     saveCoins(coins); // Saves the updated coin total
        //     clear(); 
        //     mvprintw(5, 10, "Congratulations! YOU REACHED THE CASTLE!"); 
        //     mvprintw(7, 10, "You received 50 gold coins!");
        //     mvprintw(9, 10, "Press any key to return to the main menu.");
        //     refresh();
        //     getch(); 
     //       break; // Exits the game loop and returns to the main menu
       // }
        if (key == 'q' || key == 'Q') {
        break;    // Exits Game
                }
            }
            timeout(5000);   // Resets the timeout to 5 seconds for the main menu
        }
    }
    

          
    endwin();

    return 0;
}
