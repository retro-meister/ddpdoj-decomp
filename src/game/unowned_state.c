/* Three small variables whose unit is not known. They follow the splash unit's run in the block of the units'
   global variables, which runs against the order of the code, so their unit lies before the splash unit. */
#include "common.h"

/* .sbss (the compiler lays these out in reverse) */
u32 g_saved_wreck_spawn_d0;
s32 g_p1_ship_palette_override;
s32 g_p2_ship_palette_override;
