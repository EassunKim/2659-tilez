#include <osbind.h>
#include "raster.h"

void set_video_base_asm(UINT16 *base);

UINT16 *get_video_base(void){
   
    UINT32 address;

    volatile UINT8 *vid_high = (volatile UINT8 *) 0xFF8201;
    volatile UINT8 *vid_mid = (volatile UINT8 *) 0xFF8203;

    

    address = ((UINT32)*vid_high << 16) |
              ((UINT32)*vid_mid << 8  );



    return (UINT16 *) address;
}

void set_video_base(UINT16 *base){
    
    set_video_base_asm(base);
    

}

