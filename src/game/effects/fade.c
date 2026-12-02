#include "common.h"
#include "fade.h"
#include "player_tables.h"

void fade_in_start(void);
void fade_out_start(void);
void fade_to_black_start(void);
void fade_release(void);
void fade_step(void);

void color_to_rgb(void) {
    reg_d2.h[0] = reg_d1.h[0];
    reg_d0.w = 0xA;
    reg_d4.h[0] = reg_d1.h[0];
    reg_d3.h[0] = reg_d1.h[0];
    reg_d2.h[0] &= 0x7C00;
    reg_d3.h[0] &= 0x3E0;
    reg_d4.h[0] &= 0x1F;
    reg_d2.h[0] >>= 0xA;
    reg_d3.h[0] >>= 5;
}

void rgb_to_color(void) {
    reg_d1.w = 0;
    reg_d0.w = 0xA;
    reg_d2.h[0] <<= 0xA;
    reg_d3.h[0] <<= 5;
    reg_d4.h[0] &= 0x1F;
    reg_d2.h[0] &= 0x7C00;
    reg_d3.h[0] &= 0x3E0;
    reg_d1.h[0] |= reg_d2.h[0];
    reg_d1.h[0] |= reg_d3.h[0];
    reg_d1.h[0] |= reg_d4.h[0];
}


void color_at_brightness(void) {
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;

    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    reg_d7.h[0] = reg_d1.h[0];
    reg_d1.h[0] = reg_d0.h[0];
    color_to_rgb();
    reg_d2.h[0] = (s16)reg_d2.h[0] << 8;
    reg_d3.h[0] = (s16)reg_d3.h[0] << 8;
    reg_d4.h[0] = (s16)reg_d4.h[0] << 8;
    reg_d2.h[0] = (s16)reg_d2.h[0] >> 5;
    reg_d3.h[0] = (s16)reg_d3.h[0] >> 5;
    reg_d4.h[0] = (s16)reg_d4.h[0] >> 5;
    reg_d2.h[0] = (s16)reg_d2.h[0] * (s16)reg_d7.h[0];
    reg_d3.h[0] = (s16)reg_d3.h[0] * (s16)reg_d7.h[0];
    reg_d4.h[0] = (s16)reg_d4.h[0] * (s16)reg_d7.h[0];
    reg_d2.h[0] = (s16)reg_d2.h[0] >> 8;
    reg_d3.h[0] = (s16)reg_d3.h[0] >> 8;
    reg_d4.h[0] = (s16)reg_d4.h[0] >> 8;
    reg_d2.h[0] &= 0x7FFF;
    reg_d3.h[0] &= 0x7FFF;
    reg_d4.h[0] &= 0x7FFF;
    if ((s16)reg_d2.h[0] > 0x1F) {
        reg_d2.h[0] = 0x1F;
    }
    if ((s16)reg_d3.h[0] > 0x1F) {
        reg_d3.h[0] = 0x1F;
    }
    if ((s16)reg_d4.h[0] > 0x1F) {
        reg_d4.h[0] = 0x1F;
    }
    rgb_to_color();
    reg_d0.h[0] = reg_d1.h[0];
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
}

extern s32 g_fade_target_blue;
extern s32 g_fade_target_green;
extern s32 g_fade_target_red;
extern s32 g_fade_step_blue;
extern s32 g_fade_step_green;
extern s32 g_fade_step_red;
extern s32 fades_reset_state;
typedef struct {
    u16 flags;
    /* 0x02 */ u16 unread_02;
    union { u16 release_when_done, last_color; } range;
    PackedGameAddress changed;
    PackedGameAddress target;
    PackedGameAddress destination;
    u16 initial_color;
    u16 wait;
    u16 interval;
    u16 running;
    /* 0x1A */ u16 unread_1A;
    u16 brightness_step;
    u16 single_target_color;
    u16 brightness;
    /* 0x22 */ u16 unused_22[5];
    PackedGameAddress next;
} FadeChainEntry;

typedef struct {
    FadeChainEntry entry;
    u16 starting_colors[32];
} FadeColorSlot;

extern FadeChainEntry g_palette_fade_chains[3];
extern FadeColorSlot g_palette_fade_runs[20];


