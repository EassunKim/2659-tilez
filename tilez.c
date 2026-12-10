/*------------------------------------------------------------
* File: tilez.c
*
* PURPOSE: The main game module of our game TileZ
*
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Matthew, Ujjwal
*------------------------------------------------------------*/

#include <osbind.h> 
#include "input.h"
#include "model.h"
#include "renderer.h"
#include "events.h"
#include "music.h"
#include "psg.h"
#include "splash.h"
#include "splashbg.h"
#include "raster.h"
#include "vbl.h"
#include "effects.h"

/*Screen buffer size amd memory alignment*/
#define SCREEN_SIZE 32000
#define SCREEN_ALIGN 256

/*Allocated memory for back buffer*/
static UINT8 screen_memory[SCREEN_SIZE + SCREEN_ALIGN - 1];

/*Model snapshots for each screen buffer*/
static Model screen_models[2];

/*Screen buffer poiner and their model snapshots*/
typedef struct {
    UINT8 *front;
    UINT8 *back;
    UINT8 *original;
    Model *front_snapshot;
    Model *back_snapshot;
} ScreenBuffers;


/*----- Function: init_buffers-----
* PURPOSE: Initializes front and back screen buffers, and their snapshots
*          
*
* INPUT:   buffers  - Screen buffer structure being initalized
*          model    - Current game model
*
* OUTPUT:  Initializes both buffers and their snapshots
*
* ASSUMPTIONS: Screen memory large enough for alignment
*/
static void init_buffers(ScreenBuffers *buffers, const Model *model){
    UINT32 address;

    /*Save original screen buffer*/
    buffers->original = (UINT8 *)get_video_base();

    /*Align back buffer to a 256 byte boundary*/
    address = (UINT32)screen_memory;
    address = (address + 255) & 0xFFFFFF00UL;

    buffers->front = buffers->original;
    buffers->back = (UINT8 *)address;

    
    /*Model snapshot for each buffer*/
    buffers->front_snapshot = &screen_models[0];
    buffers->back_snapshot = &screen_models[1];

    /*render initial game state to both buffers */
    render(model, buffers->front);
    render(model, buffers->back);

    /*Store initial model state for buffers*/
    *buffers->front_snapshot = *model;
    *buffers->back_snapshot = *model;
}




/*----- Function: flip_buffers-----
* PURPOSE: Switches front/back buffers and their model snapshots
*          
*
* INPUT:   buffers  - Screen buffer structure being updated
*
* OUTPUT:  Updated buffers and snapshot pointers
*
* ASSUMPTIONS: Both screens initialized
*/
static void flip_buffers(ScreenBuffers *buffers){
    UINT8 *temp;
    Model *temp_snapshot;

    /* Schedule page flip for next vertical blank*/
    set_video_base((UINT16 *)buffers->back); 

    /*Swap the front/back buffer pointers*/
    temp = buffers->front;
    buffers->front = buffers->back;
    buffers->back = temp;

    /*Swap their model snapshots*/
    temp_snapshot = buffers->front_snapshot;
    buffers->front_snapshot = buffers->back_snapshot;
    buffers->back_snapshot = temp_snapshot;
}

/*----- Function: restore_screen -----
* PURPOSE: Restores the original frame buffer before exiting the game
*
* INPUT: buffers - Screen buffer structure containing the original screen address
*
* OUTPUT: Restores the original frame buffer
*/
static void restore_screen(ScreenBuffers *buffers){

    set_video_base((UINT16 *)buffers->original); 

    render_request = FALSE;

    /*wait for vertical blank*/
    while (render_request == FALSE){
    }

}


/*----- Function: use_input -----
* PURPOSE: take an input from the user and updates it based on that for movement
*
* INPUT: model - the model to update
         input - a character input from the user to apply
*
* OUTPUT: BOOL - TRUE if the input was applied, FALSE otherwise
*/
static BOOL use_input(Model *model, char input) {
    switch (input) {
        case K_W: 
        asynch_forward(model);
        break;
        case K_A: 
        asynch_rotate_left(model);
        break;
        case K_D: 
        asynch_rotate_right(model);
        break;
        case K_S: 
        asynch_turn_around(model);
        break;
        case K_Q: 
        return TRUE; /*used as a "quit" to break the loop*/
    }
    return FALSE;
}
/*----- Function: process_input -----
* PURPOSE: Retrieves, then processes pending input.
*
* INPUT: model - pointer to the active game model
*
* OUTPUT: TRUE if user attempts to quit, otherwise it is false.
*/

