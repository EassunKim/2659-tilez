        xdef    _vbl_isr
        xdef    _mask_vbl
        xdef    _restore_interrupts
        xref    _do_VBL_ISR

_vbl_isr:
        movem.l d0-d2/a0-a2,-(sp)
        jsr     _do_VBL_ISR
        movem.l (sp)+,d0-d2/a0-a2
        rte

_mask_vbl:
        move.w  sr,d0
        andi.w  #$F8FF,sr
        ori.w   #$0400,sr
        rts

_restore_interrupts:
        move.w  4(sp),sr
        rts