void fades_reset(void) {
    s32 i;

    for (i = 0; i < (s32)sizeof(g_palette_fade_runs); i++) {
        ((u8 *)g_palette_fade_runs)[i] = 0;
    }
    for (i = 0; i < (s32)sizeof(g_palette_fade_chains); i++) {
        ((u8 *)g_palette_fade_chains)[i] = 0;
    }
    reg_a0 = (u8 *)g_palette_fade_chains;
    reg_d7.w = 2;
    fades_reset_state = 0;
    g_fade_step_red = 0;
    g_fade_step_green = 0;
    g_fade_step_blue = 0;
    g_fade_target_red = 0;
    g_fade_target_green = 0;
    g_fade_target_blue = 0;
    do {
        ((FadeChainEntry *)reg_a0)->flags = 0;
        ((FadeChainEntry *)reg_a0)->range.release_when_done = 0;
        ((FadeChainEntry *)reg_a0)->next[0] = 0;
        ((FadeChainEntry *)reg_a0)->next[1] = 0;
        reg_a0 += sizeof(FadeChainEntry);
    } while ((s16)(--reg_d7.h[0]) >= 0);
    reg_d7.h[0] = 0x13;
    reg_a0 = (u8 *)g_palette_fade_runs;
    do {
        ((FadeChainEntry *)reg_a0)->flags = 0;
        ((FadeChainEntry *)reg_a0)->next[0] = 0;
        ((FadeChainEntry *)reg_a0)->next[1] = 0;
        reg_a0 += sizeof(FadeColorSlot);
    } while ((s16)(--reg_d7.h[0]) >= 0);
}


extern u32 reg_save_d7;
extern u32 reg_save_d6;
extern u32 reg_save_d5;
extern u32 reg_save_d4;
extern u32 reg_save_d3;
extern u32 reg_save_d2;
extern u32 reg_save_d1;
#ifdef DDPDOJ_PC
static u8 *fade_saved_addresses[5];
#else
extern s32 reg_save_a4;
extern s32 reg_save_a3;
extern u8 *reg_save_a2;
extern u8 *reg_save_a1;
extern s32 reg_save_a0;
#endif


#ifdef DDPDOJ_PC
#define FADE_SAVE_ADDRESSES() { \
    fade_saved_addresses[0] = reg_a0; \
    fade_saved_addresses[1] = reg_a1; \
    fade_saved_addresses[2] = reg_a2; \
    fade_saved_addresses[3] = reg_a3; \
    fade_saved_addresses[4] = reg_a4; \
}
#define FADE_RESTORE_ADDRESSES() { \
    reg_a0 = fade_saved_addresses[0]; \
    reg_a1 = fade_saved_addresses[1]; \
    reg_a2 = fade_saved_addresses[2]; \
    reg_a3 = fade_saved_addresses[3]; \
    reg_a4 = fade_saved_addresses[4]; \
}
#else
#define FADE_SAVE_ADDRESSES() { \
    reg_save_a0 = (s32)reg_a0; \
    (*(s32 *)&reg_save_a1) = (s32)reg_a1; \
    (*(s32 *)&reg_save_a2) = (s32)reg_a2; \
    reg_save_a3 = (s32)reg_a3; \
    reg_save_a4 = (s32)reg_a4; \
}
#define FADE_RESTORE_ADDRESSES() { \
    reg_a0 = (u8 *) (*(u16 **)&reg_save_a0); \
    reg_a1 = (u8 *)reg_save_a1; \
    reg_a2 = (u8 *)reg_save_a2; \
    reg_a3 = (u8 *) (u32)reg_save_a3; \
    reg_a4 = (u8 *) (*(u16 **)&reg_save_a4); \
}
#endif

void fade_in_and_release(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();

    reg_d6.h[0] = 1;
    fade_in_start();
}

void fade_in(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();
    reg_d6.h[0] = 0;
    fade_in_start();
}

extern u16 fade_speeds[32][2];
extern FadeArea fade_areas[3];

static inline const FadeArea *fade_area_at(u16 byte_offset)
{
    return (const FadeArea *)((u8 *)fade_areas + (byte_offset & ~3) * (sizeof(FadeArea) / 8));
}
extern u8 *reg_save_a2;
extern u8 *reg_save_a1;

