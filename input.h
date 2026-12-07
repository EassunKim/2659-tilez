#ifndef INPUT_H
#define INPUT_H

/*------------------------------------------------------------
* File: input.h
*
* PURPOSE: IKBD device driver: keyboard scancode buffer and mouse state
*
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Matthew Kim
*------------------------------------------------------------*/
#include "types.h"

/* Key scan codes */
#define K_W 0x11
#define K_A 0x1E
#define K_S 0x1F
#define K_D 0x20
#define K_Q 0x10
#define K_ENTER 0x1C
#define K_SPACE 0x39

#define MOUSE_LEFT 0x02
#define MOUSE_RIGHT 0x01


/*----- Function: has_input -----
* PURPOSE: checks the keyboard buffer filled by the IKBD ISR
*
* INPUT: NONE
*
* OUTPUT: BOOL - True if there is an input waiting
*/
BOOL has_input(void);


/*----- Function: get_input -----
* PURPOSE: removes and returns the oldest scancode from the buffer filled by the IKBD ISR
*
* INPUT: NONE
*
* OUTPUT: Returns the scancode of the input, or 0 if there is no input
*/
UINT8 get_input(void);


/*----- Function: mouse_x-----
* PURPOSE: Gives the x position of the mouse
*
* INPUT: NONE
*
* OUTPUT: An INT16 value representing the x position of the mouse
*/
INT16 mouse_x(void);


/*----- Function: mouse_y-----
* PURPOSE: Gives the y position of the mouse
*
* INPUT: NONE
*
* OUTPUT: AN INT16 value representing the y position of the mouse
*/
INT16 mouse_y(void);


/*----- Function: mouse_buttons -----
* PURPOSE: Provides a bitmask to test the state of both mouse buttons
*
* INPUT: NONE
*
* OUTPUT: A UINT8 value representing the state of the mouse buttons
*/
UINT8 mouse_buttons(void);


/*----- Function: ikbd_on -----
* PURPOSE: turn on this custom ikbd input in place of TOS's
*
* INPUT: NONE
*
* OUTPUT: NONE
*
* NOTE: Assumes running in supervisor mode, and that the ikbd is not already on.
*/
void ikbd_on(void);


/*----- Function: ikbd_off -----
* PURPOSE: Reenables the TOS ikbd input in place of this custom one
*
* INPUT: NONE
*
* OUTPUT: NONE
*
* NOTE: Assumes running in supervisor mode
*       must be called before the program exits or the TOS ikbd will be left disabled
*/
void ikbd_off(void);

#endif