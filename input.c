/*------------------------------------------------------------
* File: input.c
*
* PURPOSE: implement the custom ikbd functions outlined in input.h
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Matthew Kim
*------------------------------------------------------------*/

#include "input.h"

/* STEEM locatoins*/
#define IKBD_STATUS 0xFFFC00L
#define IKBD_DATA 0xFFFC02L
#define IKBD_MIDI 0xFFFC04L

#define IMRB 0xFFFA15L
#define ISRB 0xFFFA11L

#define IKBD_VECTOR 0x118L

#define IN_R 0x01
#define IKBD_INT 0x40
#define MIDI_OFF 0x15
#define MIDI_ON 0x95

/* waits */
#define WAIT_KEY 0
#define WAIT_MX 1
#define WAIT_MY 2

#define BUFFER_SIZE 256

/* mouse constants */
#define MOUSE_HEADER 0xF8
#define BUTTON_MASK 0x03
#define SCREENX 640
#define SCREENY 400
#define STARTX 320 /* starting cursor in the middle of the screen */
#define STARTY 200
#define BREAK_BIT 0x80

static volatile UINT8 ikbd_state;

static volatile UINT8 buffer[BUFFER_SIZE];
static volatile UINT16 head, tail, count;
static volatile INT16 mouse_xpos, mouse_ypos;
static volatile UINT8 mouse_btn;

typedef void (*Vector)(void);
static Vector old_vector;

void ikbd_isr(void);

/*----- Function: do_ikbd -----
* PURPOSE: Will take in one byte from the ikbd each time it is called and will update the mouse position and button state accordingly. 
*          If the byte is a key press, it will be added to the buffer.
*
* INPUT: NONE
*
* OUTPUT: NONE
*/
void do_ikbd(void) {
    UINT8 cur_byte;

    if ((*(volatile UINT8 *)IKBD_STATUS & IN_R) == 0) {
        return;
    }
    cur_byte = *(volatile UINT8 *)IKBD_DATA;

    switch(ikbd_state) {
        case WAIT_KEY:
            if (cur_byte >= MOUSE_HEADER) {
                mouse_btn = cur_byte & BUTTON_MASK;
                ikbd_state = WAIT_MX;
            }
            else if ((cur_byte & BREAK_BIT) == 0 && count < BUFFER_SIZE) {
                buffer[tail] = cur_byte;
                tail = (tail + 1) % BUFFER_SIZE;
                count++;
            }
            break;

        case WAIT_MX:
            mouse_xpos += (signed char)cur_byte;
            if (mouse_xpos < 0) {
                mouse_xpos = 0;
            }
            if (mouse_xpos > SCREENX-1) {
                mouse_xpos = SCREENX-1;
            }
            ikbd_state = WAIT_MY;
            break;

        case WAIT_MY:
            ikbd_state = WAIT_KEY;
            mouse_ypos += (signed char)cur_byte;
            if (mouse_ypos < 0) {
                mouse_ypos = 0;
            }
            if (mouse_ypos > SCREENY-1) {
                mouse_ypos = SCREENY-1;
            }
            break;

        default:
            ikbd_state = WAIT_KEY;
            break;
    }
}

BOOL has_input(void) {
    if (count > 0) {
        return TRUE;
    }
    return FALSE;
}

UINT8 get_input(void) {
    UINT8 scancode = 0;
    *(volatile UINT8 *)IMRB &= ~IKBD_INT;   
    if (count > 0) {
        scancode = buffer[head];
        head = (head + 1) % BUFFER_SIZE;
        count--;
    }
    *(volatile UINT8 *)IMRB |= IKBD_INT; 
    return scancode;
}

INT16 mouse_x(void) {
    return mouse_xpos;
}

INT16 mouse_y(void) {
    return mouse_ypos;
}

UINT8 mouse_buttons(void) {
    return mouse_btn;
}

void ikbd_on(void) {
    /* mask interrupt*/
    *(volatile UINT8 *)IMRB &= ~IKBD_INT; 

    /*install our new ikbd*/
    old_vector = *(Vector *)IKBD_VECTOR;
    *(Vector *)IKBD_VECTOR = ikbd_isr;
    *(volatile UINT8 *)IKBD_MIDI = MIDI_OFF;

    /* Clean start */
    head = tail = count = 0;
    mouse_xpos = STARTX;
    mouse_ypos = STARTY;
    ikbd_state = WAIT_KEY;
    mouse_btn = 0;

    /*unmask*/
    *(volatile UINT8 *)IMRB |= IKBD_INT; 
}

void ikbd_off(void) {
    *(volatile UINT8 *)IMRB &= ~IKBD_INT; 

    /* restore the original ikbd*/
    *(volatile UINT8 *)IKBD_MIDI = MIDI_ON;
    *(Vector *)IKBD_VECTOR = old_vector;

    *(volatile UINT8 *)IMRB |= IKBD_INT; 
}