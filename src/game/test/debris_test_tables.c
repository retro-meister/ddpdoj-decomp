#include "ground_enemy_data.h"
/* Tables of the debris debug enemy. */
#include "common.h"

GroundSingleEntityInit g_debris_test_entities = {
    {
        {0x8000, -512, -512, 0, 0x00EB, 0x0210, 0, 0, 0, 0, 0, 0x1000, 0, 0},
    },
};

u16 g_debris_test_state[4] = {
    0x0000, 0x0004, 0x0000, 0x0000,
};
