/*------------------------------------------------------------
* File: vbl.c
*
* PURPOSE: Handles vertical blank interrupts to organize game events, music, 
*           and render requests. Gives functionality in installing and restoring 
*          interrupt vectors.
*
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Ujjwal Bhandari
*------------------------------------------------------------*/

#include "vbl.h"
#include "events.h"
#include "music.h"

volatile BOOL render_request = FALSE; 
static Model *game_model;

/*----- Function: vbl_set_model -----
 * PURPOSE: Provides the VBL ISR with access to the game model
 *          

 * INPUT: model - pointer to the active game model.
 *
 * OUTPUT: NONE
 *
 */
void vbl_set_model(Model *model){
    game_model = model;
}

/*----- Function: do_vbl_isr -----
 * PURPOSE: Updates music, processes game events and sets the render
 *          request flag for the main game loop.
 *          
 * INPUT: NONE
 *
 * OUTPUT: NONE
 *
 */
void do_vbl_isr(void){

    /*Update music by one clock tick*/
    update_music(1);

    /*Process synchronous and conditional events*/
    synch_req(game_model);
    synch_tick(game_model);
    cond_check(game_model);

    render_request = TRUE;
}

/*----- Function: install_vector -----
 * PURPOSE: Routine which replaces a TOS ISR with a custom ISR
 *
 * INPUT: num     - interrupt vector number.
 *        vector  - address of the new ISR.
 *
 * OUTPUT: previous interrupt vector
 *
 */
Vector install_vector(int num, Vector vector) {
    Vector orig;

    /*Calculate the address of the interrupt vector*/
    Vector *vectp = ( Vector *)((long)num << 2 );
   
    /* Save the original vector and install the new one */
    orig = *vectp;
    *vectp = vector;

    /*return the original for restoration*/
    return orig;
}
