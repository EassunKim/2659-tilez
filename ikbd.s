;------------------------------------------------------------
; File: ikbd.s
;
; PURPOSE: Contains the required assembly code to implement ikbd_isr 
;
; Course:  COMP 2659
; Team Members: Matthew Kim, Ujjwal Bhandari
; Author: Matthew Kim
;------------------------------------------------------------



        xdef    _ikbd_isr
        xref    _do_ikbd

;----- Function: ikbd_isr -----
; PURPOSE: serves as the entry point for IKBD intterrupts and calls do_ikbd from input.c
;
; INPUT: NONE
;
; OUTPUT: NONE
;
; NOTES: Installed by ikbd_on in input.c
_ikbd_isr:
        movem.l d0-d2/a0-a2,-(sp)
        jsr     _do_ikbd
        movem.l (sp)+,d0-d2/a0-a2
        bclr.b  #6,$FFFFFA11            ;clear the in-service bit for the ikbd interrupt
        rte
        