void fade_in_start(void) {
    u8 *saved_a0;
    u8 *saved_a1;
    u32 t;
    u16 t5;

    reg_a1 = (u8 *)g_palette_fade_chains;
    reg_d7.w = 2;
find_chain:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a1)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_chain;
    ((FadeChainEntry *)reg_a1)->flags = 0x8000;
    ((FadeChainEntry *)reg_a1)->range.release_when_done = reg_d6.h[0];
    saved_a0 = reg_a0;
    saved_a1 = reg_a1;
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d6.h[0] = 0x13;
    reg_a2 = (u8 *)g_palette_fade_runs;
find_color_slot:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_color_slot;
    ((FadeChainEntry *)reg_a2)->flags = 0x8000U;
    ((FadeChainEntry *)reg_a2)->brightness = 0;
    ((FadeChainEntry *)reg_a2)->next[0] = 0;
    ((FadeChainEntry *)reg_a2)->next[1] = 0;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a2);
    ((FadeChainEntry *)reg_a1)->next[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a1)->next[1] = reg_tmp.h[0];
    reg_a1 = reg_a2;
    ((FadeChainEntry *)reg_a2)->single_target_color = 0;
    ((FadeChainEntry *)reg_a2)->unread_02 = 0;
    ((FadeChainEntry *)reg_a2)->initial_color = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(fade_area_at(reg_d2.h[0])->changed);
    ((FadeChainEntry *)reg_a2)->changed[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->changed[1] = reg_tmp.h[0];
    reg_a3 = fade_area_at(reg_d2.h[0])->colors;
    t5 = *(u16 *)reg_a0;
    reg_a3 += t5;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a3);
    ((FadeChainEntry *)reg_a2)->destination[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->destination[1] = reg_tmp.h[0];
    ((FadeChainEntry *)reg_a2)->target[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    ((FadeChainEntry *)reg_a2)->target[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    ((FadeChainEntry *)reg_a2)->range.last_color = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a3 = (u8 *)fade_speeds;
    reg_d3.h[0] &= 0x1F;
    reg_d3.h[0] *= 4;
    reg_a3 += reg_d3.h[0];
    ((FadeChainEntry *)reg_a2)->interval = *(u16 *)reg_a3;
    reg_a3 += 2;
    ((FadeChainEntry *)reg_a2)->wait = ((FadeChainEntry *)reg_a2)->interval;
    ((FadeChainEntry *)reg_a2)->brightness_step = *(u16 *)reg_a3;
    reg_tmp.w = 0xFFFF0000;
    ((FadeChainEntry *)reg_a2)->running = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->unread_1A = reg_tmp.h[0];
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a2)->changed[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->changed[1];
    reg_a4 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    *(u16 *)reg_a4 = 1;
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a2)->destination[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->destination[1];
    reg_a4 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d2.h[0] = ((FadeChainEntry *)reg_a2)->range.last_color;
    reg_d3.h[0] = ((FadeChainEntry *)reg_a2)->initial_color;
    do {
        *(u16 *)reg_a4 = reg_d3.h[0];
        reg_a4 += 2;
    } while ((s16)(--reg_d2.h[0]) >= 0);
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a2)->destination[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->destination[1];
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d4.h[0] = ((FadeChainEntry *)reg_a2)->range.last_color;
    reg_a4 = (u8 *)((FadeColorSlot *)reg_a2)->starting_colors;
    do {
        *(u16 *)reg_a4 = *(u16 *)reg_a3;
        reg_a3 += 2;
        reg_a4 += 2;
    } while ((s16)(--reg_d4.h[0]) >= 0);
    reg_d0.h[0] -= 1;
    if (reg_d0.h[0] == 0) goto finish_chain;
advance_color_slot:
    reg_a2 += sizeof(FadeColorSlot);
    t = reg_d6.h[0] - 1;
    reg_d6.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_color_slot;
    reg_d0.w = -1;
finish_chain:
    reg_a0 = saved_a0;
    reg_a1 = saved_a1;
    if ((s16) reg_d0.h[0] >= 0) goto return_chain;
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    fade_release();
    goto return_failure;
return_chain:
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
    return;
advance_chain:
    reg_a1 += sizeof(FadeChainEntry);
    t = reg_d7.h[0] - 1;
    reg_d7.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_chain;
return_failure:
    reg_d0.w = -1;
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
}




void fade_out_and_release(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_d6.h[0] = 1;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();
    fade_out_start();
}

void fade_out(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();
    reg_d6.h[0] = 0;
    fade_out_start();
}

void fade_out_start(void) {
    u8 *saved_a0;
    u8 *saved_a1;
    u32 t;
    u16 t5;

    reg_a1 = (u8 *)g_palette_fade_chains;
    reg_d7.w = 2;
find_chain:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a1)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_chain;
    ((FadeChainEntry *)reg_a1)->flags = 0x8000;
    ((FadeChainEntry *)reg_a1)->range.release_when_done = reg_d6.h[0];
    saved_a0 = reg_a0;
    saved_a1 = reg_a1;
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d6.h[0] = 0x13;
    reg_a2 = (u8 *)g_palette_fade_runs;
find_color_slot:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_color_slot;
    ((FadeChainEntry *)reg_a2)->flags = 0x8000U;
    ((FadeChainEntry *)reg_a2)->brightness = 0;
    ((FadeChainEntry *)reg_a2)->next[0] = 0;
    ((FadeChainEntry *)reg_a2)->next[1] = 0;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a2);
    ((FadeChainEntry *)reg_a1)->next[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a1)->next[1] = reg_tmp.h[0];
    reg_a1 = reg_a2;
    ((FadeChainEntry *)reg_a2)->single_target_color = 0;
    ((FadeChainEntry *)reg_a2)->unread_02 = 0;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(fade_area_at(reg_d2.h[0])->changed);
    ((FadeChainEntry *)reg_a2)->changed[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->changed[1] = reg_tmp.h[0];
    reg_a3 = fade_area_at(reg_d2.h[0])->colors;
    t5 = *(u16 *)reg_a0;
    reg_a3 += t5;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a3);
    ((FadeChainEntry *)reg_a2)->destination[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->destination[1] = reg_tmp.h[0];
    ((FadeChainEntry *)reg_a2)->target[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    ((FadeChainEntry *)reg_a2)->target[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    ((FadeChainEntry *)reg_a2)->range.last_color = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a3 = (u8 *)fade_speeds;
    reg_d3.h[0] &= 0x1F;
    reg_d3.h[0] *= 4;
    reg_a3 += reg_d3.h[0];
    ((FadeChainEntry *)reg_a2)->interval = *(u16 *)reg_a3;
    reg_a3 += 2;
    ((FadeChainEntry *)reg_a2)->wait = ((FadeChainEntry *)reg_a2)->interval;
    ((FadeChainEntry *)reg_a2)->brightness_step = *(u16 *)reg_a3;
    reg_tmp.w = 0xFFFF0000;
    ((FadeChainEntry *)reg_a2)->running = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->unread_1A = reg_tmp.h[0];
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a2)->destination[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->destination[1];
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d4.h[0] = ((FadeChainEntry *)reg_a2)->range.last_color;
    reg_a4 = (u8 *)((FadeColorSlot *)reg_a2)->starting_colors;
    do {
        *(u16 *)reg_a4 = *(u16 *)reg_a3;
        reg_a3 += 2;
        reg_a4 += 2;
    } while ((s16)(--reg_d4.h[0]) >= 0);
    reg_d0.h[0] -= 1;
    if (reg_d0.h[0] == 0) goto finish_chain;
advance_color_slot:
    reg_a2 += sizeof(FadeColorSlot);
    t = reg_d6.h[0] - 1;
    reg_d6.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_color_slot;
    reg_d0.w = -1;
finish_chain:
    reg_a0 = saved_a0;
    reg_a1 = saved_a1;
    if ((s16) reg_d0.h[0] >= 0) goto return_chain;
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    fade_release();
    goto return_failure;
return_chain:
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
    return;
advance_chain:
    reg_a1 += sizeof(FadeChainEntry);
    t = reg_d7.h[0] - 1;
    reg_d7.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_chain;
return_failure:
    reg_d0.w = -1;
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
}




void fade_to_black_and_release(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();
    reg_d6.h[0] = 1;
    fade_to_black_start();
}

void fade_to_black(void)
{
    reg_save_d1 = reg_d1.w;
    reg_save_d2 = reg_d2.w;
    reg_save_d3 = reg_d3.w;
    reg_save_d4 = reg_d4.w;
    reg_save_d5 = reg_d5.w;
    reg_save_d6 = reg_d6.w;
    reg_save_d7 = reg_d7.w;
    FADE_SAVE_ADDRESSES();
    reg_d6.h[0] = 0;
    fade_to_black_start();
}


void fade_to_black_start(void) {
    u8 *saved_a0;
    u8 *saved_a1;
    u32 t;
    u16 t5;

    reg_a1 = (u8 *)g_palette_fade_chains;
    reg_d7.w = 2;
find_chain:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a1)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_chain;
    ((FadeChainEntry *)reg_a1)->flags = 0x8000;
    ((FadeChainEntry *)reg_a1)->range.release_when_done = reg_d6.h[0];
    saved_a0 = reg_a0;
    saved_a1 = reg_a1;
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d6.h[0] = 0x13;
    reg_a2 = (u8 *)g_palette_fade_runs;
find_color_slot:
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->flags;
    if ((s16) reg_tmp.h[0] < 0) goto advance_color_slot;
    ((FadeChainEntry *)reg_a2)->flags = 0x8000U;
    ((FadeChainEntry *)reg_a2)->brightness = 0;
    ((FadeChainEntry *)reg_a2)->next[0] = 0;
    ((FadeChainEntry *)reg_a2)->next[1] = 0;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a2);
    ((FadeChainEntry *)reg_a1)->next[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a1)->next[1] = reg_tmp.h[0];
    reg_a1 = reg_a2;
    ((FadeChainEntry *)reg_a2)->unread_02 = 0;
    ((FadeChainEntry *)reg_a2)->single_target_color = 1;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(fade_area_at(reg_d2.h[0])->changed);
    ((FadeChainEntry *)reg_a2)->changed[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->changed[1] = reg_tmp.h[0];
    reg_a3 = fade_area_at(reg_d2.h[0])->colors;
    t5 = *(u16 *)reg_a0;
    reg_a3 += t5;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a3);
    ((FadeChainEntry *)reg_a2)->destination[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->destination[1] = reg_tmp.h[0];
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(palette_black);
    ((FadeChainEntry *)reg_a2)->target[0] = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->target[1] = reg_tmp.h[0];
    ((FadeChainEntry *)reg_a2)->range.last_color = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a3 = (u8 *)fade_speeds;
    reg_d3.h[0] &= 0x1F;
    reg_d3.h[0] *= 4;
    reg_a3 += reg_d3.h[0];
    ((FadeChainEntry *)reg_a2)->interval = *(u16 *)reg_a3;
    reg_a3 += 2;
    ((FadeChainEntry *)reg_a2)->wait = ((FadeChainEntry *)reg_a2)->interval;
    ((FadeChainEntry *)reg_a2)->brightness_step = *(u16 *)reg_a3;
    reg_tmp.w = 0xFFFF0000;
    ((FadeChainEntry *)reg_a2)->running = reg_tmp.h[1];
    ((FadeChainEntry *)reg_a2)->unread_1A = reg_tmp.h[0];
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a2)->destination[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a2)->destination[1];
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d4.h[0] = ((FadeChainEntry *)reg_a2)->range.last_color;
    reg_a4 = (u8 *)((FadeColorSlot *)reg_a2)->starting_colors;
    do {
        *(u16 *)reg_a4 = *(u16 *)reg_a3;
        reg_a3 += 2;
        reg_a4 += 2;
    } while ((s16)(--reg_d4.h[0]) >= 0);
    reg_d0.h[0] -= 1;
    if (reg_d0.h[0] == 0) goto finish_chain;
advance_color_slot:
    reg_a2 += sizeof(FadeColorSlot);
    t = reg_d6.h[0] - 1;
    reg_d6.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_color_slot;
    reg_d0.w = -1;
finish_chain:
    reg_a0 = saved_a0;
    reg_a1 = saved_a1;
    if ((s16) reg_d0.h[0] >= 0) goto return_chain;
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    fade_release();
    goto return_failure;
return_chain:
    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
    return;
advance_chain:
    reg_a1 += sizeof(FadeChainEntry);
    t = reg_d7.h[0] - 1;
    reg_d7.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_chain;
return_failure:
    reg_d0.w = -1;
    reg_d1.w = reg_save_d1;
    reg_d2.w = reg_save_d2;
    reg_d3.w = reg_save_d3;
    reg_d4.w = reg_save_d4;
    reg_d5.w = reg_save_d5;
    reg_d6.w = reg_save_d6;
    reg_d7.w = reg_save_d7;
    FADE_RESTORE_ADDRESSES();
}


void fade_release(void)
{
#ifdef DDPDOJ_PC
    if (reg_d0.w == 0 || reg_d0.w == (u32)-1) {
        return;
    }
#endif
    u32 saved_data_register = reg_d0.w;
    u8 *saved_address_register = reg_a0;
    FadeChainEntry *entry;

    do {
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        ((FadeChainEntry *)(ArcadeSavedAddress)reg_a0)->flags = 0;
        ((FadeChainEntry *)(ArcadeSavedAddress)reg_a0)->range.last_color = 0;
        entry = (FadeChainEntry *)(ArcadeSavedAddress)reg_a0;
        reg_d0.h[1] = entry->next[0];
        reg_d0.h[0] = entry->next[1];
    } while (reg_d0.w != 0);

    reg_a0 = (u8 *)saved_address_register;
    reg_d0.w = saved_data_register;
}


void fade_is_running(void) {
#ifdef DDPDOJ_PC
    if (reg_d0.w == 0 || reg_d0.w == (u32)-1) {
        cond_flag = 0;
        return;
    }
#endif
    u32 temp_d0;
    u32 temp_d1;
    u8 *temp_a0;

    temp_d0 = reg_d0.w;
    temp_d1 = reg_d1.w;
    temp_a0 = reg_a0;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
    reg_d1.w = 0;
    reg_d0.h[1] = (((FadeChainEntry *)reg_a0)->next[0]);
    reg_d0.h[0] = (((FadeChainEntry *)reg_a0)->next[1]);
    if (reg_d0.w != 0) {
        do {
            reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
            reg_d1.h[0] += (((FadeChainEntry *)reg_a0)->running);
            reg_d0.h[1] = (((FadeChainEntry *)reg_a0)->next[0]);
            reg_d0.h[0] = (((FadeChainEntry *)reg_a0)->next[1]);
        } while (reg_d0.w != 0);
        reg_d0.h[0] = reg_d1.h[0];
    }
    if (reg_d0.h[0] != 0) {
        cond_flag = 1;
    } else {
        cond_flag = 0;
    }
    reg_d0.w = temp_d0;
    reg_d1.w = temp_d1;
    reg_a0 = temp_a0;
}


void fades_update(void) {
    u16 temp_a0;
    reg_d7.w = 2;
    reg_a0 = (u8 *)g_palette_fade_chains;
    do {
        reg_tmp.h[0] = *(u16 *)reg_a0;
        if ((s16) reg_tmp.h[0] < 0) {
            reg_d0.h[1] = ((FadeChainEntry *)reg_a0)->next[0];
            reg_d0.h[0] = ((FadeChainEntry *)reg_a0)->next[1];
            fade_step();
            temp_a0 = ((FadeChainEntry *)reg_a0)->range.release_when_done;
            if ((temp_a0 != 0) && (temp_a0 == 1)) {
                reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a0);
                fade_is_running();
                if (cond_flag == 0) {
                    reg_d0.w = ARCADE_ADDRESS_ENCODE(reg_a0);
                    fade_release();
                }
            }
        }
        reg_a0 += sizeof(FadeChainEntry);
    } while ((s16)(--reg_d7.h[0]) >= 0);
}


