#ifndef VBL_H
#define VBL_H

#include "types.h"
#include "model.h"

typedef void (*Vector)(void);

extern volatile BOOL render_request;

void vbl_isr(void);

void do_VBL_ISR(void);

void vbl_set_model(Model *model);

Vector install_vector(int num, Vector vector);

UINT16 mask_vbl(void);

void restore_interrupts(UINT16 old_sr);

#endif