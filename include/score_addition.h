#ifndef DDPDOJ_SCORE_ADDITION_H
#define DDPDOJ_SCORE_ADDITION_H

#include "layout_check.h"
#include "entity.h"
#include "game_address.h"

typedef union {
    struct {
        /* 0x00 */ s32 addend;
        /* 0x04 */ u16 max_level_display_timer;
        /* 0x06 */ u8 unused_06[2];
        /* 0x08 */ s32 maximum_text_anim_sprite;
        /* 0x0C */ u16 maximum_text_anim_frame;
        /* 0x0E */ u8 unused_0E[2];
        /* 0x10 */ u16 maximum_text_anim_delay;
        /* 0x12 */ u8 unused_12[2];
        /* 0x14 */ s32 hyper_text_anim_sprite;
        /* 0x18 */ u16 hyper_text_anim_frame;
        /* 0x1A */ u8 unused_1A[2];
        /* 0x1C */ FrameTimer hyper_text_anim_delay;
        /* 0x1E */ u8 unused_1E[2];
        /* 0x20 */ u8 p2_panel_flags;
        /* 0x21 */ u8 unused_21[3];
        /* 0x24 */ u8 p1_panel_flags;
        /* 0x25 */ u8 unused_25[3];
        /* 0x28 */ u16 check_billions;
        /* 0x2A */ u8 unused_2A[2];
        /* 0x2C */ s32 check_total;
        /* 0x30 */ s32 p2_pending;
        /* 0x34 */ s32 p1_pending;
    };
    u8 addend_bytes[sizeof(s32)];
} ScoreAdditionState;

extern ScoreAdditionState g_score_addition PS2_SMALL_BSS;

LAYOUT_ASSERT(sizeof(ScoreAdditionState) == 0x38, "score accumulators and HUD state");

#endif
