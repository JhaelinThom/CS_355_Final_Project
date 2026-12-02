#include <ncurses.h>
#include "game.h"

void drawObstacles(int maxX, int maxY) {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacles[i].x < maxX && obstacles[i].y < maxY) {
            mvprintw(obstacles[i].y, obstacles[i].x, "X");
        }
    }
}

void drawMonsters(int maxX, int maxY) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (monsters[i].alive && monsters[i].x < maxX && monsters[i].y < maxY) {
            mvprintw(monsters[i].y, monsters[i].x, "M");
        }
    }
}

void drawCastle(int maxX) {
    if (castleX + CASTLE_COLS <= maxX) {
        for (int r = 0; r < CASTLE_ROWS; r++) {
            mvprintw(GROUND_Y - (CASTLE_ROWS - 1) + r, castleX, "%s", castle[r]);
        }
    }
}

void drawStairsAndPole(void) {
    for (int k = 0; k < STAIR_STEPS; k++) {
        for (int row = luigiCurrentRow(stairX + k) + 1; row <= GROUND_Y; row++) {
            mvaddch(row, stairX + k, '#');
        }
    }
    for (int row = GROUND_Y - POLE_HEIGHT + 1; row <= GROUND_Y; row++) {
        mvaddch(row, poleX, '|');
    }
}