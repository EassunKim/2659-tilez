/*------------------------------------------------------------
 * File: raster.c
 *
 * PURPOSE: Provides a function for retrieving the video base address 
 *
 * Team Members: Mohamad, Ujjwal, Matthew
 * Author: Ujjwal
 *------------------------------------------------------------*/


#include <osbind.h>
#include "raster.h"

/*----- Function: get_video_base -----
 * PURPOSE: Retrieves the current frame buffer address
 *
 * INPUT: NONE
 *
 * OUTPUT: NONE
 *
 * NOTES: Implemented in vbl_asm.s.
 */

UINT16 *get_video_base(void){
   
    UINT32 address;

    volatile UINT8 *vid_high = (volatile UINT8 *) 0xFF8201;
    volatile UINT8 *vid_mid = (volatile UINT8 *) 0xFF8203;

    /* Combine high and middle bytes*/
    address = ((UINT32)*vid_high << 16) |
              ((UINT32)*vid_mid << 8  );

    return (UINT16 *) address;
}
