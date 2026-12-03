#include <ncurses.h>
#include "game.h"

// Initializes color pairs for the game.
void initColors(void) { 
    start_color(); 
    use_default_colors(); // Allow transparency
    init_pair(1, COLOR_GREEN, COLOR_GREEN); 
    init_pair(2, COLOR_WHITE, COLOR_BLUE); 
    init_pair(3, COLOR_RED, COLOR_RED); 

}
// Draws the ground on the screen, avoiding pits.
void drawGround(int maxX, int maxY) {
    attron(COLOR_PAIR(1));
    for (int i = 0; i < maxX; i++) {
        if (!isPit(i) && GROUND_Y < maxY) { 
            mvaddch(GROUND_Y, i, ' '); 
        }
    }
    attroff(COLOR_PAIR(1)); 
}

// Draws the monsters on the screen if they are alive and within the screen bounds.
void drawMonsters(int maxX, int maxY) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (monsters[i].alive && monsters[i].x < maxX && monsters[i].y < maxY) {
            mvprintw(monsters[i].y, monsters[i].x, "G");
        }
    }
}

// Draws the castle on the screen if it fits within the screen bounds.
void drawCastle(int maxX) {
    if (castleX + CASTLE_COLS > maxX) return;
    attron(COLOR_PAIR(3));
    for (int r = 0; r < CASTLE_ROWS; r++) {
        for (int c = 0; c < CASTLE_COLS; c++) {
            if (castle[r][c] != ' ') {
                mvaddch(FLOOR_ROW - (CASTLE_ROWS - 1) + r, castleX + c, ' ');
            }
        }
    }
    attroff(COLOR_PAIR(3));
}

// Draws the stairs and pole on the screen, ensuring they fit within the screen bounds.
void drawStairsAndPole(void) {
    for (int k = 0; k < STAIR_STEPS; k++) {
        for (int row = luigiCurrentRow(stairX + k) + 1; row <= FLOOR_ROW; row++) {
            mvaddch(row, stairX + k, '#');
        }
    }
    // Draw the pole if it fits within the screen bounds    
    for (int row = FLOOR_ROW - POLE_HEIGHT; row <= FLOOR_ROW; row++) {
        mvaddch(row, poleX, '|');
    }
}