void fade_step(void) {
step_link:
    reg_a4 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a4)->flags;
    if (reg_tmp.h[0] == 0) goto follow_next_link;
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a4)->changed[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a4)->changed[1];
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a4)->target[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a4)->target[1];
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = ((FadeChainEntry *)reg_a4)->destination[0];
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a4)->destination[1];
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d5.h[0] = ((FadeChainEntry *)reg_a4)->range.last_color;
    reg_d6.w = 0;
    if (((FadeChainEntry *)reg_a4)->single_target_color != 0) goto target_stride_ready;
    reg_d6.w = 2;
target_stride_ready:
    if (((FadeChainEntry *)reg_a4)->running == 0) goto follow_next_link;
    ((FadeChainEntry *)reg_a4)->wait -= 1;
    reg_tmp.h[0] = ((FadeChainEntry *)reg_a4)->wait;
    if ((s16)reg_tmp.h[0] >= 0) goto follow_next_link;
    ((FadeChainEntry *)reg_a4)->wait = ((FadeChainEntry *)reg_a4)->interval;
    if (((FadeChainEntry *)reg_a4)->brightness == 0x20) goto follow_next_link;
    reg_d0.h[0] = ((FadeChainEntry *)reg_a4)->brightness_step;
    ((FadeChainEntry *)reg_a4)->brightness += reg_d0.h[0];
    if ((s16)((FadeChainEntry *)reg_a4)->brightness < 0x20) goto apply_color_step;
    ((FadeChainEntry *)reg_a4)->running = 0;
    ((FadeChainEntry *)reg_a4)->flags = 0;
