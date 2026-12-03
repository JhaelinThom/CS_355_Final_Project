#include "game.h"

// Level data (defined in level.c)
Obstacle obstacles[MAX_OBSTACLES] = {
    {30, GROUND_Y}, {31, GROUND_Y}, {45, GROUND_Y}, {60, GROUND_Y},    {80, GROUND_Y}, {82, GROUND_Y}, {95, GROUND_Y}
};

// Monster data (defined in level.c)
Monster monsters[MAX_MONSTERS] = {
    {20, FLOOR_ROW,  1, true, 0, 12, 28},
    {50, FLOOR_ROW, -1, true, 0, 46, 58},
    {70, FLOOR_ROW,  1, true, 0, 67, 75}
};
// Stair, pole, and castle positions (defined in level.c)
int stairX = 100;
int poleX = 115;
int castleX = 120;

// Castle representation (defined in level.c)
const char *castle[CASTLE_ROWS] = {
    "# # # # # #",
    "###########",
    "###########",
    "###########",
    "####   ####",
    "####   ####"
};

// Returns the height of the ground at a given x position (0 for flat ground, 1-8 for stairs).
int luigiCurrentHeight(int x) {
    if (x >= stairX && x < stairX + STAIR_STEPS) {
        return x - stairX + 1;
    }
    return 0;
}

// Returns the row (y position) of Luigi based on his x position and the ground height.
int luigiCurrentRow(int x) {
    return FLOOR_ROW - luigiCurrentHeight(x);
}


// Checks if a given x position is a pit (an obstacle).
bool isPit(int x) { 
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (x == obstacles[i].x) {
            return true;
        }
    }
    return false;
}
//Check for collisions for monsters and Luigi. 
void resetMonsters(void) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].alive = true;
        monsters[i].y = FLOOR_ROW; 
        monsters[i].lastMove = getTimeMs(); 
        monsters[i].x = (monsters[i].minX + monsters[i].maxX) / 2;
    }
}
// Updates the positions of monsters based on their direction and speed.
void updateMonsters(long long now) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (!monsters[i].alive) continue;
        if (now - monsters[i].lastMove >= 400) {
            monsters[i].x += monsters[i].dir;
            monsters[i].lastMove = now;
            if (monsters[i].x <= monsters[i].minX || monsters[i].x >= monsters[i].maxX) {
                monsters[i].dir = -monsters[i].dir;
            }
        }
    }
}

// Kills monsters Luigi stomps or touches with star power (counted in *kills).
// Returns true if Luigi was hurt.
bool checkMonsters(int luigiX, int luigiY, bool starPower,
                   long long now, long long hitUntil, int *kills) {
    bool hurt = false;
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (!monsters[i].alive || luigiX != monsters[i].x) continue;

        if (starPower || luigiY < monsters[i].y) {
            monsters[i].alive = false;
            (*kills)++;
        } else if (luigiY == monsters[i].y && now >= hitUntil) {
            hurt = true;
        }
    }
    return hurt;
}