#ifndef DDPDOJ_FADE_H
#define DDPDOJ_FADE_H

#include "game_address.h"

typedef struct {
    /* 0x00 */ u8 *colors;
    /* 0x04 */ u8 *changed;
} FadeArea;

typedef struct {
    u16 initial_color;
    u16 area_offset;
    u16 color_offset;
    PackedGameAddress palette;
    u16 last_color;
    u16 speed;
} FadePaletteRun;

typedef struct {
    u16 count;
    FadePaletteRun runs[2];
    /* 0x1E */ u16 unused_1E;
} TwoPaletteFade;

typedef struct {
    u16 area_offset;
    u16 color_offset;
    u16 last_color;
    u16 speed;
} FadeToBlackRun;


typedef struct {
    u16 area_offset;
    u16 color_offset;
    PackedGameAddress palette;
    u16 last_color;
    u16 speed;
} FadeTargetRun;

typedef struct {
    u16 count;
    FadePaletteRun runs[7];
    /* 0x64 */ u16 unused_64[6];
} SevenPaletteFade;

extern SevenPaletteFade g_tally_color_fade;

typedef struct {
    u16 count;
    FadeTargetRun runs[8];
    /* 0x62 */ u16 unused_62[7];
} TallyWhiteFade;

extern TallyWhiteFade g_tally_white_fade;

extern SevenPaletteFade ranking_entry_fade;

typedef struct {
    u16 count;
    FadeToBlackRun runs[8];
    /* 0x42 */ u16 unused_42[7];
} RankingExitFade;

extern RankingExitFade ranking_exit_fade;

typedef struct {
    u16 count;
    FadePaletteRun runs[1];
} SinglePaletteFade;

extern SinglePaletteFade game_over_text_fade;

typedef struct {
    u16 count;
    FadePaletteRun runs[3];
    /* 0x2C */ u16 unused_2C[2];
} ThreePaletteFade;

extern ThreePaletteFade stage2_midboss_entry_fade;

typedef struct {
    u16 count;
    FadePaletteRun runs[15];
    /* 0xD4 */ u16 unused_D4[6];
} MidbossDefeatFlash;

extern MidbossDefeatFlash stage2_midboss_defeat_flash;

typedef struct {
    u16 count;
    FadeTargetRun runs[19];
    /* 0xE6 */ u16 unused_E6[5];
} TallyBlackFade;

extern TallyBlackFade g_tally_black_fade;

typedef struct {
    u16 count;
    FadeTargetRun runs[1];
    /* 0x0E */ u16 unused_0E;
} SingleTargetFade;

extern SingleTargetFade stage5_midboss3_defeat_glow;
extern SingleTargetFade stage5_midboss4_defeat_glow;
extern SingleTargetFade stage5_midboss5_defeat_glow;

extern TwoPaletteFade g_logo_palette_fade;
extern TwoPaletteFade g_startup_palette_fade;

typedef struct {
    u16 count;
    FadePaletteRun runs[5];
} Stage1BlastFade;
extern Stage1BlastFade stage1_boss_blast_flash;

typedef struct {
    u16 count;
    FadePaletteRun runs[2];
} Stage1FinalFade;
extern Stage1FinalFade stage1_boss_final_flash;

typedef struct {
    u16 count;
    FadeToBlackRun runs[2];
    /* 0x12 */ u16 unused_12[7];
} EndingPictureBlackFade;

extern u16 palette_black[32];
extern u16 palette_white[32];

#endif
