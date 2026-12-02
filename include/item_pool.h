#ifndef DDPDOJ_ITEM_POOL_H
#define DDPDOJ_ITEM_POOL_H

#include "layout_check.h"
#include "pickup_effect.h"

typedef struct {
    union {
        Entity entity;
        CollectedPickupEntity collected;
    };
    /* 0x20 */ u8 other_20[0x20];
} ItemPoolSlot;

enum {
    ITEM_POWERUP_COUNT = 8,
    ITEM_MAX_POWERUP_COUNT = 2,
    ITEM_BOMB_COUNT = 2,
    ITEM_P1_HYPER_COUNT = 6,
    ITEM_P2_HYPER_COUNT = 6,
    ITEM_EXTEND_COUNT = 1,

    ITEM_POWERUP_FIRST = 0,
    ITEM_MAX_POWERUP_FIRST = ITEM_POWERUP_FIRST + ITEM_POWERUP_COUNT,
    ITEM_BOMB_FIRST = ITEM_MAX_POWERUP_FIRST + ITEM_MAX_POWERUP_COUNT,
    ITEM_P1_HYPER_FIRST = ITEM_BOMB_FIRST + ITEM_BOMB_COUNT,
    ITEM_P2_HYPER_FIRST = ITEM_P1_HYPER_FIRST + ITEM_P1_HYPER_COUNT,
    ITEM_EXTEND_SLOT = ITEM_P2_HYPER_FIRST + ITEM_P2_HYPER_COUNT,
    ITEM_SLOT_COUNT = ITEM_EXTEND_SLOT + ITEM_EXTEND_COUNT
};

extern ItemPoolSlot g_item_slots[ITEM_SLOT_COUNT];

LAYOUT_ASSERT(sizeof(ItemPoolSlot) == 0x40, "pickup slot stride");
LAYOUT_ASSERT(LAYOUT_OFFSET(ItemPoolSlot, entity.y) == sizeof(Field16), "pickup collision start");
LAYOUT_ASSERT(sizeof(g_item_slots) == 0x640, "pickup savestate size");

#endif
