#include <ncurses.h>
#include "game.h"

void initColors(void) { 
    if (!has_colors()) return; 
    start_color(); 
    init_pair(1, COLOR_GREEN, COLOR_GREEN); 

}
void drawGround(int maxX, int maxY) {
    attron(COLOR_PAIR(1));
    for (int i = 0; i < maxX; i++) {
        if (!isPit(i) && GROUND_Y < maxY) { 
            mvaddch(GROUND_Y, i, ' '); 
        }
    }
    attroff(COLOR_PAIR(1)); 
}

void drawMonsters(int maxX, int maxY) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (monsters[i].alive && monsters[i].x < maxX && monsters[i].y < maxY) {
            mvprintw(monsters[i].y, monsters[i].x, "G");
        }
    }
}

void drawCastle(int maxX) {
    if (castleX + CASTLE_COLS <= maxX) {
        for (int r = 0; r < CASTLE_ROWS; r++) {
            mvprintw(FLOOR_ROW - (CASTLE_ROWS - 1) + r, castleX, "%s", castle[r]);
        }
    }
}

void drawStairsAndPole(void) {
    for (int k = 0; k < STAIR_STEPS; k++) {
        for (int row = luigiCurrentRow(stairX + k) + 1; row <= FLOOR_ROW; row++) {
            mvaddch(row, stairX + k, '#');
        }
    }
    for (int row = FLOOR_ROW - POLE_HEIGHT; row <= FLOOR_ROW; row++) {
        mvaddch(row, poleX, '|');
    }
}