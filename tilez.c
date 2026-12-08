/*------------------------------------------------------------
* File: tilez.c
*
* PURPOSE: The main game module of our game TileZ
*
* NOTES:  This is for the checkpoint 3 submission. It will contain the main game loop and 
*          double buffering.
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


/*----- Function: get_time -----
* PURPOSE: Retrieves the current time from the system timer
*
* INPUT: None
*
* OUTPUT: The current time value
*/
static UINT32 get_time(void) {
    long* timer_add = (long *)0x462;
    long time_val = *(long *)timer_add;

    return time_val;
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
    UINT32 time_before;
    UINT8 *temp;
    Model *temp_snapshot;

    time_before = get_time();

    set_video_base((UINT16 *)buffers->back); 

    /* wait for vertical blank*/
    while (get_time() == time_before){
    }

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
* OUTPUT: Restores the original fram buffer
*/
static void restore_screen(ScreenBuffers *buffers){

    UINT32 time_before = get_time();

    set_video_base((UINT16 *)buffers->original); 

    while (get_time() == time_before){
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

static void game_over(UINT8 *base) {
    stop_sound();
    clear_screen((UINT32 *)base);

    plot_string(base, 190, 280, "YOU WIN!");
    plot_string(base, 230, 280, "Press Q to Quit");

    while(has_input()) {
        get_input();
    }

    while(get_input() != K_Q) {
    }

    return;





}

/*----- Function: play -----
* PURPOSE: the main game loop for tilez
*
* INPUT: None
*
* OUTPUT: returns 0 after the loop
*/
static int play(void) {
    static Model model;
    static ScreenBuffers buffers;
    BOOL quit = FALSE; /* will close the game */
    UINT32 time1, time2; /* The old/new time in the loop*/
    
    model_load_level(&model,model.level_select);
    init_buffers(&buffers, &model);

    start_music();
    
    time1 = get_time();
    while (quit == FALSE) {
        if (has_input()) 
            quit = use_input(&model, get_input());
        time2 = get_time();

        if (time1 != time2) {
            synch_req(&model);
            synch_tick(&model);
            cond_check(&model);
            
            render_changes(&model, buffers.back_snapshot, buffers.back); /*render changes to back buffer*/
            *buffers.back_snapshot = model; /*Save model states and flip buffers*/
            flip_buffers(&buffers);

            update_music(time2 - time1);
            time1 = time2;
        }
        if (model.level_complete) {
            if (model.level_select + 1 < LEVELS) {
                model_load_level(&model,model.level_select + 1);
            } else {
                game_over(buffers.front);
                quit = TRUE;
            }
        }
    }
    stop_sound();
    restore_screen(&buffers); /*restore original screen before exit*/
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
