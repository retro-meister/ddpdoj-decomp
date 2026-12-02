#ifndef DDPDOJ_DIRECTION_VECTOR_H
#define DDPDOJ_DIRECTION_VECTOR_H

#include "types.h"

typedef struct {
    u16 y;
    u16 x;
} DirectionVector;

extern DirectionVector quadrant_velocity[];
void direction_between(void);

#ifdef DDPDOJ_PC
#define QUADRANT_VELOCITY_X(offset) (((DirectionVector *)((u8 *)quadrant_velocity + (offset)))->x)
#else
/* These routines load the horizontal component from its own linker address. */
extern u8 quadrant_velocity_x[];
#define QUADRANT_VELOCITY_X(offset) (*(u16 *)(quadrant_velocity_x + (offset)))
#endif

#endif
