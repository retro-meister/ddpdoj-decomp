#ifndef DDPDOJ_SPARE_ENTITIES_H
#define DDPDOJ_SPARE_ENTITIES_H

#include "entity.h"

/* A line on screen; the lines live in the spare entity pool, 0x20 bytes each. */
typedef struct {
    /* 0x00 */ u16 active;
    /* 0x02 */ u16 y;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 small_font;
    /* 0x08 */ u8 unused_08[8];
    /* 0x10 */ u16 text[2];       /* address of the string, high word first; -1: stop scrolling */
    /* 0x14 */ u8 unused_14[0xC];
} CreditLine;

typedef struct {
    u16 sprite_high, sprite_low;
    u16 position_high, position_low;
} EndingGlyph;

typedef struct { u16 y, x; } BossTrailPosition;

typedef union {
    Entity entities[50];
    EndingGlyph ending_glyphs[200];
    CreditLine credit_lines[50];
    BossTrailPosition stage1_body[5];
    BossTrailPosition stage3_body[20];
} SpareEntities;

extern SpareEntities g_spare_entities;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(SpareEntities) == 1600, "spare Entity pool and ending storage");
#endif

#endif
