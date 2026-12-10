/*------------------------------------------------------------
* File: music.c
*
* PURPOSE: Plays the looping main theme and stores that main theme
*
* Course:  COMP 2659
* Team Members: Matthew Kim, Ujjwal Bhandari
* Author: Matthew Kim
*------------------------------------------------------------*/





#include "music.h"
#include "psg.h"

#define CHANNEL 1 /* Our song takes channel A, as specified */
#define VOLUME 6

/* on/off for the registers */
#define ON 1 
#define OFF 0

/* notes used - referenced music note doc on d2l for octal values*/
/* Song written using https://musiclab.chromeexperiments.com/Song-Maker*/
#define NOTE_C3 01527 
#define NOTE_D3 01372   
#define NOTE_E3 01247 
#define NOTE_F3 01201  
#define NOTE_G3 01073  
#define NOTE_A3 0774   
#define NOTE_B3 0705 
#define REST 0000

/* timings - arbitrary tempo, but using idea of quarter note, eighth etc. */
#define QUARTER 32
#define EIGHTH 16
#define SIXTEENTH 8
#define HALF 64

/* Note Struct */
typedef struct {
    UINT16 tuning;
    UINT8 duration;
} Note;

/* Main theme */
static const Note main_theme[] = {
    {NOTE_C3, EIGHTH},
    {NOTE_D3, EIGHTH},
    {NOTE_E3, EIGHTH},
    {NOTE_F3, EIGHTH},
    {NOTE_G3, EIGHTH},
    {REST, EIGHTH},
    {NOTE_G3, EIGHTH},
    {REST, EIGHTH},
    {NOTE_G3, EIGHTH},
    {NOTE_A3, EIGHTH},
    {NOTE_B3, EIGHTH},
    {REST, EIGHTH},
    {NOTE_G3, EIGHTH},
    {REST, EIGHTH},
    {REST, EIGHTH},
    {REST, EIGHTH},
    {NOTE_B3, EIGHTH},
    {NOTE_A3, EIGHTH},
    {NOTE_G3, EIGHTH},
    {NOTE_F3, EIGHTH},
    {NOTE_E3, EIGHTH},
    {REST, EIGHTH},
    {REST, EIGHTH},
    {REST, EIGHTH},
    {NOTE_A3, EIGHTH},
    {NOTE_G3, EIGHTH},
    {NOTE_F3, EIGHTH},
    {NOTE_E3, EIGHTH},
    {NOTE_D3, EIGHTH},
    {REST, EIGHTH},
    {NOTE_D3, EIGHTH},
    {REST, EIGHTH},

};

/* trackers for the song used by both functions*/
static UINT8 cur_note;
static UINT32 time;

/* taking the total song size and dividing by the size of a note*/
#define SONG_LENGTH (sizeof(main_theme) / sizeof(main_theme[0])) 


void start_music(void) {
    /* reset trackers */
    cur_note = 0;
    time = 0;

    /*start at main theme first note*/
    set_tone(CHANNEL, main_theme[0].tuning);
    enable_channel(CHANNEL, ON, OFF);    
    set_volume(CHANNEL, VOLUME);
}

void update_music(UINT32 ticks) {
    /* how long has it been, and check if we need to update the note*/
    time += ticks;
    if (time >= main_theme[cur_note].duration) {
        time = 0;
        cur_note += 1;
        if (cur_note >= SONG_LENGTH) {
            cur_note = 0;
        }
        if (main_theme[cur_note].tuning == REST) { /* using volyme = 0 to set the rest in the main theme*/
            set_volume(CHANNEL, 0); 
        } else {
            set_tone(CHANNEL, main_theme[cur_note].tuning);
            set_volume(CHANNEL, VOLUME); 
        }
    }
}