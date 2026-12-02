#ifndef DDPDOJ_JOIN_PORTRAIT_H
#define DDPDOJ_JOIN_PORTRAIT_H

#include "game_address.h"

typedef struct {
    PackedGameAddress frames;
    PackedGameAddress palette;
} JoinPortraitArt;

typedef struct {
    u16 draw;
    u16 sprite;
    u16 strip_draw;
    u16 strip_sprite;
} JoinPortraitFrame;

typedef struct {
    JoinPortraitFrame frames[5];
    u16 unused_28[4]; /* 0x28 */
} JoinPortraitSequence;

extern JoinPortraitArt join_portrait_art[4];
extern JoinPortraitSequence join_portrait_sequences[3];
extern u16 join_portrait_palettes[3][32];

#endif
