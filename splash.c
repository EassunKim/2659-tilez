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

/*----- Function: draw_menu -----
* PURPOSE:  Draws the splash screen based on the state it is in, either the screen
            with a box around Play/Quit
*
* INPUT:    base - the screen buffer in which to draw the cursor
            select - the state the splash screen is in
*
* OUTPUT:   NONE
*/
static void draw_menu(UINT8 *base, UINT8 select);

/*----- Function: on_button -----
* PURPOSE: Determines whether the mouse cursor is on the Play or Exit buttons, mostly just an in
*           bounds check.
*
* INPUT:
*        button - the column of the button
*        x - the x input of the current mouse pos
*        y - the y of the current mouse pos
*
* OUTPUT: BOOL - True if in bounds, false otherwise
*
* NOTE: the function uses row as well but I have that saved for both buttons in BOX_ROW
*/
static BOOL on_button (INT16 col, INT16 x, INT16 y);

static BOOL on_button (INT16 col, INT16 x, INT16 y) {
    if ( x < col + BOX_WIDTH && x >= col
        && y < BOX_ROW + BOX_HEIGHT && y >= BOX_ROW) {
            return TRUE;
        }
    else {
        return FALSE;
    }


}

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
    UINT8 old_mb;
    UINT8 cur_mb;
    char key;

    draw_menu(base, select);

    oldx = mouse_x();
    oldy = mouse_y();
    draw_pointer(base, oldx, oldy);
    old_mb = mouse_buttons();

    while(TRUE) { /* loop until game is quit or started by returning */
        /* mouse movement */
        if (oldx != mouse_x() || oldy != mouse_y()) {
            draw_pointer(base, oldx, oldy);
            oldx = mouse_x();
            oldy = mouse_y();
            draw_pointer(base, oldx, oldy);
        }

        /* New mouse button press */
        cur_mb = mouse_buttons();

        /* actions on click*/
        if ((cur_mb & MOUSE_LEFT) && !(old_mb & MOUSE_LEFT)) {
            if (on_button(PLAY_COL, oldx, oldy)) {
                select = 1 - select;
                draw_menu(base,select);
                draw_pointer(base, oldx, oldy);
                old_mb = cur_mb;
                return select;
            }
            if (on_button(QUIT_COL, oldx, oldy)) {
                select = 1 - select;
                draw_menu(base,select);
                draw_pointer(base, oldx, oldy);
                old_mb = cur_mb;
                return select;
            }
        }

        /* inputs on the home screen */
        if(has_input()) {
            key = get_input();
            switch(key) {
                case K_A: /* I am doing two switches here to simplify adding a third option for 2p later*/
                    select = 1 - select;
                    draw_menu(base,select);
                    draw_pointer(base, oldx, oldy);
                    break;
                case K_D:
                    select = 1 - select;
                    draw_menu(base,select);
                    draw_pointer(base, oldx, oldy);
                    break;
                case K_ENTER:
                    return select;
            }
        }
    }
}
