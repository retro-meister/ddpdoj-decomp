#ifndef DDPDOJ_PLAYER_SLOT_H
#define DDPDOJ_PLAYER_SLOT_H

#include "layout_check.h"
#include "types.h"

typedef struct {
    u16 y, x;
} ShipSpawnPosition;

typedef struct {
    u16 state;
    u8 flags;
    /* 0x03 */ u8 other_03[3];
    u8 player;
    u8 loop;
    ShipSpawnPosition position;
} PlayerShipTask;

#define PLAYER_SHIP_TASK(pointer) ((PlayerShipTask *)(pointer))
LAYOUT_ASSERT(LAYOUT_OFFSET(PlayerShipTask, position) == 8, "ship task spawn position offset");

/* What a player's slot starts from. The start-up fill puts the address of the lives count in. */
typedef struct {
    /* 0x00 */ ShipSpawnPosition respawn_position;
    /* 0x04 */ ShipSpawnPosition start_position;
    /* 0x08 */ u16 task;
    /* 0x0A */ u16 player;
    /* 0x0C */ u16 lives[2];
} PlayerStart;

/* One player's slot of the game task. */
typedef struct {
    /* 0x00 */ u16 step;            /* index into player_slot_steps, 0: nothing to do */
    /* 0x02 */ u16 other_02;
    /* 0x04 */ u16 other_04;
    /* 0x06 */ u16 other_06;
    /* 0x08 */ u16 lives[2];
    /* 0x0C */ ShipSpawnPosition respawn_position;
    /* 0x10 */ ShipSpawnPosition start_position;
    /* 0x14 */ u16 task;
    /* 0x16 */ u8 player;
    /* 0x17 */ u8 unused_17;
    /* 0x18 */ u16 ship_task[2];
    /* 0x1C */ u16 join_select_task[2];
    /* 0x20 */ u16 continue_task[2];
} PlayerSlot;

typedef union {
    struct {
        PlayerSlot players[2];
        /* 0x48 */ u8 unused_48[8];
    } pair;
    u8 bytes[0x50];
} PlayerSlotStorage;

extern PlayerSlotStorage g_player_slots;

LAYOUT_ASSERT(sizeof(PlayerSlot) == 0x24, "player game-task slot stride");
LAYOUT_ASSERT(sizeof(PlayerSlotStorage) == 0x50, "saved player game-task slots");

#define PLAYER_SLOT(p) ((PlayerSlot *)(p))

extern PlayerStart player_starts[2];

#endif