apply_color_step:
    reg_a5 = (u8 *)((FadeColorSlot *)reg_a4)->starting_colors;
step_color:
    reg_d1.h[0] = *(u16 *)reg_a2;
    reg_d2.h[0] = *(u16 *)reg_a3;
    reg_d1.h[0] &= 0x7FFF;
    reg_d2.h[0] &= 0x7FFF;
    if (reg_d2.h[0] == reg_d1.h[0]) goto advance_color;
    reg_d1.h[0] = *(u16 *)reg_a3;
    color_to_rgb();
    g_fade_step_red = reg_d2.h[0];
    g_fade_step_green = reg_d3.h[0];
    g_fade_step_blue = reg_d4.h[0];
    reg_d1.h[0] = *(u16 *)reg_a2;
    color_to_rgb();
    g_fade_target_red = reg_d2.h[0];
    g_fade_target_green = reg_d3.h[0];
    g_fade_target_blue = reg_d4.h[0];
    reg_d2.h[0] -= *(u16 *)&g_fade_step_red;
    reg_d3.h[0] -= *(u16 *)&g_fade_step_green;
    reg_d4.h[0] -= *(u16 *)&g_fade_step_blue;
    reg_d0.h[0] = ((FadeChainEntry *)reg_a4)->brightness_step;
