#ifndef DDPDOJ_SCORE_HUD_H
#define DDPDOJ_SCORE_HUD_H

#include "entity.h"

typedef union {
    u16 both;
    struct { u8 leaving; u8 entering; } b;
} BossBarFlags;

typedef union {
    u16 both;
    struct {
        /* 0x00 */ u8 other_00;
        /* 0x01 */ u8 warning_played;
    } b;
} BossLowHealth;

extern BossBarFlags g_boss_bar_transition;
extern BossLowHealth g_boss_near_death;
extern FrameTimer g_p2_hyper_effect_delay;
extern FrameTimer g_p1_hyper_effect_delay;
extern FrameTimer g_p2_hyper_combo_decay;
extern FrameTimer g_p1_hyper_combo_decay;
extern FrameTimer g_hyper_text_anim_delay;

#endif
