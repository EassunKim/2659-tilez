#include "vbl.h"
#include "events.h"
#include "music.h"

volatile BOOL render_request = FALSE;
static Model *game_model;

void vbl_set_model(Model *model){
    game_model = model;
}
void do_VBL_ISR(void){
    update_music(1);

    synch_req(game_model);
    synch_tick(game_model);
    cond_check(game_model);

    render_request = TRUE;
}

Vector install_vector(int num, Vector vector) {
    Vector orig;
    Vector *vectp = ( Vector *)((long)num << 2 );
   
    orig = *vectp;
    *vectp = vector;

    return orig;
}