adjust_channels:
    if (reg_d2.h[0] == 0) goto skip_r;
    if ((s16)reg_d2.h[0] >= 0) goto next_r2;
    if (g_fade_target_red != 0x10) goto skip_r1;
    if (g_fade_step_red == 0xF) goto skip_r;
skip_r1:
    g_fade_step_red -= 1;
    if (g_fade_step_red == 0x10) goto skip_r1;
    if (0 < g_fade_step_red) goto skip_r;
    g_fade_step_red = 0;
    goto skip_r;
next_r2:
    if (g_fade_target_red != 0x10) goto next_r3;
    if (g_fade_step_red == 0x11) goto skip_r;
next_r3:
    g_fade_step_red += 1;
    if (g_fade_step_red == 0x10) goto next_r2;
    if ((s16)g_fade_step_red < 0x1F) goto skip_r;
    g_fade_step_red = 0x1F;
skip_r:
    if (reg_d3.h[0] == 0) goto skip_g;
    if ((s16)reg_d3.h[0] >= 0) goto next_g2;
    if (g_fade_target_green != 0x10) goto next_g1;
    if (g_fade_step_green == 0xF) goto skip_g;
next_g1:
    g_fade_step_green -= 1;
    if (g_fade_step_green == 0x10) goto next_g1;
    if (0 < g_fade_step_green) goto skip_g;
    g_fade_step_green = 0;
    goto skip_g;
