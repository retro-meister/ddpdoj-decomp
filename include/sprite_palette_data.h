#ifndef DDPDOJ_SPRITE_PALETTE_DATA_H
#define DDPDOJ_SPRITE_PALETTE_DATA_H

#include "types.h"

extern u16 g_menu_wallpapers_1[32];
extern u16 g_menu_wallpapers_3[32];
extern u16 g_menu_wallpapers_5[32];
extern u16 g_menu_wallpapers_7[32];
extern u16 g_menu_wallpapers_9[32];

extern u16 stage1_boss_entrance_colors[32];
extern u16 stage4_boss_mode_colors[32];
extern u16 stage5_boss_palette_slot_10[32];
extern u16 stage5_boss_palette_slot_11[32];
extern u16 stage5_boss_palette_slot_16[32];
extern u16 stage_sprite_colors_1c[32];
extern u16 stage_sprite_colors_1a[32];
extern u16 boss_flash_restore_colors[32];
extern u16 wave_cannon_and_reactor_colors[32];
extern u16 stage5_midboss3_sprite_colors[32];
extern u16 boss_destruction_glow_colors[32];
extern u16 stage_sprite_colors_1f[32];
extern u16 game_over_text_colors[32];
extern u16 maximum_mark_three_color_source[32];
extern u16 name_entry_and_tally_colors[32];
extern u16 ranking_sprite_colors_00[32];
extern u16 ranking_sprite_colors_01[32];
extern u16 ranking_sprite_colors_04[32];
extern u16 ranking_sprite_colors_05[32];
extern u16 ranking_sprite_colors_06[32];
extern u16 stage2_midboss_map_restore_colors[10][32];
extern u16 stage2_midboss_sprite_colors[3][32];
extern u16 stage1_midboss_sprite_colors[4][32];
extern u16 maximum_level_text_colors[2][32];

typedef struct {
    u16 colors[32];
    /* 0x040 */ u8 unused_040[0x7c0];
    u32 tiles[14][7];
    /* 0x988 */ u8 unused_988[8];
} SettingsNoticeBackdrop;
extern SettingsNoticeBackdrop settings_notice_backdrop;

#endif
