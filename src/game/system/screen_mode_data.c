/* The screen mode; owner assumed. */
#include "common.h"

u16 g_screen_mode[2] = {
    0x0003, 0x0000,
};

#include "pc_frame_regions.h"

PC_FRAME_GROUP(pc_screen_mode_regions)
    PC_FRAME_REGION(g_screen_mode)
PC_FRAME_GROUP_END
