#ifndef DDPDOJ_WRECK_H
#define DDPDOJ_WRECK_H

#include "entity.h"
#include "game_address.h"

typedef struct {
    union {
        Entity entity;
        struct {
            u8 sprite_header[0x10];
            Field16 frame_offset;
            u16 last_frame_offset;
            PackedGameAddress frames;
            Field16 other_18; /* 0x18 */
            /* 0x1A */ u16 unused_1A;
            u16 attributes;
            u8 entity_layer, draw_layer;
        } animation;
    };
    Field16 minimum_y;
    /* 0x22 */ u8 unused_22[14];
} WreckSlot;

typedef struct {
    u16 active;
    u16 same_column_remaining;
    u16 loop_wrecks_remaining;
    /* 0x06 */ u16 unused_06[5];
} WreckCounts;

typedef struct {
    WreckSlot slots[30];
    WreckCounts counts;
} WreckPool;

extern WreckPool g_wreck_pool;

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(WreckSlot) == 0x30, "wreck slot stride");
_Static_assert(offsetof(WreckPool, counts) == 0x5A0, "wreck count follows slots");
_Static_assert(sizeof(WreckPool) == 0x5B0, "wreck savestate extent");
#endif

#define WRECK(pointer) ((WreckSlot *)(pointer))
#endif
