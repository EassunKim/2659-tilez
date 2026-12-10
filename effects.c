#include "effects.h"
#include "types.h"
#include "psg.h"

#define CHANNEL_C 2 /* channel C will be used for effects */
#define ENABLE_ENVELOPE 0x10 

#define ON 1
#define OFF 0

/* Envelope Shapes */
#define DECAY 0x00

/* Tuning and Sustain */
#define MOVE_TUNING 100
#define MOVE_SUSTAIN 0x0300

#define FIRE_NOISE 30 /* using noise, to use noise, and to get a deep sound*/
#define FIRE_SUSTAIN 0x1800

/* Slip noise and sustain*/
#define SLIP_NOISE 5
#define SLIP_SUSTAIN 0x0800

/* Win tuning and sustain*/
#define WIN_TUNING 80
#define WIN_SUSTAIN 0x2000

/*Turn noise and sustain*/
#define TURN_NOISE  12
#define TURN_SUSTAIN 0x0100

void play_turn(void) {
    set_noise(TURN_NOISE);
    enable_channel(CHANNEL_C, OFF, ON);
    set_volume(CHANNEL_C,ENABLE_ENVELOPE);
    set_envelope(DECAY, TURN_SUSTAIN);
}


void play_win(void) {
    set_tone(CHANNEL_C, WIN_TUNING);
    enable_channel(CHANNEL_C, ON, OFF);
    set_volume(CHANNEL_C,ENABLE_ENVELOPE);
    set_envelope(DECAY, WIN_SUSTAIN);
}

void play_slip(void) {
    set_noise(SLIP_NOISE);
    enable_channel(CHANNEL_C, OFF, ON);
    set_volume(CHANNEL_C,ENABLE_ENVELOPE);
    set_envelope(DECAY, SLIP_SUSTAIN);
}

void play_move(void) {
    set_tone(CHANNEL_C,MOVE_TUNING);
    enable_channel(CHANNEL_C, ON, OFF);
    set_volume(CHANNEL_C,ENABLE_ENVELOPE);
    set_envelope(DECAY, MOVE_SUSTAIN);
}

void play_fire(void) {
    set_noise(FIRE_NOISE);
    enable_channel(CHANNEL_C, OFF, ON);
    set_volume(CHANNEL_C,ENABLE_ENVELOPE);
    set_envelope(DECAY, FIRE_SUSTAIN);
}