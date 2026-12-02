#ifndef DDPDOJ_PLAYER_BOMB_H
#define DDPDOJ_PLAYER_BOMB_H

#include "entity.h"

typedef struct {
    Entity entity;
    u16 frame_address_lo; /* high half in entity.misc */
    u8 frame_interval;
    u8 frame_wait;
    u16 frame_offset;
    u16 restart_offset;
    union {
        struct {
            u16 phase;
            u16 cycles_left;
            /* 0x2C */ u16 other_2C[2];
        } spread;
        struct {
            u16 script[2];
            u16 beam_frames[2];
        } laser;
    } animation;
} PlayerBombEntity;

enum { PLAYER_BOMB_SLOTS = 45 };
typedef union {
    PlayerBombEntity slots[PLAYER_BOMB_SLOTS];
    u8 bytes[PLAYER_BOMB_SLOTS * sizeof(PlayerBombEntity)];
} PlayerBombPool;

extern PlayerBombPool g_bomb_entities;

#endif