static BOOL process_input(Model *model){
    int old_ipl;
    BOOL quit;
    char input;

    input = get_input();

    /* Mask VBL interrupts while processing input*/
    old_ipl = set_ipl(4);
    quit = use_input(model, input);
    set_ipl(old_ipl);

    return quit;
}
/*----- Function: render_frame -----
* PURPOSE: Renders updated frame to the back buffer and schedules a flip
*
* INPUT: model - pointer to the active game model
*        buffers - pointer to the screen buffers.
*
* OUTPUT: NONE
*/
static void render_frame(Model *model, ScreenBuffers *buffers){
    static Model frame_model; 
    int old_ipl;

    /*Mask VBL interruprs while copying game model*/
    old_ipl = set_ipl(4);
    frame_model = *model;
    set_ipl(old_ipl);

    /*render changes to back buffer*/
    render_changes(&frame_model, buffers->back_snapshot, buffers->back); 

    /*Save model snapshot and schedule flip*/
    *buffers->back_snapshot = frame_model; 
    flip_buffers(buffers);
    render_request = FALSE;
}

/*----- Function: game_over-----
* PURPOSE:Ends the game by printing a "you win" screen and stopping music
*          
*
* INPUT:   base - the screen buffer to clear
*
* OUTPUT: none
*/
static void game_over(UINT8 *base) {
    stop_sound();
    clear_screen((UINT32 *)base);

    plot_string(base, 190, 280, "YOU WIN!");
    plot_string(base, 230, 280, "Press Q to Quit");

    play_win();

    while(has_input()) {
        get_input();
    }

    while(get_input() != K_Q) {
    }

    return;

}
/*----- Function: play_helper -----
* PURPOSE: helper function for play to comply with 30 line limit. This is the input handlgin part of the 
           loop that will handle input, renders based on the VBL and loads the next level when one is com-
           plete. 
*
* INPUT: model - the game model already loaded by main
         buffers - the screen buffers already loaded by main.
*
* OUTPUT: BOOL - TRUE if every level was completed
*/
static BOOL play_helper(Model *model, ScreenBuffers*buffers) {
    int old_ipl;
    BOOL quit = FALSE; 
    BOOL won = FALSE;

    while (quit == FALSE) {
        if (has_input()) 
            quit = process_input(model);
        /* Render when requested by the VBL*/
        if (render_request && !quit) {
            render_frame(model, buffers);
        }
        if (!quit) {
            old_ipl = set_ipl(4);
            /* check level completeness, and if last level has been completed */
            if (model->level_complete) {
                if (model->level_select + 1 < LEVELS) {
                    model_load_level(model, model->level_select + 1);
                } else {
                    won = TRUE;
                    quit = TRUE;
                }
            }
            set_ipl(old_ipl);
        }
    }
    return won;
}

/*----- Function: play -----
* PURPOSE: the main game loop for tilez
*
* INPUT: None
*
* OUTPUT: returns 0 after the loop
*/
static int play(void) {
    int old_ipl;
    static Model model;
    static ScreenBuffers buffers;
    Vector orig_vector;
    BOOL won;

    model_load_level(&model, 0);
    start_music();
    old_ipl = set_ipl(4);
    vbl_set_model(&model);

    render_request = FALSE;
    orig_vector = install_vector(28, vbl_isr);

    init_buffers(&buffers, &model);
    set_ipl(old_ipl);

    won = play_helper(&model, &buffers);

    /* Restore original screen and interrupt vector before exit*/
    restore_screen(&buffers); 
    install_vector(28, orig_vector);
    stop_sound();

    if (won){
        game_over(buffers.original);
    }
    return 0;
}


/*----- Function: main -----
* PURPOSE: the main tilez function. Will call the splash screen in then play the game if the
           user inputs to.
*
* INPUT: None
*
* OUTPUT: returns 0 after the loop, upon game completion or splash screen quit
*/
int main(void) {
    UINT8 select;
    long old_ssp = Super(0);
    ikbd_on();
    select  = splash_screen((UINT8 *)get_video_base());
    if (select == SPLASH_PLAY) {
        play();
    } 
    ikbd_off();
    Super(old_ssp);
    return 0;
}
