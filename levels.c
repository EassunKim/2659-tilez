
/*------------------------------------------------------------
* File: levels.c
*
* PURPOSE: Implements the functions from levels.h
           Holds the arrays of level data for our levels
*
* NOTES:   As of 11/25 checkpoint 4 - Placeholder level is still the main one.
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Matthew
*------------------------------------------------------------*/

#include <stddef.h>
#include "levels.h"



/*level 1: Maze path finding */
static const wallInfo level0_walls[] = { {1,3, SOUTH}, {2,3, NORTH}, {2,3, SOUTH}, {3,3, NORTH}, {3,3, SOUTH}, {4,3, NORTH}, {5,3, NORTH}, {5,3, WEST}, {6,3, NORTH}, {6,3, EAST}, {6,3, WEST}, {5,4, SOUTH}, {5,4, WEST}, {6,4, SOUTH}, {6,4, WEST}, {7,4, NORTH}, {7,4, EAST}, {7,4, SOUTH}, {1,5, NORTH}, {1,5, EAST}, {3,5, NORTH}, {3,5, WEST}, {4,5, NORTH}, {4,5, SOUTH}, {5,5, SOUTH}, {6,5, EAST}, {6,5, SOUTH}, {1,6, EAST}, {3,6, EAST}, {3,6, WEST}, {7,6, EAST}, {8,6, NORTH}, {8,6, SOUTH}, {1,7, EAST}, {3,7, EAST}, {3,7, SOUTH}, {3,7, WEST}, {5,7, NORTH}, {5,7, SOUTH}, {5,7, WEST}, {6,7, NORTH}, {6,7, EAST}, {6,7, SOUTH}, {7,7, SOUTH} };

/* level 2: Desync teach */
static const wallInfo level1_walls[] = { {2,2, EAST}, {4,2, WEST}, {5,2, EAST}, {7,2, WEST}, {2,3, EAST}, {4,3, WEST}, {5,3, EAST}, {7,3, WEST}, {4,4, WEST}, {5,4, EAST}, {7,4, NORTH}, {7,4, SOUTH}, {2,5, EAST}, {4,5, WEST}, {5,5, EAST}, {7,5, WEST}, {3,6, NORTH}, {5,6, EAST}, {7,6, WEST} };

/*level 3: The bridge */
/* No walls */

/* level 4: GG!*/
/* No walls */

static const Level levels[LEVELS] = {
    {
        {
            "          ",
            "          ",
            " G....... ",
            " .....F.. ",
            " F....... ",
            " ........ ",
            " ........ ",
            " ........ ",
            " ........ ",
            "          "
        },
        level0_walls,
        44,
        {6, 4, NORTH}, /*player spawn*/
        {1, 8, NORTH}  /*ally spawn*/
    },
    {
        {
            "          ",
            "          ",
            "  ......  ",
            "  ......  ",
            "  F....G  ",
            "  ......  ",
            "  ......  ",
            "          ",
            "          ",
            "          "
        },
        level1_walls,
        19,
        {3, 4, EAST}, /*player spawn*/
        {6, 4, WEST}  /*ally spawn*/
    },
        {
        {
            "          ",
            "          ",
            " ........ ",
            " .      . ",
            " .      . ",
            " S...G..S ",
            " .      . ",
            " .      . ",
            " FFFFFFFF ",
            "          "
        },
        NULL,
        0,
        {7, 5, EAST}, /*player spawn*/
        {1, 2, EAST}  /*ally spawn*/
    },
        {
        {
            "          ",
            "          ",
            "          ",
            " ... ... .",
            " .   .   .",
            " . . . G  ",
            " ... ... .",
            "          ",
            "          ",
            "          "
        },
        NULL,
        0,
        {1, 3, EAST}, /*player spawn*/
        {7, 3, WEST}  /*ally spawn*/
    }
};

/*----- Function: char_to_tile_type -----
* PURPOSE: translates our grid into the tile types for level making
*
* INPUT: c - c character that will be translated into a tile
*
* OUTPUT: an integer that corresponds to the tile type, see TILES in tiles.h
*
* NOTE:  will return void if a char is not in the legend, but a blank space is what is used as a void in the
*        actual level setup, (see levels above)
*/
static UINT8 char_to_tile_type(char c){
    switch (c)
    {
        case '.': return T_NORMAL;
        case 'F': return T_FIRE;
        case 'S': return T_SLIP;
        case 'G': return T_GOAL;
        default:  return T_VOID;
    }
}

const Level *level_get(UINT8 i) {
    const Level* cur;
    if (i < LEVELS) {
        cur = &levels[i];
        return cur;
    }
    return NULL;
}

/*----- Function: build_row-----
 PURPOSE:   A helper function for level_build_grid. Given a row of the level layout string, fills in one
            row of the grid

 INPUT:     row - The row string consisting of the tile indicators (F, ., , etc.)
            tiles - the row of tiles to initialize

 OUTPUT:    NONE
*/
static void build_row(const char *row, Tile row_tiles[GRID_WIDTH]) {
    UINT8 x;
    BOOL at_end = FALSE; /* flag to determine when at the end of the row*/

    for (x = 0; x < GRID_WIDTH; x++) {
        if (!at_end && row[x] == '\0') {
            at_end = TRUE;
        }

        /* all walls set to 0, apply_walls will always be called with this function*/
        if (at_end) {
            tile_init(&row_tiles[x], T_VOID, 0);
        }

        else {
            tile_init(&row_tiles[x], char_to_tile_type(row[x]), 0);
        }

    }
}

/*----- Function: apply_walls -----
 PURPOSE:   Helper function for A helper function for level_build_grid. Applys the needed walls for
            a level
 INPUT:     level - the level used to build the row
            grid - the grid to add walls to

 OUTPUT: NONE
*/
static void apply_walls(const Level *level, Tile grid[GRID_HEIGHT][GRID_WIDTH]) {
    UINT8 i;
    const wallInfo *wall;

    for (i = 0; i < level->wall_count; i++) {
        wall = &level->walls[i];
        tile_add_wall(&grid[wall->y][wall->x], wall->side); 
    }
}

void level_build_grid(const Level *lvl, Tile grid[GRID_HEIGHT][GRID_WIDTH]) {
    UINT8 y;

    for (y = 0; y<GRID_HEIGHT; y++) {
        build_row(lvl->rows[y], grid[y]);
    }

    apply_walls(lvl, grid);
}

