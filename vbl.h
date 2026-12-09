#ifndef VBL_H
#define VBL_H
/*------------------------------------------------------------
* File: vbl.h
*
* PURPOSE: Provides prototypes, type definitions and sharaed
*          variable declarations for the VBL module.
*
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Ujjwal Bhandari
*------------------------------------------------------------*/



#include "types.h"
#include "model.h"

typedef void (*Vector)(void);

extern volatile BOOL render_request;
/*----- Function: vbl_isr -----
 * PURPOSE: Serves as the entry point for VBL interrupts and calls 
 *          do_vbl_isr from vbl.c.
 *
 * INPUT: NONE
 *
 * OUTPUT: NONE
 *
 * NOTES: Implemented in vbl_asm.s.
 */
void vbl_isr(void);

/*----- Function: do_vbl_isr -----
 * PURPOSE: Updates music, processes game events and sets the render
 *          request flag for the main game loop.
 *          
 * INPUT: NONE
 *
 * OUTPUT: NONE
 *
 */
void do_vbl_isr(void);

/*----- Function: vbl_set_model -----
 * PURPOSE: Provides the VBL ISR with access to the game model
 *          

 * INPUT: model - pointer to the active game model.
 *
 * OUTPUT: NONE
 *
 */
void vbl_set_model(Model *model);

/*----- Function: install_vector -----
 * PURPOSE: Routine which replaces a TOS ISR with a custom ISR
 *
 * INPUT: num     - interrupt vector number.
 *        vector  - address of the new ISR.
 *
 * OUTPUT: previous interrupt vector
 *
 */
Vector install_vector(int num, Vector vector);

/*----- Function: set_ipl -----
 * PURPOSE: Sets the input priority max to protect critical sections
 *
 * INPUT: mask - new interrupt priority level
 *
 * OUTPUT: Previous interrupt priority level.
 *
 * NOTES: Implemented in vbl_asm.s. 
 */

int set_ipl(int mask);

#endif