next_g2:
    if (g_fade_target_green != 0x10) goto next_g3;
    if (g_fade_step_green == 0x11) goto skip_g;
next_g3:
    g_fade_step_green += 1;
    if (g_fade_step_green == 0x10) goto next_g2;
    if ((s16)g_fade_step_green < 0x1F) goto skip_g;
    g_fade_step_green = 0x1F;
skip_g:
    if (reg_d4.h[0] == 0) goto skip_b;
    if ((s16)reg_d4.h[0] >= 0) goto next_b2;
    if (g_fade_target_blue != 0x10) goto next_b1;
    if (g_fade_step_blue == 0xF) goto skip_b;
next_b1:
    g_fade_step_blue -= 1;
    if (g_fade_step_blue == 0x10) goto next_b1;
    if (0 < g_fade_step_blue) goto skip_b;
    g_fade_step_blue = 0;
    goto skip_b;
next_b2:
    if (g_fade_target_blue != 0x10) goto next_b3;
    if (g_fade_step_blue == 0x11) goto skip_b;
next_b3:
    g_fade_step_blue += 1;
    if (g_fade_step_blue == 0x10) goto next_b2;
    if ((s16)g_fade_step_blue < 0x1F) goto skip_b;
    g_fade_step_blue = 0x1F;
skip_b:
    reg_d0.h[0] -= 1;
    if (reg_d0.h[0] != 0) goto adjust_channels;
    reg_d2.h[0] = *(u16 *)&g_fade_step_red;
    reg_d3.h[0] = *(u16 *)&g_fade_step_green;
    reg_d4.h[0] = *(u16 *)&g_fade_step_blue;
    rgb_to_color();
    *(u16 *)reg_a3 = reg_d1.h[0];
    *(u16 *)reg_a1 = 1;
