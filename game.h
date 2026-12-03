#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
// Structure to represent an obstacle in the game.
typedef struct {
    int x;
    int y;
} Obstacle;

// Structure to represent a monster in the game.
typedef struct {
    int x;
    int y;
    int dir;
    bool alive;
    long long lastMove;
    int minX, maxX;
} Monster;
// Constants for game dimensions and mechanics
#define GROUND_Y 13
#define FLOOR_ROW (GROUND_Y - 1)
#define TICK_MS 50 
#define MAX_OBSTACLES 7
#define MAX_MONSTERS 3
#define STAIR_STEPS 8
#define POLE_HEIGHT 10
#define CASTLE_ROWS 6
#define CASTLE_COLS 11

// Enum to represent the different phases of the game.
enum { PLAYING, SLIDING, WALKING };

// Level data (defined in level.c)
extern Obstacle obstacles[MAX_OBSTACLES];
extern Monster monsters[MAX_MONSTERS];
extern int stairX, poleX, castleX;
extern const char *castle[CASTLE_ROWS];

// util.c
long long getTimeMs(void);

// storage.c
int loadCoins(void);
void saveCoins(int coins);

// level.c
int luigiCurrentHeight(int x);
int luigiCurrentRow(int x);
void resetMonsters(void);
void updateMonsters(long long now);
bool isPit(int x); 
bool checkMonsters(int luigiX, int luigiY, bool starPower,
                   long long now, long long hitUntil, int *kills);

// render.c
void drawGround(int maxX, int maxY);
void drawMonsters(int maxX, int maxY);
void drawCastle(int maxX);
void drawStairsAndPole(void);
void initColors(void); 

// menu.c
void drawMainMenu(int coins);
void showCoinStore(void);
void showIntro(int coins);
void showWinScreen(int poleTotal, int coins);
void showPitScreen(void);
// shop.c
void loadShop(bool *marioUnlocked, bool *marioSelected,
              bool *permanentStarPurchased, bool *permanentStarEnabled);
              
void saveShop(bool marioUnlocked, bool marioSelected,
              bool permanentStarPurchased, bool permanentStarEnabled);
#endif