#ifndef DDPDOJ_SHOT_LIMITS_H
#define DDPDOJ_SHOT_LIMITS_H

#include "types.h"
#include "layout_check.h"

typedef struct {
    /* Adding this to the distance from the origin carries when outside the firing area. */
    u16 carry_addend;
    u16 origin;
} ShotLimitAxis;

LAYOUT_ASSERT(sizeof(ShotLimitAxis) == 4, "stage firing limit stride");
extern ShotLimitAxis shot_limits_y[8], shot_limits_x[8];
extern ShotLimitAxis shot_limits_y_second_loop[8], shot_limits_x_second_loop[8];

/* The zero offset reads the first word directly. Other offsets use a signed displacement. */
#define SHOT_LIMIT_WORD(table, offset) \
    ((offset) != 0 ? *(u16 *)((table) + ((s16)(offset) & ~1)) : *(u16 *)(table))

#endif
