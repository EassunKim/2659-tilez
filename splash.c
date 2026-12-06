#include "splash.h"
#include "raster.h"
#include "input.h"
#include "splashbg.h"
#include "bitmaps.h" /* cursor in bitmaps */

/* boxes selection coordinates: row, col, width, height*/
#define BOX_HEIGHT 40
#define BOX_WIDTH 110
#define BOX_ROW 195
#define PLAY_COL 210
#define QUIT_COL 335

#define ENTER 0x0D

/*----- Function: draw_pointer -----
* PURPOSE: Draws the cursor on the screen at the given x,y coordinates
*
* INPUT:    base - the screen buffer in which to draw the cursor
            x - the x coordinate of the cursor
            y - the y coordinate of the cursor
*
* OUTPUT:   NONE
*/
static void draw_pointer(UINT8 *base, INT16 x, INT16 y);

static void draw_menu(UINT8 *base, UINT8 select) {
    UINT16 i;
    int col;

    /*Draw base screen*/
    for (i = 0; i < SPLASH_LEN; i++) {
        ((UINT32 *)base)[i] = splash_image[i];
    } 

    if (select == SPLASH_PLAY) { 
        col = PLAY_COL;
    } else if (select == SPLASH_QUIT) {
        col = QUIT_COL;
    }
    plot_rectangle((UINT32 *)base, BOX_ROW, col, BOX_HEIGHT, BOX_WIDTH);
     
}

static void draw_pointer(UINT8 *base, INT16 x, INT16 y) {
    UINT16 *screen = (UINT16 *)base;
    const UINT16 *spr = cursor;
    UINT16 row;
    UINT16 word;
    UINT16 shift;
    UINT16 i;

    word = x >> 4;
    shift = x % 16;

    for (row = 0; row < CHAR_HEIGHT; row++) {
        if (y + row >= 400) {
            break;
        }

        i = (y + row) * 40 + word;
        screen[i] ^= (spr[row] >> shift);

        if (shift != 0 && (word + 1) < 40) {
            screen[i + 1] ^= (spr[row] << (16 - shift));
        }
    
    }
}

UINT8 splash_screen(UINT8 *base) {
    UINT8 select = SPLASH_PLAY;
    INT16 oldx,oldy;
    char key;

    draw_menu(base, select);
    draw_pointer(base, mouse_x(), mouse_y());

    while(TRUE) { /* loop until game is quit or started by returning */
        if(has_input()) {
            key = get_input();
            switch(key) {
                case K_A: /* I am doing two switches here to simplify adding a third option for 2p later*/
                    select = 1 - select;
                    draw_menu(base,select);
                    break;
                case K_D:
                    select = 1 - select;
                    draw_menu(base,select);
                    break;
                case K_ENTER:
                    return select;
            }
        }
    }
}
