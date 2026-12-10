;------------------------------------------------------------
; File: ikbd.s
;
; PURPOSE: Implements the VBL interrupt routine and provides a function
;          to set the interrupr priority mask for protecting critical sections.
;
; Course:  COMP 2659
; Team Members: Matthew Kim, Ujjwal Bhandari
; Author: Ujjwal Bhandari
;------------------------------------------------------------

        xdef    _vbl_isr
        xdef    _set_ipl
        xref    _do_vbl_isr

;----- Function: vbl_isr -----
; PURPOSE: Serves as the entry point for VBL interrupts and calls 
;          do_vbl_isr from vbl.c.
;
; INPUT: NONE
;
; OUTPUT: NONE
;
; NOTES: Implemented in vbl_asm.s.
;
_vbl_isr:
        movem.l d0-d2/a0-a2,-(sp) 
        jsr     _do_vbl_isr       ; call the C helper
        movem.l (sp)+,d0-d2/a0-a2       
        rte

;----- Function: set_ipl -----
; PURPOSE: Sets the input priority max to protect critical sections
;
; INPUT: mask - new interrupt priority level
;
; OUTPUT: Previous interrupt priority level.
;
; NOTES: Implemented in vbl_asm.s. 


_set_ipl:
        move.w  sr,d0
        move.w  d0,-(sp)        ; place orig. sr on stack

        lsr.w   #8,d0           ; will return orig. ipl
        and.w   #$0007,d0       ; in d0

        andi.w  #$F8FF,(sp)
        move.w  d1,-(sp)
        move.w  8(sp),d1        ; place new ipl in d1
        lsl.w   #8,d1
        and.w   #$0700,d1
        or.w    d1,2(sp)        ; insert it into sr on stack
        move.w  (sp)+,d1

        rte