advance_color:
    reg_a3 += 2;
    reg_a5 += 2;
    reg_a2 += reg_d6.h[0];
    if ((s16)(--reg_d5.h[0]) >= 0) goto step_color;
follow_next_link:
    reg_d0.h[1] = ((FadeChainEntry *)reg_a4)->next[0];
    reg_d0.h[0] = ((FadeChainEntry *)reg_a4)->next[1];
    if (reg_d0.w != 0) goto step_link;
}

extern u8 g_palette_bank_b[];
extern u8 fade_areas_1[];
extern u8 g_palette_bank_a[];
extern u8 fade_areas_3[];
extern u8 fade_areas_4[];
extern u8 fade_areas_5[];

/* How fast a fade runs: the frames between two steps and the brightness added at a step. */
u16 fade_speeds[32][2] = {
    { 0, 4 },
    { 0, 3 },
    { 0, 2 },
    { 0, 1 },
    { 1, 1 },
    { 2, 1 },
    { 3, 1 },
    { 4, 1 },
    { 5, 1 },
    { 6, 1 },
    { 7, 1 },
    { 8, 1 },
    { 9, 1 },
    { 10, 1 },
    { 11, 1 },
    { 12, 1 },
    { 13, 1 },
    { 14, 1 },
    { 15, 1 },
    { 16, 1 },
    { 17, 1 },
    { 18, 1 },
    { 19, 1 },
    { 20, 1 },
    { 21, 1 },
    { 22, 1 },
    { 23, 1 },
    { 24, 1 },
    { 25, 1 },
    { 26, 1 },
    { 27, 1 },
    { 28, 1 },
};

u16 palette_black[32] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 palette_white[32] = {
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};

/* The colours a fade can work on, and the flag that says they changed. */
FadeArea fade_areas[3] = {
    { g_palette_bank_b, fade_areas_1 },
    { g_palette_bank_a, fade_areas_3 },
    { fade_areas_4, fade_areas_5 },
};

/* The last halfword of the alignment gap supplies the speed for zero hypers. */
HyperSpeedTable hyper_speed_steps __attribute__((aligned(8))) = {
    { 0, 0, 0 }, 0, {
    0x0001, 0x0001, 0x0002, 0x0002, 0x0003, 0x0003, 0x0004, 0x0004,
    0x0005, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000A,
    0x000A, 0x000A, 0x000A, 0x000A, 0x000A, 0x000A, 0x000A, 0x000A,
    0x000A,
    },
};

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(offsetof(HyperSpeedTable, values) == 8, "first hyper speed offset");
_Static_assert(sizeof(FadeChainEntry) == 0x30, "fade chain entry size");
_Static_assert(offsetof(FadeChainEntry, next) == 0x2c, "next fade address");
_Static_assert(sizeof(FadeColorSlot) == 0x70, "palette fade slot stride");
_Static_assert(sizeof(HyperSpeedTable) == 58, "hyper speed lookup size");
#endif

/* .sbss (the compiler lays these out in reverse) */
s32 fades_reset_state;
s32 g_fade_step_red;
s32 g_fade_step_green;
s32 g_fade_step_blue;
s32 g_fade_target_red;
s32 g_fade_target_green;
s32 g_fade_target_blue;

/* .bss (the compiler lays these out in reverse) */
FadeColorSlot g_palette_fade_runs[20] __attribute__((aligned(16)));
FadeChainEntry g_palette_fade_chains[3] __attribute__((aligned(16)));

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

const PcFrameRegion pc_fade_regions[] = {
    PC_FRAME_REGION(fades_reset_state),
    PC_FRAME_REGION(g_fade_step_red),
    PC_FRAME_REGION(g_fade_step_green),
    PC_FRAME_REGION(g_fade_step_blue),
    PC_FRAME_REGION(g_fade_target_red),
    PC_FRAME_REGION(g_fade_target_green),
    PC_FRAME_REGION(g_fade_target_blue),
    PC_FRAME_REGION(g_palette_fade_runs),
    PC_FRAME_REGION(g_palette_fade_chains),
    { NULL, 0 },
};
#endif
