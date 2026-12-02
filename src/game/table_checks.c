#include "sprite_palette_data.h"
#include "bullet_preset.h"
#include "ship_exhaust.h"
#include "common.h"
#include "join_portrait.h"
#include "fade.h"
#include "explosion_scripts.h"
#include "task.h"
#include "entity.h"
#include "sdk/ps2sdk.h"
#include "cd.h"
#include "replay.h"
#include "doll_select.h"
#include "doll_captions.h"

#include "credits_roll.h"
extern u16 ending_fade_in_table[];
extern u16 ending_fade_in_group_0[];
extern u16 ending_fade_in_group_1[];
extern u16 ending_fade_in_group_2[];
extern u16 ending_fade_in_group_3[];
extern u16 ending_fade_in_group_4[];
extern u16 scroll_event_routines[];
extern u16 scroll_sound_routines[];
extern u16 stage_map_palettes[];
extern u16 stage_maps[];
extern u16 stage5_boss_horn_shot_offsets[];

extern u16 debris_random_patterns[];
extern u16 spark_spans_by_laser_power[];
extern u16 spark_setup_laser[];
extern u16 join_select_p1_table[];
extern u16 join_select_p2_table[];
extern u16 stage5_boss_flash_palettes_a[];
extern u16 stage5_boss_flash_palettes_b[];
extern u16 stage5_boss_flash_palettes_c[];
extern u16 stage5_boss_fade_palettes_a[];
extern u16 stage5_boss_fade_palettes_b[];

void music_start_when_ready(void);
void sound_update_bgm_fade(void);
s32 password_conditions_check(void);
void password_make(void);
void name_entry_p1_update();
void name_entry_p2_update();
void name_entry_side_begin(void);
void name_entry_side_update(void);
void name_entry_side_done(void);
void name_entry_rank_find_p1(void);
void name_entry_rank_find_p2(void);
void name_entry_rank_find(void);
void name_entry_side_setup(void);
void name_entry_name_copy_to_own_ranks(void);
void name_entry_name_draw(void);
void name_entry_cursor_draw(void);
void name_entry_score_draw(void);
void name_entry_player_and_rank_draw(void);
void name_entry_letter_board_draw(void);
void name_entry_cover_draw_p1(void);
void name_entry_cover_draw_p2(void);
void name_entry_lever_input(void);
void name_entry_cursor_move(void);


extern u16 g_stage1_map[];
extern u16 g_stage1_map_palettes[];
extern u16 g_stage2_map[];
extern u16 g_stage2_map_palettes[];
extern u16 g_stage3_map[];
extern u16 g_stage3_map_palettes[];
extern u16 g_stage4_map[];
extern u16 g_stage4_map_palettes[];
extern u16 g_stage5_map[];
extern u16 g_stage5_map_palettes[];
extern u16 stage5_boss_flash_palettes_a_30[];
extern u16 stage5_boss_flash_palettes_a_33[];
extern u16 stage5_boss_flash_palettes_a_37[];
extern u16 stage5_boss_flash_palettes_a_40[];
extern u16 stage5_boss_flash_palettes_a_44[];
extern u16 stage5_boss_flash_palettes_a_47[];
extern u8 ending_fade_in_table_at_4[64];
extern u16 credits_text_01[];
extern u16 credits_text_02[];
extern u16 credits_text_03[];
extern u16 credits_text_04[];
extern u16 credits_text_05[];
extern u16 credits_text_07[];
extern u16 credits_text_08[];
extern u16 credits_text_25[];
extern u16 credits_text_09[];
extern u16 credits_text_10[];
extern u16 credits_text_11[];
extern u16 credits_text_12[];
extern u16 credits_text_13[];
extern u16 credits_text_15[];
extern u16 credits_text_16[];
extern u16 credits_text_17[];
extern u16 credits_text_20[];
extern u16 credits_text_22[];
extern u16 credits_text_23[];
extern u16 credits_text_26[];
extern u16 credits_text_27[];
extern u16 credits_text_28[];
extern u16 credits_text_29[];
extern u16 credits_text_31[];
extern u16 credits_text_32[];
extern u16 credits_text_33[];
extern u16 credits_text_24[];
extern u16 credits_text_30[];
extern u16 debris_pattern_0[];
extern u16 debris_pattern_1[];
extern u16 debris_pattern_2[];
extern u16 debris_pattern_3[];
extern u16 debris_pattern_4[];
extern u16 spark_frames_small_0[];
extern u16 spark_frames_small_1[];
extern u16 spark_frames_small_2[];
extern u16 spark_frames_long_0[];
extern u16 spark_frames_long_1[];
extern u16 wreck_frames_00[];
extern u16 wreck_frames_01[];
extern u16 wreck_frames_02[];
extern u16 wreck_frames_03[];
extern u16 wreck_frames_04[];
extern u16 wreck_frames_05[];
extern u16 wreck_frames_06[];
extern u16 wreck_frames_07[];
extern u16 wreck_frames_08[];
extern u16 wreck_frames_09[];
extern u16 wreck_frames_10[];
extern u16 wreck_frames_11[];
extern u16 stage1_scroll_palettes[];
extern u16 stage1_scroll_sounds[];
extern u16 stage1_scroll_events[];
extern u16 stage1_plane2_scroll_events[];
extern u16 stage2_scroll_palettes[];
extern u16 stage2_scroll_sounds[];
extern u16 stage2_scroll_events[];
extern u16 stage2_plane2_scroll_events[];
extern u16 stage3_scroll_palettes[];
extern u16 stage3_scroll_sounds[];
extern u16 stage3_scroll_events[];
extern u16 stage3_plane2_scroll_events[];
extern u16 stage4_scroll_palettes[];
extern u16 stage4_scroll_sounds[];
extern u16 stage4_scroll_events[];
extern u16 stage4_plane2_scroll_events[];
extern u16 stage5_scroll_palettes[];
extern u16 stage5_scroll_sounds[];
extern u16 stage5_scroll_events[];
extern u16 stage5_plane2_scroll_events[];
extern u16 name_entry_letter_table_at_0[];
extern u16 name_entry_letter_table_at_2[];
extern u16 name_entry_letter_table_at_4[];
extern u16 name_entry_letter_table_at_6[];
extern u16 name_entry_letter_table_at_8[];
extern u16 name_entry_letter_table_at_10[];
extern u16 name_entry_letter_table_at_12[];
extern u16 name_entry_letter_table_at_14[];
extern u16 name_entry_letter_table_at_16[];
extern u16 name_entry_letter_table_at_18[];
extern u16 name_entry_letter_table_at_20[];
extern u16 name_entry_letter_table_at_22[];
extern u16 name_entry_letter_table_at_24[];
extern u16 name_entry_letter_table_at_26[];
extern u16 name_entry_letter_table_at_28[];
extern u16 name_entry_letter_table_at_30[];
extern u16 name_entry_letter_table_at_32[];
extern u16 name_entry_letter_table_at_34[];
extern u16 name_entry_letter_table_at_36[];
extern u16 name_entry_letter_table_at_38[];
extern u16 name_entry_letter_table_at_40[];
extern u16 name_entry_letter_table_at_42[];
extern u16 name_entry_letter_table_at_44[];
extern u16 name_entry_letter_table_at_46[];
extern u16 name_entry_letter_table_at_48[];
extern u16 name_entry_letter_table_at_50[];
extern u16 name_entry_letter_table_at_52[];
extern u16 name_entry_letter_table_at_54[];
extern u16 stage5_boss_palette_slot_12[32];
extern u8 stage5_boss_flash_palettes_a_at_32[];
extern u8 stage5_boss_flash_palettes_a_at_39[];
extern u8 stage5_boss_flash_palettes_a_at_46[];
extern u8 stage5_boss_flash_palettes_b_at_11[];
extern u8 stage5_boss_flash_palettes_b_at_18[];
extern u16 stage2_scroll_palettes_at_33[];
extern u16 stage2_scroll_palettes_at_54[];
extern u16 stage2_palette_18[];
extern u16 stage1_palette_03[];
extern u16 stage1_palette_04[];
extern u16 stage1_palette_01[];
extern u16 stage1_palette_00[];
extern u16 stage1_palette_07[];
extern u16 stage5_scroll_palettes_at_51[];
extern u16 stage1_scroll_palettes_at_12[];
extern u16 stage4_scroll_palettes_at_39[];
extern u16 stage4_scroll_palettes_at_57[];
extern u16 stage3_palette_16[];
extern u16 stage3_scroll_palettes_at_48[];
extern u16 stage1_palette_13[];
extern u16 stage1_palette_18[];
extern u16 stage1_scroll_palettes_at_60[];
extern u16 stage1_scroll_palettes_at_63[];
extern u16 stage1_scroll_palettes_at_48[];
extern u16 stage2_scroll_palettes_at_51[];
extern u16 stage2_scroll_palettes_at_60[];
extern u16 stage2_scroll_palettes_at_45[];
extern u16 stage2_scroll_palettes_at_63[];
extern u16 stage2_scroll_palettes_at_66[];
extern u16 stage2_scroll_palettes_at_69[];
extern u16 stage2_scroll_palettes_at_72[];
extern u16 stage2_scroll_palettes_at_75[];
extern u16 stage2_scroll_palettes_at_48[];
extern u16 stage2_scroll_palettes_at_57[];
extern u16 stage3_scroll_palettes_at_66[];
extern u16 stage3_scroll_palettes_at_69[];
extern u16 stage3_scroll_palettes_at_63[];
extern u16 stage3_midboss_flash_palettes_05[];
extern u16 stage3_scroll_palettes_at_57[];
extern u16 stage3_scroll_palettes_at_54[];
extern u8 stage4_scroll_palettes_at_48[];
extern u16 stage4_scroll_palettes_at_45[];
extern u16 stage4_scroll_palettes_at_51[];
extern u16 stage4_scroll_palettes_at_54[];
extern u16 stage4_scroll_palettes_at_63[];
extern u16 stage4_scroll_palettes_at_42[];
extern u16 stage5_scroll_palettes_at_45[];
extern u16 stage5_scroll_palettes_at_42[];
extern u16 stage5_scroll_palettes_at_54[];
extern u16 stage5_scroll_palettes_at_57[];
extern u16 stage1_palette_10[];
extern u8 name_entry_task_begin_table[];
extern u8 name_entry_task_begin_table_2[];
extern u8 name_entry_task_begin_table_3[];
extern u16 ending_fade_in_05[];
extern u16 ending_fade_in_09[];
extern u16 stage5_boss_horn_shot_offsets_at_6[];
extern u16 stage5_boss_horn_shot_offsets_at_4[];
extern u16 stage5_boss_horn_shot_offsets_at_2[];
extern u16 D_002644E0[];
extern u16 credits_text_00[];
extern u16 stage1_scroll_event_lists[];
extern u16 stage2_scroll_event_lists[];
extern u16 stage3_scroll_event_lists[];
extern u16 stage4_scroll_event_lists[];
extern u16 stage5_scroll_event_lists[];
extern void bullet_type_setup_00(void);
extern void bullet_type_setup_03(void);
extern void bullet_type_setup_17(void);
extern void bullet_type_setup_18(void);
extern void bullet_type_setup_19(void);
extern void bullet_type_setup_23(void);
extern void bullet_type_setup_27(void);
extern void bullet_type_setup_32(void);
extern void bullet_init_from_task(void);
extern void bullet_type_setup_30(void);
extern void bullet_type_setup_31(void);
extern void velocity_octant_negate_y_swap(void);
extern void velocity_octant_swap(void);
extern void velocity_octant_keep(void);
extern void velocity_octant_swap_negate_y(void);
extern void velocity_octant_negate_y(void);
extern void velocity_octant_swap_negate_both(void);
extern void velocity_octant_negate_both(void);
extern void velocity_octant_negate_x(void);
extern void bullet_move_type_00(void);
extern void bullet_move_type_01(void);
extern void bullet_move_type_02(void);
extern void bullet_move_type_03(void);
extern void bullet_move_type_04(void);
extern void bullet_move_type_05(void);
extern void bullet_move_type_06(void);
extern void bullet_move_type_07(void);
extern void bullet_move_type_08(void);
extern void bullet_move_type_09(void);
extern void bullet_move_type_10(void);
extern void bullet_move_type_11(void);
extern void bullet_move_type_12(void);
extern void bullet_move_type_13(void);
extern void bullet_move_type_16(void);
extern void bullet_move_type_17(void);
extern void bullet_move_type_18(void);
extern void bullet_move_type_19(void);
extern void bullet_move_type_20(void);
extern void bullet_move_type_21(void);
extern void bullet_move_type_22(void);
extern void bullet_move_type_23(void);
extern void bullet_move_type_24(void);
extern void bullet_move_type_25(void);
extern void bullet_move_type_26(void);
extern void bullet_move_type_27(void);
extern void bullet_move_type_28(void);
extern void bullet_move_type_29(void);
extern void bullet_move_type_30(void);
extern void bullet_move_type_31(void);
extern void bullet_move_type_32(void);
extern void bullet_move_type_33(void);
extern void bullet_move_type_34(void);
extern void bullet_move_type_35(void);
extern void p1_credit_spend_one(void);
extern void p2_credit_spend_one(void);
extern void scroll_event_palettes(void);
extern void scroll_event_map_loop(void);
extern void scroll_event_speed(void);
extern void scroll_event_line_hold(void);
extern void scroll_event_scenery(void);
extern void scroll_event_sounds(void);
extern void scroll_sound_call(void);
extern void scroll_sound_music_stop(void);
extern void scroll_sound_music_fade(void);
extern void scroll_event_flags(void);
extern void music_play_bgm3(void);
extern void music_play_bgm4(void);
extern void music_play_bgm5(void);
extern void music_play_bgm6(void);
extern void music_play_bgm7(void);
extern void music_play_bgm8(void);
extern u16 D_002526D2[];
extern u16 D_002526F2[];
extern u16 D_00252702[];
extern u16 D_00252722[];
extern u16 stage_scroll_event_lists[];
extern u16 name_entry_side_begin_table[32];
extern u16 name_entry_letter_table[];

#ifdef DEATH_LABEL
extern char credits_publishing[];
extern char credits_and[];
extern char credits_distribution[];
extern char credits_publisher_by[];
extern char credits_arika[];
extern char credits_development_year[];
extern char credits_developer_by[];
extern char credits_cave[];
extern void bullet_type_24_setup(void);
#endif

void debris_frame_addresses_init(void);
void spark_and_wreck_frame_addresses_init(void);

#define CHECK_EXPLOSION_ADDRESS(slot, expected, label, target) do { \
    if ((slot)[0] != (expected)) { \
        printf("error! " label "[" #expected "]\n"); \
    } \
    STORE_ARCADE_ADDRESS_DIRECT(slot, target); \
} while (0)

void checked_pointers_store(void) {
    extern void input_get_p1_held(void);
    extern void input_get_p2_held(void);
    extern void input_get_p1_pressed(void);
    extern void input_get_p2_pressed(void);
    if (g_bullet_setup_addresses[0][0] != 0x0) {
        printf("error! shot_para_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[0], bullet_type_setup_00);
    if (g_bullet_setup_addresses[1][0] != 0x2) {
        printf("error! shot_para_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[1], bullet_type_setup_00);
    if (g_bullet_setup_addresses[2][0] != 0x4) {
        printf("error! shot_para_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[2], bullet_type_setup_00);
    if (g_bullet_setup_addresses[3][0] != 0x6) {
        printf("error! shot_para_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[3], bullet_type_setup_03);
    if (g_bullet_setup_addresses[4][0] != 0x8) {
        printf("error! shot_para_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[4], bullet_type_setup_03);
    if (g_bullet_setup_addresses[5][0] != 0xa) {
        printf("error! shot_para_tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[5], bullet_type_setup_03);
    if (g_bullet_setup_addresses[6][0] != 0xc) {
        printf("error! shot_para_tbl[12]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[6], bullet_type_setup_03);
    if (g_bullet_setup_addresses[7][0] != 0xe) {
        printf("error! shot_para_tbl[14]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[7], bullet_type_setup_00);
    if (g_bullet_setup_addresses[8][0] != 0x10) {
        printf("error! shot_para_tbl[16]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[8], bullet_type_setup_00);
    if (g_bullet_setup_addresses[9][0] != 0x12) {
        printf("error! shot_para_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[9], bullet_type_setup_00);
    if (g_bullet_setup_addresses[10][0] != 0x14) {
        printf("error! shot_para_tbl[20]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[10], bullet_type_setup_00);
    if (g_bullet_setup_addresses[11][0] != 0x16) {
        printf("error! shot_para_tbl[22]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[11], bullet_type_setup_00);
    if (g_bullet_setup_addresses[12][0] != 0x18) {
        printf("error! shot_para_tbl[24]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[12], bullet_type_setup_00);
    if (g_bullet_setup_addresses[13][0] != 0x1a) {
        printf("error! shot_para_tbl[26]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[13], bullet_type_setup_00);
    if (g_bullet_setup_addresses[14][0] != 0x1c) {
        printf("error! shot_para_tbl[28]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[14], bullet_type_setup_00);
    if (g_bullet_setup_addresses[15][0] != 0x1e) {
        printf("error! shot_para_tbl[30]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[15], bullet_type_setup_00);
    if (g_bullet_setup_addresses[16][0] != 0x20) {
        printf("error! shot_para_tbl[32]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[16], bullet_type_setup_00);
    if (g_bullet_setup_addresses[17][0] != 0x22) {
        printf("error! shot_para_tbl[34]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[17], bullet_type_setup_17);
    if (g_bullet_setup_addresses[18][0] != 0x24) {
        printf("error! shot_para_tbl[36]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[18], bullet_type_setup_18);
    if (g_bullet_setup_addresses[19][0] != 0x26) {
        printf("error! shot_para_tbl[38]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[19], bullet_type_setup_19);
    if (g_bullet_setup_addresses[20][0] != 0x28) {
        printf("error! shot_para_tbl[40]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[20], bullet_type_setup_00);
    if (g_bullet_setup_addresses[21][0] != 0x2a) {
        printf("error! shot_para_tbl[42]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[21], bullet_type_setup_00);
    if (g_bullet_setup_addresses[22][0] != 0x2c) {
        printf("error! shot_para_tbl[44]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[22], bullet_type_setup_19);
    if (g_bullet_setup_addresses[23][0] != 0x2e) {
        printf("error! shot_para_tbl[46]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[23], bullet_type_setup_23);
    if (g_bullet_setup_addresses[24][0] != 0x30) {
        printf("error! shot_para_tbl[48]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[24], bullet_type_setup_23);
    if (g_bullet_setup_addresses[25][0] != 0x32) {
        printf("error! shot_para_tbl[50]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[25], bullet_type_setup_00);
    if (g_bullet_setup_addresses[26][0] != 0x34) {
        printf("error! shot_para_tbl[52]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[26], bullet_type_setup_00);
    if (g_bullet_setup_addresses[27][0] != 0x36) {
        printf("error! shot_para_tbl[54]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[27], bullet_type_setup_27);
    if (g_bullet_setup_addresses[28][0] != 0x38) {
        printf("error! shot_para_tbl[56]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[28], bullet_init_from_task);
    if (g_bullet_setup_addresses[29][0] != 0x3a) {
        printf("error! shot_para_tbl[58]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[29], bullet_type_setup_00);
    if (g_bullet_setup_addresses[30][0] != 0x3c) {
        printf("error! shot_para_tbl[60]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[30], bullet_type_setup_30);
    if (g_bullet_setup_addresses[31][0] != 0x3e) {
        printf("error! shot_para_tbl[62]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[31], bullet_type_setup_31);
    if (g_bullet_setup_addresses[32][0] != 0x40) {
        printf("error! shot_para_tbl[64]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[32], bullet_type_setup_32);
    if (g_bullet_setup_addresses[33][0] != 0x42) {
        printf("error! shot_para_tbl[66]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[33], bullet_type_setup_00);
    if (g_bullet_setup_addresses[34][0] != 0x44) {
        printf("error! shot_para_tbl[68]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[34], bullet_type_setup_00);
    if (g_bullet_setup_addresses[35][0] != 0x46) {
        printf("error! shot_para_tbl[70]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[35], bullet_type_setup_03);
#ifdef DEATH_LABEL
    if (g_bullet_setup_addresses[36][0] != 0x48) {
        printf("error! shot_para_tbl[72]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_setup_addresses[36], bullet_init_from_task);
#endif
    if (g_bullet_presets.addresses[0][0] != 0x0) {
        printf("error! shot_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[0], &g_bullet_presets.presets[0].flags);
    if (g_bullet_presets.addresses[1][0] != 0x2) {
        printf("error! shot_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[1], &g_bullet_presets.presets[1].flags);
    if (g_bullet_presets.addresses[2][0] != 0x4) {
        printf("error! shot_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[2], &g_bullet_presets.presets[2].flags);
    if (g_bullet_presets.addresses[3][0] != 0x6) {
        printf("error! shot_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[3], &g_bullet_presets.presets[3].flags);
    if (g_bullet_presets.addresses[4][0] != 0x8) {
        printf("error! shot_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[4], &g_bullet_presets.presets[4].flags);
    if (g_bullet_presets.addresses[5][0] != 0xa) {
        printf("error! shot_tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[5], &g_bullet_presets.presets[5].flags);
    if (g_bullet_presets.addresses[6][0] != 0xc) {
        printf("error! shot_tbl[12]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[6], &g_bullet_presets.presets[6].flags);
    if (g_bullet_presets.addresses[7][0] != 0xe) {
        printf("error! shot_tbl[14]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[7], &g_bullet_presets.presets[7].flags);
    if (g_bullet_presets.addresses[8][0] != 0x10) {
        printf("error! shot_tbl[16]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[8], &g_bullet_presets.presets[8].flags);
    if (g_bullet_presets.addresses[9][0] != 0x12) {
        printf("error! shot_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[9], &g_bullet_presets.presets[9].flags);
    if (g_bullet_presets.addresses[10][0] != 0x14) {
        printf("error! shot_tbl[20]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[10], &g_bullet_presets.presets[10].flags);
    if (g_bullet_presets.addresses[11][0] != 0x16) {
        printf("error! shot_tbl[22]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[11], &g_bullet_presets.presets[11].flags);
    if (g_bullet_presets.addresses[12][0] != 0x18) {
        printf("error! shot_tbl[24]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[12], &g_bullet_presets.presets[12].flags);
    if (g_bullet_presets.addresses[13][0] != 0x1a) {
        printf("error! shot_tbl[26]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[13], &g_bullet_presets.presets[13].flags);
    if (g_bullet_presets.addresses[14][0] != 0x1c) {
        printf("error! shot_tbl[28]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[14], &g_bullet_presets.presets[14].flags);
    if (g_bullet_presets.addresses[15][0] != 0x1e) {
        printf("error! shot_tbl[30]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[15], &g_bullet_presets.presets[15].flags);
    if (g_bullet_presets.addresses[16][0] != 0x20) {
        printf("error! shot_tbl[32]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[16], &g_bullet_presets.presets[16].flags);
    if (g_bullet_presets.addresses[17][0] != 0x22) {
        printf("error! shot_tbl[34]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[17], &g_bullet_presets.presets[17].flags);
    if (g_bullet_presets.addresses[18][0] != 0x24) {
        printf("error! shot_tbl[36]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[18], &g_bullet_presets.presets[18].flags);
    if (g_bullet_presets.addresses[19][0] != 0x26) {
        printf("error! shot_tbl[38]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[19], &g_bullet_presets.presets[19].flags);
    if (g_bullet_presets.addresses[20][0] != 0x28) {
        printf("error! shot_tbl[40]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[20], &g_bullet_presets.presets[20].flags);
    if (g_bullet_presets.addresses[21][0] != 0x2a) {
        printf("error! shot_tbl[42]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[21], &g_bullet_presets.presets[21].flags);
    if (g_bullet_presets.addresses[22][0] != 0x2c) {
        printf("error! shot_tbl[44]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[22], &g_bullet_presets.presets[22].flags);
    if (g_bullet_presets.addresses[23][0] != 0x2e) {
        printf("error! shot_tbl[46]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[23], &g_bullet_presets.presets[23].flags);
    if (g_bullet_presets.addresses[24][0] != 0x30) {
        printf("error! shot_tbl[48]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[24], &g_bullet_presets.presets[24].flags);
    if (g_bullet_presets.addresses[25][0] != 0x32) {
        printf("error! shot_tbl[50]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[25], &g_bullet_presets.presets[25].flags);
    if (g_bullet_presets.addresses[26][0] != 0x34) {
        printf("error! shot_tbl[52]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[26], &g_bullet_presets.presets[26].flags);
    if (g_bullet_presets.addresses[27][0] != 0x36) {
        printf("error! shot_tbl[54]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[27], &g_bullet_presets.presets[27].flags);
    if (g_bullet_presets.addresses[28][0] != 0x38) {
        printf("error! shot_tbl[56]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[28], &g_bullet_presets.presets[28].flags);
    if (g_bullet_presets.addresses[29][0] != 0x3a) {
        printf("error! shot_tbl[58]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[29], &g_bullet_presets.presets[29].flags);
    if (g_bullet_presets.addresses[30][0] != 0x3c) {
        printf("error! shot_tbl[60]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[30], &g_bullet_presets.presets[30].flags);
    if (g_bullet_presets.addresses[31][0] != 0x3e) {
        printf("error! shot_tbl[62]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[31], &g_bullet_presets.presets[31].flags);
    if (g_bullet_presets.addresses[32][0] != 0x40) {
        printf("error! shot_tbl[64]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[32], &g_bullet_presets.presets[32].flags);
    if (g_bullet_presets.addresses[33][0] != 0x42) {
        printf("error! shot_tbl[66]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[33], &g_bullet_presets.presets[33].flags);
    if (g_bullet_presets.addresses[34][0] != 0x44) {
        printf("error! shot_tbl[68]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[34], &g_bullet_presets.presets[34].flags);
    if (g_bullet_presets.addresses[35][0] != 0x46) {
        printf("error! shot_tbl[70]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[35], &g_bullet_presets.presets[35].flags);
#ifdef DEATH_LABEL
    if (g_bullet_presets.addresses[36][0] != 0x48) {
        printf("error! shot_tbl[72]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_presets.addresses[36], &g_bullet_presets.presets[36].flags);
#endif
    if (g_bullet_move_addresses[0][0] != 0x0) {
        printf("error! bulljmp[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[0], bullet_move_type_00);
    if (g_bullet_move_addresses[1][0] != 0x2) {
        printf("error! bulljmp[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[1], bullet_move_type_01);
    if (g_bullet_move_addresses[2][0] != 0x4) {
        printf("error! bulljmp[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[2], bullet_move_type_02);
    if (g_bullet_move_addresses[3][0] != 0x6) {
        printf("error! bulljmp[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[3], bullet_move_type_03);
    if (g_bullet_move_addresses[4][0] != 0x8) {
        printf("error! bulljmp[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[4], bullet_move_type_04);
    if (g_bullet_move_addresses[5][0] != 0xa) {
        printf("error! bulljmp[10]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[5], bullet_move_type_05);
    if (g_bullet_move_addresses[6][0] != 0xc) {
        printf("error! bulljmp[12]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[6], bullet_move_type_06);
    if (g_bullet_move_addresses[7][0] != 0xe) {
        printf("error! bulljmp[14]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[7], bullet_move_type_07);
    if (g_bullet_move_addresses[8][0] != 0x10) {
        printf("error! bulljmp[16]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[8], bullet_move_type_08);
    if (g_bullet_move_addresses[9][0] != 0x12) {
        printf("error! bulljmp[18]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[9], bullet_move_type_09);
    if (g_bullet_move_addresses[10][0] != 0x14) {
        printf("error! bulljmp[20]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[10], bullet_move_type_10);
    if (g_bullet_move_addresses[11][0] != 0x16) {
        printf("error! bulljmp[22]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[11], bullet_move_type_11);
    if (g_bullet_move_addresses[12][0] != 0x18) {
        printf("error! bulljmp[24]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[12], bullet_move_type_12);
    if (g_bullet_move_addresses[13][0] != 0x1a) {
        printf("error! bulljmp[26]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[13], bullet_move_type_13);
    if (g_bullet_move_addresses[14][0] != 0x1c) {
        printf("error! bulljmp[28]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[14], bullet_move_type_10);
    if (g_bullet_move_addresses[15][0] != 0x1e) {
        printf("error! bulljmp[30]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[15], bullet_move_type_10);
    if (g_bullet_move_addresses[16][0] != 0x20) {
        printf("error! bulljmp[32]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[16], bullet_move_type_16);
    if (g_bullet_move_addresses[17][0] != 0x22) {
        printf("error! bulljmp[34]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[17], bullet_move_type_17);
    if (g_bullet_move_addresses[18][0] != 0x24) {
        printf("error! bulljmp[36]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[18], bullet_move_type_18);
    if (g_bullet_move_addresses[19][0] != 0x26) {
        printf("error! bulljmp[38]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[19], bullet_move_type_19);
    if (g_bullet_move_addresses[20][0] != 0x28) {
        printf("error! bulljmp[40]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[20], bullet_move_type_20);
    if (g_bullet_move_addresses[21][0] != 0x2a) {
        printf("error! bulljmp[42]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[21], bullet_move_type_21);
    if (g_bullet_move_addresses[22][0] != 0x2c) {
        printf("error! bulljmp[44]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[22], bullet_move_type_22);
    if (g_bullet_move_addresses[23][0] != 0x2e) {
        printf("error! bulljmp[46]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[23], bullet_move_type_23);
    if (g_bullet_move_addresses[24][0] != 0x30) {
        printf("error! bulljmp[48]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[24], bullet_move_type_24);
    if (g_bullet_move_addresses[25][0] != 0x32) {
        printf("error! bulljmp[50]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[25], bullet_move_type_25);
    if (g_bullet_move_addresses[26][0] != 0x34) {
        printf("error! bulljmp[52]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[26], bullet_move_type_26);
    if (g_bullet_move_addresses[27][0] != 0x36) {
        printf("error! bulljmp[54]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[27], bullet_move_type_27);
    if (g_bullet_move_addresses[28][0] != 0x38) {
        printf("error! bulljmp[56]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[28], bullet_move_type_28);
    if (g_bullet_move_addresses[29][0] != 0x3a) {
        printf("error! bulljmp[58]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[29], bullet_move_type_29);
    if (g_bullet_move_addresses[30][0] != 0x3c) {
        printf("error! bulljmp[60]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[30], bullet_move_type_30);
    if (g_bullet_move_addresses[31][0] != 0x3e) {
        printf("error! bulljmp[62]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[31], bullet_move_type_31);
    if (g_bullet_move_addresses[32][0] != 0x40) {
        printf("error! bulljmp[64]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[32], bullet_move_type_32);
    if (g_bullet_move_addresses[33][0] != 0x42) {
        printf("error! bulljmp[66]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[33], bullet_move_type_33);
    if (g_bullet_move_addresses[34][0] != 0x44) {
        printf("error! bulljmp[68]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[34], bullet_move_type_34);
    if (g_bullet_move_addresses[35][0] != 0x46) {
        printf("error! bulljmp[70]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[35], bullet_move_type_35);
#ifdef DEATH_LABEL
    if (g_bullet_move_addresses[36][0] != 0x48) {
        printf("error! bulljmp[72]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_move_addresses[36], bullet_type_24_setup);
#endif
    if (g_bullet_motion.small_frame_lists[0][0] != 0x0) {
        printf("error! bull_n02tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[0], g_bullet_motion.small_frames[0]);
    if (g_bullet_motion.small_frame_lists[1][0] != 0x2) {
        printf("error! bull_n02tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[1], g_bullet_motion.small_frames[1]);
    if (g_bullet_motion.small_frame_lists[2][0] != 0x4) {
        printf("error! bull_n02tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[2], g_bullet_motion.small_frames[2]);
    if (g_bullet_motion.small_frame_lists[3][0] != 0x6) {
        printf("error! bull_n02tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[3], g_bullet_motion.small_frames[3]);
    if (g_bullet_motion.small_frame_lists[4][0] != 0x8) {
        printf("error! bull_n02tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[4], g_bullet_motion.small_frames[4]);
    if (g_bullet_motion.small_frame_lists[5][0] != 0xa) {
        printf("error! bull_n02tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[5], g_bullet_motion.small_frames[5]);
    if (g_bullet_motion.small_frame_lists[6][0] != 0xc) {
        printf("error! bull_n02tbl[12]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[6], g_bullet_motion.small_frames[6]);
    if (g_bullet_motion.small_frame_lists[7][0] != 0xe) {
        printf("error! bull_n02tbl[14]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[7], g_bullet_motion.small_frames[7]);
    if (g_bullet_motion.small_frame_lists[8][0] != 0x10) {
        printf("error! bull_n02tbl[16]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.small_frame_lists[8], g_bullet_motion.small_frames[8]);
    if (g_bullet_motion.alternate_frame_lists[0][0] != 0x0) {
        printf("error! bull_n15tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[0], g_bullet_motion.alternate_frames[0]);
    if (g_bullet_motion.alternate_frame_lists[1][0] != 0x2) {
        printf("error! bull_n15tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[1], g_bullet_motion.alternate_frames[1]);
    if (g_bullet_motion.alternate_frame_lists[2][0] != 0x4) {
        printf("error! bull_n15tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[2], g_bullet_motion.alternate_frames[2]);
    if (g_bullet_motion.alternate_frame_lists[3][0] != 0x6) {
        printf("error! bull_n15tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[3], g_bullet_motion.alternate_frames[3]);
    if (g_bullet_motion.alternate_frame_lists[4][0] != 0x8) {
        printf("error! bull_n15tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[4], g_bullet_motion.alternate_frames[4]);
    if (g_bullet_motion.alternate_frame_lists[5][0] != 0xa) {
        printf("error! bull_n15tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[5], g_bullet_motion.alternate_frames[5]);
    if (g_bullet_motion.alternate_frame_lists[6][0] != 0xc) {
        printf("error! bull_n15tbl[12]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[6], g_bullet_motion.alternate_frames[6]);
    if (g_bullet_motion.alternate_frame_lists[7][0] != 0xe) {
        printf("error! bull_n15tbl[14]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[7], g_bullet_motion.alternate_frames[7]);
    if (g_bullet_motion.alternate_frame_lists[8][0] != 0x10) {
        printf("error! bull_n15tbl[16]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_bullet_motion.alternate_frame_lists[8], g_bullet_motion.alternate_frames[0]);
    if (g_bullet_motion.velocity_octants[0].routine[0] != 0x0) {
        printf("error! bull_spdjmp[0]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[0].routine, velocity_octant_keep);
    if (g_bullet_motion.velocity_octants[1].routine[0] != 0x4) {
        printf("error! bull_spdjmp[4]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[1].routine, velocity_octant_swap);
    if (g_bullet_motion.velocity_octants[2].routine[0] != 0x8) {
        printf("error! bull_spdjmp[8]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[2].routine, velocity_octant_swap_negate_y);
    if (g_bullet_motion.velocity_octants[3].routine[0] != 0xc) {
        printf("error! bull_spdjmp[12]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[3].routine, velocity_octant_negate_y);
    if (g_bullet_motion.velocity_octants[4].routine[0] != 0x10) {
        printf("error! bull_spdjmp[16]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[4].routine, velocity_octant_negate_both);
    if (g_bullet_motion.velocity_octants[5].routine[0] != 0x14) {
        printf("error! bull_spdjmp[20]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[5].routine, velocity_octant_swap_negate_both);
    if (g_bullet_motion.velocity_octants[6].routine[0] != 0x18) {
        printf("error! bull_spdjmp[24]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[6].routine, velocity_octant_negate_y_swap);
    if (g_bullet_motion.velocity_octants[7].routine[0] != 0x1c) {
        printf("error! bull_spdjmp[28]\n");
    }
    STORE_POINTER_DIRECT(g_bullet_motion.velocity_octants[7].routine, velocity_octant_negate_x);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[0].frames, 0, "exp_tbl", &explosion_script_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[0].timings, 2, "exp_tbl", explosion_timings_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[1].frames, 4, "exp_tbl", &explosion_script_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[1].timings, 6, "exp_tbl", explosion_timings_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[2].frames, 8, "exp_tbl", &explosion_script_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[2].timings, 10, "exp_tbl", explosion_timings_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[3].frames, 12, "exp_tbl", &explosion_script_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[3].timings, 14, "exp_tbl", explosion_timings_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[4].frames, 16, "exp_tbl", &explosion_script_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[4].timings, 18, "exp_tbl", explosion_timings_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[5].frames, 20, "exp_tbl", &explosion_script_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[5].timings, 22, "exp_tbl", explosion_timings_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[6].frames, 24, "exp_tbl", &explosion_script_12);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[6].timings, 26, "exp_tbl", explosion_timings_12);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[7].frames, 28, "exp_tbl", &explosion_script_14);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[7].timings, 30, "exp_tbl", explosion_timings_14);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[8].frames, 32, "exp_tbl", &explosion_script_16);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[8].timings, 34, "exp_tbl", explosion_timings_16);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[9].frames, 36, "exp_tbl", &explosion_script_18);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[9].timings, 38, "exp_tbl", explosion_timings_18);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[10].frames, 40, "exp_tbl", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[10].timings, 42, "exp_tbl", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[11].frames, 44, "exp_tbl", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[11].timings, 46, "exp_tbl", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[12].frames, 48, "exp_tbl", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[12].timings, 50, "exp_tbl", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[13].frames, 52, "exp_tbl", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[13].timings, 54, "exp_tbl", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[14].frames, 56, "exp_tbl", &explosion_scripts_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[14].timings, 58, "exp_tbl", explosion_timings_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[15].frames, 60, "exp_tbl", &explosion_scripts_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[15].timings, 62, "exp_tbl", explosion_timings_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[16].frames, 64, "exp_tbl", &explosion_scripts_32);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[16].timings, 66, "exp_tbl", explosion_scripts_33.timings);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[17].frames, 68, "exp_tbl", &explosion_script_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[17].timings, 70, "exp_tbl", explosion_timings_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[18].frames, 72, "exp_tbl", &explosion_script_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[18].timings, 74, "exp_tbl", explosion_timings_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[19].frames, 76, "exp_tbl", &explosion_script_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[19].timings, 78, "exp_tbl", explosion_timings_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[20].frames, 80, "exp_tbl", &explosion_script_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[20].timings, 82, "exp_tbl", explosion_timings_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[21].frames, 84, "exp_tbl", &explosion_script_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[21].timings, 86, "exp_tbl", explosion_timings_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[22].frames, 88, "exp_tbl", &explosion_script_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[22].timings, 90, "exp_tbl", explosion_timings_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[23].frames, 92, "exp_tbl", &explosion_script_12);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[23].timings, 94, "exp_tbl", explosion_timings_12);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[24].frames, 96, "exp_tbl", &explosion_script_14);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[24].timings, 98, "exp_tbl", explosion_timings_14);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[25].frames, 100, "exp_tbl", &explosion_script_16);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[25].timings, 102, "exp_tbl", explosion_timings_16);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[26].frames, 104, "exp_tbl", &explosion_script_18);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[26].timings, 106, "exp_tbl", explosion_timings_18);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[27].frames, 108, "exp_tbl", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[27].timings, 110, "exp_tbl", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[28].frames, 112, "exp_tbl", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[28].timings, 114, "exp_tbl", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[29].frames, 116, "exp_tbl", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[29].timings, 118, "exp_tbl", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[30].frames, 120, "exp_tbl", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[30].timings, 122, "exp_tbl", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[31].frames, 124, "exp_tbl", &explosion_scripts_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[31].timings, 126, "exp_tbl", explosion_timings_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[32].frames, 128, "exp_tbl", &explosion_scripts_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[32].timings, 130, "exp_tbl", explosion_timings_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[33].frames, 132, "exp_tbl", &explosion_scripts_32);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts[33].timings, 134, "exp_tbl", explosion_scripts_33.timings);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[0].frames, 0, "exp_tbl_80", &explosion_script_b_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[0].timings, 2, "exp_tbl_80", explosion_timings_b_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[1].frames, 4, "exp_tbl_80", &explosion_script_b_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[1].timings, 6, "exp_tbl_80", explosion_timings_b_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[2].frames, 8, "exp_tbl_80", &explosion_script_b_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[2].timings, 10, "exp_tbl_80", explosion_timings_b_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[3].frames, 12, "exp_tbl_80", &explosion_script_b_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[3].timings, 14, "exp_tbl_80", explosion_timings_b_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[4].frames, 16, "exp_tbl_80", &explosion_script_b_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[4].timings, 18, "exp_tbl_80", explosion_timings_b_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[5].frames, 20, "exp_tbl_80", &explosion_script_b_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[5].timings, 22, "exp_tbl_80", explosion_timings_b_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[6].frames, 24, "exp_tbl_80", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[6].timings, 26, "exp_tbl_80", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[7].frames, 28, "exp_tbl_80", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[7].timings, 30, "exp_tbl_80", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[8].frames, 32, "exp_tbl_80", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[8].timings, 34, "exp_tbl_80", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[9].frames, 36, "exp_tbl_80", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[9].timings, 38, "exp_tbl_80", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[10].frames, 40, "exp_tbl_80", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[10].timings, 42, "exp_tbl_80", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[11].frames, 44, "exp_tbl_80", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[11].timings, 46, "exp_tbl_80", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[12].frames, 48, "exp_tbl_80", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[12].timings, 50, "exp_tbl_80", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[13].frames, 52, "exp_tbl_80", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[13].timings, 54, "exp_tbl_80", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[14].frames, 56, "exp_tbl_80", &explosion_scripts_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[14].timings, 58, "exp_tbl_80", explosion_timings_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[15].frames, 60, "exp_tbl_80", &explosion_scripts_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[15].timings, 62, "exp_tbl_80", explosion_timings_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[16].frames, 64, "exp_tbl_80", &explosion_scripts_32);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[16].timings, 66, "exp_tbl_80", explosion_scripts_33.timings);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[17].frames, 68, "exp_tbl_80", &explosion_script_b_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[17].timings, 70, "exp_tbl_80", explosion_timings_b_00);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[18].frames, 72, "exp_tbl_80", &explosion_script_b_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[18].timings, 74, "exp_tbl_80", explosion_timings_b_02);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[19].frames, 76, "exp_tbl_80", &explosion_script_b_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[19].timings, 78, "exp_tbl_80", explosion_timings_b_04);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[20].frames, 80, "exp_tbl_80", &explosion_script_b_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[20].timings, 82, "exp_tbl_80", explosion_timings_b_06);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[21].frames, 84, "exp_tbl_80", &explosion_script_b_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[21].timings, 86, "exp_tbl_80", explosion_timings_b_08);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[22].frames, 88, "exp_tbl_80", &explosion_script_b_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[22].timings, 90, "exp_tbl_80", explosion_timings_b_10);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[23].frames, 92, "exp_tbl_80", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[23].timings, 94, "exp_tbl_80", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[24].frames, 96, "exp_tbl_80", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[24].timings, 98, "exp_tbl_80", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[25].frames, 100, "exp_tbl_80", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[25].timings, 102, "exp_tbl_80", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[26].frames, 104, "exp_tbl_80", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[26].timings, 106, "exp_tbl_80", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[27].frames, 108, "exp_tbl_80", &explosion_scripts_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[27].timings, 110, "exp_tbl_80", explosion_timings_20);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[28].frames, 112, "exp_tbl_80", &explosion_scripts_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[28].timings, 114, "exp_tbl_80", explosion_timings_22);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[29].frames, 116, "exp_tbl_80", &explosion_scripts_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[29].timings, 118, "exp_tbl_80", explosion_timings_24);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[30].frames, 120, "exp_tbl_80", &explosion_scripts_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[30].timings, 122, "exp_tbl_80", explosion_timings_26);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[31].frames, 124, "exp_tbl_80", &explosion_scripts_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[31].timings, 126, "exp_tbl_80", explosion_timings_28);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[32].frames, 128, "exp_tbl_80", &explosion_scripts_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[32].timings, 130, "exp_tbl_80", explosion_timings_30);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[33].frames, 132, "exp_tbl_80", &explosion_scripts_32);
    CHECK_EXPLOSION_ADDRESS(explosion_scripts_b[33].timings, 134, "exp_tbl_80", explosion_scripts_33.timings);
#ifdef DDPDOJ_PC
    debris_frame_addresses_init();
#else
    if (debris_pattern_0[67] != 0x3) {
        printf("error! hah_n00[3]\n");
    }
    STORE_POINTER_DIRECT(debris_pattern_0 + 67, debris_pattern_0);
    if (debris_pattern_1[67] != 0x3) {
        printf("error! hah_n01[3]\n");
    }
    STORE_POINTER_DIRECT(debris_pattern_1 + 67, debris_pattern_1);
    if (debris_pattern_2[67] != 0x3) {
        printf("error! hah_n02[3]\n");
    }
    STORE_POINTER_DIRECT(debris_pattern_2 + 67, debris_pattern_2);
    if (debris_pattern_3[67] != 0x3) {
        printf("error! hah_n03[3]\n");
    }
    STORE_POINTER_DIRECT(debris_pattern_3 + 67, debris_pattern_3);
    if (debris_pattern_4[67] != 0x3) {
        printf("error! hah_n04[3]\n");
    }
    STORE_POINTER_DIRECT(debris_pattern_4 + 67, debris_pattern_4);
#endif
    if (((u16 *)debris_random_patterns)[0] != 0x0) {
        printf("error! hah_random_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(((u16 *)debris_random_patterns), debris_pattern_0);
    if (debris_random_patterns[2] != 0x2) {
        printf("error! hah_random_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(debris_random_patterns + 2, debris_pattern_2);
    if (debris_random_patterns[4] != 0x4) {
        printf("error! hah_random_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(debris_random_patterns + 4, debris_pattern_3);
    if (debris_random_patterns[6] != 0x6) {
        printf("error! hah_random_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(debris_random_patterns + 6, debris_pattern_4);
#ifdef DDPDOJ_PC
    spark_and_wreck_frame_addresses_init();
#else
    if (spark_spans_by_laser_power[16] != 0x8) {
        printf("error! tili_a[8]\n");
    }
    STORE_POINTER_DIRECT(spark_spans_by_laser_power + 16, spark_frames_small_0);
    if (spark_spans_by_laser_power[32] != 0x8) {
        printf("error! tili_a2[8]\n");
    }
    STORE_POINTER_DIRECT(spark_spans_by_laser_power + 32, spark_frames_small_1);
    if (spark_spans_by_laser_power[48] != 0x8) {
        printf("error! tili_a3[8]\n");
    }
    STORE_POINTER_DIRECT(spark_spans_by_laser_power + 48, spark_frames_small_2);
    if (spark_setup_laser[8] != 0x8) {
        printf("error! tili_b[8]\n");
    }
    STORE_POINTER_DIRECT(spark_setup_laser + 8, spark_frames_long_0);
    if (spark_frames_long_1[80] != 0x8) {
        printf("error! tili_d1[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 80, spark_frames_long_1);
    if (spark_frames_long_1[96] != 0x8) {
        printf("error! tili_d2[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 96, spark_frames_long_1);
    if (spark_frames_long_1[112] != 0x8) {
        printf("error! tili_d3[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 112, spark_frames_long_1);
    if (spark_frames_long_1[128] != 0x8) {
        printf("error! tili_d4[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 128, spark_frames_long_1);
    if (spark_frames_long_1[144] != 0x8) {
        printf("error! tili_d5[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 144, spark_frames_long_1);
    if (spark_frames_long_1[160] != 0x8) {
        printf("error! tili_d6[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 160, spark_frames_long_1);
    if (spark_frames_long_1[176] != 0x8) {
        printf("error! tili_d7[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 176, spark_frames_long_1);
    if (spark_frames_long_1[192] != 0x8) {
        printf("error! tili_d8[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 192, spark_frames_long_1);
    if (spark_frames_long_1[208] != 0x8) {
        printf("error! tili_d9[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 208, spark_frames_long_1);
    if (spark_frames_long_1[224] != 0x8) {
        printf("error! tili_d10[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 224, spark_frames_long_1);
    if (spark_frames_long_1[240] != 0x8) {
        printf("error! tili_d11[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 240, spark_frames_long_1);
    if (spark_frames_long_1[256] != 0x8) {
        printf("error! tili_d12[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 256, spark_frames_long_1);
    if (spark_frames_long_1[272] != 0x8) {
        printf("error! tili_d13[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 272, spark_frames_long_1);
    if (spark_frames_long_1[288] != 0x8) {
        printf("error! tili_d14[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 288, spark_frames_long_1);
    if (spark_frames_long_1[304] != 0x8) {
        printf("error! tili_d15[8]\n");
    }
    STORE_POINTER_DIRECT(spark_frames_long_1 + 304, spark_frames_long_1);
    if (wreck_frames_11[16] != 0x8) {
        printf("error! zan_n0[8]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 16, wreck_frames_00);
    if (wreck_frames_11[18] != 0xa) {
        printf("error! zan_n0[10]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 18, wreck_frames_01);
    if (wreck_frames_11[20] != 0xc) {
        printf("error! zan_n0[12]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 20, wreck_frames_02);
    STORE_POINTER_DIRECT(wreck_frames_11 + 32, wreck_frames_03);
    if (wreck_frames_11[34] != 0xa) {
        printf("error! zan_n1[10]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 34, wreck_frames_04);
    if (wreck_frames_11[36] != 0xc) {
        printf("error! zan_n1[12]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 36, wreck_frames_05);
    if (wreck_frames_11[48] != 0x8) {
        printf("error! zan_n2[8]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 48, wreck_frames_06);
    if (wreck_frames_11[50] != 0xa) {
        printf("error! zan_n2[10]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 50, wreck_frames_07);
    if (wreck_frames_11[52] != 0xc) {
        printf("error! zan_n2[12]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 52, wreck_frames_08);
    if (wreck_frames_11[64] != 0x8) {
        printf("error! zan_n3[8]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 64, wreck_frames_09);
    if (wreck_frames_11[66] != 0xa) {
        printf("error! zan_n3[10]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 66, wreck_frames_10);
    if (wreck_frames_11[68] != 0xc) {
        printf("error! zan_n3[12]\n");
    }
    STORE_POINTER_DIRECT(wreck_frames_11 + 68, wreck_frames_11);
#endif
    if (ending_fade_in_table[4] != 0x4) {
        printf("error! end_fadein_tbl[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_table + 4, ((u16 *)ending_fade_in_table_at_4));
    if (ending_fade_in_table[11] != 0xb) {
        printf("error! end_fadein_tbl[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_table + 11, ending_fade_in_05);
    if (ending_fade_in_table[18] != 0x12) {
        printf("error! end_fadein_tbl[18]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_table + 18, ending_fade_in_09);
    if (ending_fade_in_group_0[4] != 0x4) {
        printf("error! end_fadein_g_tbl0[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_0 + 4, ending_fade_in_05);
    if (ending_fade_in_group_0[11] != 0xb) {
        printf("error! end_fadein_g_tbl0[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_0 + 11, ending_fade_in_09);
    if (ending_fade_in_group_1[4] != 0x4) {
        printf("error! end_fadein_g_tbl1[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_1 + 4, ending_fade_in_05);
    if (ending_fade_in_group_1[11] != 0xb) {
        printf("error! end_fadein_g_tbl1[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_1 + 11, ending_fade_in_09);
    if (ending_fade_in_group_2[4] != 0x4) {
        printf("error! end_fadein_g_tbl2[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_2 + 4, ending_fade_in_05);
    if (ending_fade_in_group_2[11] != 0xb) {
        printf("error! end_fadein_g_tbl2[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_2 + 11, ending_fade_in_09);
    if (ending_fade_in_group_3[4] != 0x4) {
        printf("error! end_fadein_g_tbl3[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_3 + 4, ending_fade_in_05);
    if (ending_fade_in_group_3[11] != 0xb) {
        printf("error! end_fadein_g_tbl3[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_3 + 11, ending_fade_in_09);
    if (ending_fade_in_group_4[4] != 0x4) {
        printf("error! end_fadein_g_tbl4[4]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_4 + 4, ending_fade_in_05);
    if (ending_fade_in_group_4[11] != 0xb) {
        printf("error! end_fadein_g_tbl4[11]\n");
    }
    STORE_POINTER_DIRECT(ending_fade_in_group_4 + 11, ending_fade_in_09);
    if (g_credits_script.lines[0].text[0] != 0x3) {
        printf("error! stf_tbl[3]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[0].text, credits_text_00);
    if (g_credits_script.lines[1].text[0] != 0x8) {
        printf("error! stf_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[1].text, credits_text_01);
    if (g_credits_script.lines[2].text[0] != 0xd) {
        printf("error! stf_tbl[13]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[2].text, credits_text_02);
    if (g_credits_script.lines[3].text[0] != 0x12) {
        printf("error! stf_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[3].text, credits_text_03);
    if (g_credits_script.lines[4].text[0] != 0x17) {
        printf("error! stf_tbl[23]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[4].text, credits_text_04);
    if (g_credits_script.lines[5].text[0] != 0x1c) {
        printf("error! stf_tbl[28]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[5].text, credits_text_05);
    if (g_credits_script.lines[6].text[0] != 0x21) {
        printf("error! stf_tbl[33]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[6].text, credits_text_04);
    if (g_credits_script.lines[7].text[0] != 0x26) {
        printf("error! stf_tbl[38]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[7].text, credits_text_07);
    if (g_credits_script.lines[8].text[0] != 0x2b) {
        printf("error! stf_tbl[43]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[8].text, credits_text_08);
    if (g_credits_script.lines[9].text[0] != 0x30) {
        printf("error! stf_tbl[48]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[9].text, credits_text_09);
    if (g_credits_script.lines[10].text[0] != 0x35) {
        printf("error! stf_tbl[53]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[10].text, credits_text_10);
    if (g_credits_script.lines[11].text[0] != 0x3a) {
        printf("error! stf_tbl[58]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[11].text, credits_text_11);
    if (g_credits_script.lines[12].text[0] != 0x3f) {
        printf("error! stf_tbl[63]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[12].text, credits_text_12);
    if (g_credits_script.lines[13].text[0] != 0x44) {
        printf("error! stf_tbl[68]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[13].text, credits_text_13);
    if (g_credits_script.lines[14].text[0] != 0x49) {
        printf("error! stf_tbl[73]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[14].text, credits_text_10);
    if (g_credits_script.lines[15].text[0] != 0x4e) {
        printf("error! stf_tbl[78]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[15].text, credits_text_15);
    if (g_credits_script.lines[16].text[0] != 0x53) {
        printf("error! stf_tbl[83]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[16].text, credits_text_16);
    if (g_credits_script.lines[17].text[0] != 0x58) {
        printf("error! stf_tbl[88]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[17].text, credits_text_17);
    if (g_credits_script.lines[18].text[0] != 0x5d) {
        printf("error! stf_tbl[93]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[18].text, credits_text_16);
    if (g_credits_script.lines[19].text[0] != 0x62) {
        printf("error! stf_tbl[98]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[19].text, credits_text_12);
    if (g_credits_script.lines[20].text[0] != 0x67) {
        printf("error! stf_tbl[103]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[20].text, credits_text_20);
    if (g_credits_script.lines[21].text[0] != 0x6c) {
        printf("error! stf_tbl[108]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[21].text, credits_text_12);
    if (g_credits_script.lines[22].text[0] != 0x71) {
        printf("error! stf_tbl[113]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[22].text, credits_text_22);
    if (g_credits_script.lines[23].text[0] != 0x76) {
        printf("error! stf_tbl[118]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[23].text, credits_text_23);
    if (g_credits_script.lines[24].text[0] != 0x7b) {
        printf("error! stf_tbl[123]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[24].text, credits_text_24);
    if (g_credits_script.lines[25].text[0] != 0x80) {
        printf("error! stf_tbl[128]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[25].text, credits_text_25);
    if (g_credits_script.lines[26].text[0] != 0x85) {
        printf("error! stf_tbl[133]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[26].text, credits_text_26);
    if (g_credits_script.lines[27].text[0] != 0x8a) {
        printf("error! stf_tbl[138]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[27].text, credits_text_27);
    if (g_credits_script.lines[28].text[0] != 0x8f) {
        printf("error! stf_tbl[143]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[28].text, credits_text_28);
    if (g_credits_script.lines[29].text[0] != 0x94) {
        printf("error! stf_tbl[148]\n");
    }
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[29].text, credits_text_29);
    if (g_credits_script.lines[30].text[0] != 0x99) {
        printf("error! stf_tbl[153]\n");
    }
#ifdef DEATH_LABEL
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[30].text, credits_text_30);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[31].text, credits_publishing);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[32].text, credits_and);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[33].text, credits_distribution);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[34].text, credits_publisher_by);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[35].text, credits_arika);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[36].text, credits_development_year);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[37].text, credits_developer_by);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[38].text, credits_cave);
#else
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[30].text, credits_text_30);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[31].text, credits_text_31);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[32].text, credits_text_32);
    STORE_ARCADE_ADDRESS_DIRECT(g_credits_script.lines[33].text, credits_text_33);
#endif
    if (scroll_event_routines[0] != 0x0) {
        printf("error! groevent_tbl[0]\n");
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(scroll_event_palettes);
    ((u16 *)scroll_event_routines)[0] = reg_tmp.h[1];
    D_002526D2[0] = reg_tmp.h[0];
    if (scroll_event_routines[2] != 0x2) {
        printf("error! groevent_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 2, scroll_event_map_loop);
    if (scroll_event_routines[4] != 0x4) {
        printf("error! groevent_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 4, scroll_event_speed);
    if (scroll_event_routines[6] != 0x6) {
        printf("error! groevent_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 6, scroll_event_line_hold);
    if (scroll_event_routines[8] != 0x8) {
        printf("error! groevent_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 8, scroll_event_scenery);
    if (scroll_event_routines[10] != 0xa) {
        printf("error! groevent_tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 10, scroll_event_sounds);
    if (scroll_event_routines[12] != 0xc) {
        printf("error! groevent_tbl[12]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_event_routines + 12, scroll_event_flags);
    if (scroll_sound_routines[0] != 0x0) {
        printf("error! gev_snd_proc_tbl[0]\n");
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(scroll_sound_call);
    ((u16 *)scroll_sound_routines)[0] = reg_tmp.h[1];
    D_002526F2[0] = reg_tmp.h[0];
    if (scroll_sound_routines[2] != 0x2) {
        printf("error! gev_snd_proc_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_sound_routines + 2, scroll_sound_music_stop);
    if (scroll_sound_routines[4] != 0x4) {
        printf("error! gev_snd_proc_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(scroll_sound_routines + 4, scroll_sound_music_fade);
    if (stage_map_palettes[0] != 0x0) {
        printf("error! bg_pal_tbl[0]\n");
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(g_stage1_map_palettes);
    ((u16 *)stage_map_palettes)[0] = reg_tmp.h[1];
    D_00252702[0] = reg_tmp.h[0];
    if (stage_map_palettes[2] != 0x2) {
        printf("error! bg_pal_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage_map_palettes + 2, g_stage2_map_palettes);
    if (stage_map_palettes[4] != 0x4) {
        printf("error! bg_pal_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage_map_palettes + 4, g_stage3_map_palettes);
    if (stage_map_palettes[6] != 0x6) {
        printf("error! bg_pal_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage_map_palettes + 6, g_stage4_map_palettes);
    if (stage_map_palettes[8] != 0x8) {
        printf("error! bg_pal_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage_map_palettes + 8, g_stage5_map_palettes);
    if (stage_maps[0] != 0x0) {
        printf("error! stg_tbl[0]\n");
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(g_stage1_map);
    ((u16 *)stage_maps)[0] = reg_tmp.h[1];
    D_00252722[0] = reg_tmp.h[0];
    if (stage_maps[2] != 0x2) {
        printf("error! stg_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage_maps + 2, g_stage2_map);
    if (stage_maps[4] != 0x4) {
        printf("error! stg_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage_maps + 4, g_stage3_map);
    if (stage_maps[6] != 0x6) {
        printf("error! stg_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage_maps + 6, g_stage4_map);
    if (stage_maps[8] != 0x8) {
        printf("error! stg_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage_maps + 8, g_stage5_map);
    if (stage1_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg1_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_event_lists, stage1_scroll_events);
    if (stage1_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg1_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_event_lists + 2, stage1_plane2_scroll_events);
    if (stage2_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg2_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_event_lists, stage2_scroll_events);
    if (stage2_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg2_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_event_lists + 2, stage2_plane2_scroll_events);
    if (stage3_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg3_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_event_lists, stage3_scroll_events);
    if (stage3_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg3_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_event_lists + 2, stage3_plane2_scroll_events);
    if (stage4_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg4_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_event_lists, stage4_scroll_events);
    if (stage4_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg4_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_event_lists + 2, stage4_plane2_scroll_events);
    if (stage5_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg5_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_event_lists, stage5_scroll_events);
    if (stage5_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg5_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_event_lists + 2, stage5_plane2_scroll_events);
    if (stage_scroll_event_lists[0] != 0x0) {
        printf("error! gro_stg_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage_scroll_event_lists, stage1_scroll_event_lists);
    if (stage_scroll_event_lists[2] != 0x2) {
        printf("error! gro_stg_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage_scroll_event_lists + 2, stage2_scroll_event_lists);
    if (stage_scroll_event_lists[4] != 0x4) {
        printf("error! gro_stg_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage_scroll_event_lists + 4, stage3_scroll_event_lists);
    if (stage_scroll_event_lists[6] != 0x6) {
        printf("error! gro_stg_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage_scroll_event_lists + 6, stage4_scroll_event_lists);
    if (stage_scroll_event_lists[8] != 0x8) {
        printf("error! gro_stg_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage_scroll_event_lists + 8, stage5_scroll_event_lists);
    if (stage1_scroll_palettes[0] != 0x0) {
        printf("error! avram_pal_tbl1[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes, stage1_palette_00);
    if (stage1_scroll_palettes[3] != 0x3) {
        printf("error! avram_pal_tbl1[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 3, stage1_palette_01);
    if (stage1_scroll_palettes[6] != 0x6) {
        printf("error! avram_pal_tbl1[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 6, stage1_palette_03);
    if (stage1_scroll_palettes[9] != 0x9) {
        printf("error! avram_pal_tbl1[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 9, stage1_palette_04);
    if (stage1_scroll_palettes[12] != 0xc) {
        printf("error! avram_pal_tbl1[12]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 12, stage1_scroll_palettes_at_12);
    if (stage1_scroll_palettes[15] != 0xf) {
        printf("error! avram_pal_tbl1[15]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 15, stage1_palette_07);
    if (stage1_scroll_palettes[18] != 0x12) {
        printf("error! avram_pal_tbl1[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 18, palette_black);
    if (stage1_scroll_palettes[21] != 0x15) {
        printf("error! avram_pal_tbl1[21]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 21, stage1_palette_10);
    if (stage1_scroll_palettes[24] != 0x18) {
        printf("error! avram_pal_tbl1[24]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 24, stage_sprite_colors_1a);
    if (stage1_scroll_palettes[27] != 0x1b) {
        printf("error! avram_pal_tbl1[27]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 27, stage1_palette_13);
    if (stage1_scroll_palettes[30] != 0x1e) {
        printf("error! avram_pal_tbl1[30]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 30, stage_sprite_colors_1c);
    if (stage1_scroll_palettes[33] != 0x21) {
        printf("error! avram_pal_tbl1[33]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 33, boss_flash_restore_colors);
    if (stage1_scroll_palettes[36] != 0x24) {
        printf("error! avram_pal_tbl1[36]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 36, stage1_palette_18);
    if (stage1_scroll_palettes[39] != 0x27) {
        printf("error! avram_pal_tbl1[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 39, stage_sprite_colors_1f);
    if (stage1_scroll_palettes[42] != 0x2a) {
        printf("error! avram_pal_tbl1[42]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 42, stage1_midboss_sprite_colors[1]);
    if (stage1_scroll_palettes[45] != 0x2d) {
        printf("error! avram_pal_tbl1[45]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 45, stage1_midboss_sprite_colors[0]);
    if (stage1_scroll_palettes[48] != 0x30) {
        printf("error! avram_pal_tbl1[48]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 48, stage1_scroll_palettes_at_48);
    if (stage1_scroll_palettes[51] != 0x33) {
        printf("error! avram_pal_tbl1[51]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 51, stage1_midboss_sprite_colors[2]);
    if (stage1_scroll_palettes[54] != 0x36) {
        printf("error! avram_pal_tbl1[54]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 54, stage1_midboss_sprite_colors[3]);
    if (stage1_scroll_palettes[57] != 0x39) {
        printf("error! avram_pal_tbl1[57]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 57, stage1_palette_07);
    if (stage1_scroll_palettes[60] != 0x3c) {
        printf("error! avram_pal_tbl1[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 60, stage1_scroll_palettes_at_60);
    if (stage1_scroll_palettes[63] != 0x3f) {
        printf("error! avram_pal_tbl1[63]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_palettes + 63, stage1_scroll_palettes_at_63);
    if (stage1_scroll_sounds[4] != 0x4) {
        printf("error! avram_snd_tbl1[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_sounds + 4, music_play_bgm7);
    if (stage1_scroll_events[0] != 0x0) {
        printf("error! avram_tbl1[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_events, stage1_scroll_palettes);
    if (stage1_scroll_events[2] != 0x2) {
        printf("error! avram_tbl1[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage1_scroll_events + 2, stage1_scroll_sounds);
    if (stage2_scroll_palettes[0] != 0x0) {
        printf("error! avram_pal_tbl2[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes, palette_black);
    if (stage2_scroll_palettes[3] != 0x3) {
        printf("error! avram_pal_tbl2[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 3, stage1_palette_10);
    if (stage2_scroll_palettes[6] != 0x6) {
        printf("error! avram_pal_tbl2[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 6, stage_sprite_colors_1a);
    if (stage2_scroll_palettes[9] != 0x9) {
        printf("error! avram_pal_tbl2[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 9, stage1_palette_13);
    if (stage2_scroll_palettes[12] != 0xc) {
        printf("error! avram_pal_tbl2[12]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 12, stage_sprite_colors_1c);
    if (stage2_scroll_palettes[15] != 0xf) {
        printf("error! avram_pal_tbl2[15]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 15, boss_flash_restore_colors);
    if (stage2_scroll_palettes[18] != 0x12) {
        printf("error! avram_pal_tbl2[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 18, stage1_palette_18);
    if (stage2_scroll_palettes[21] != 0x15) {
        printf("error! avram_pal_tbl2[21]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 21, stage_sprite_colors_1f);
    if (stage2_scroll_palettes[24] != 0x18) {
        printf("error! avram_pal_tbl2[24]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 24, stage1_palette_00);
    if (stage2_scroll_palettes[27] != 0x1b) {
        printf("error! avram_pal_tbl2[27]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 27, stage1_palette_01);
    if (stage2_scroll_palettes[30] != 0x1e) {
        printf("error! avram_pal_tbl2[30]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 30, stage1_palette_03);
    if (stage2_scroll_palettes[33] != 0x21) {
        printf("error! avram_pal_tbl2[33]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 33, stage2_scroll_palettes_at_33);
    if (stage2_scroll_palettes[36] != 0x24) {
        printf("error! avram_pal_tbl2[36]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 36, stage2_palette_18);
    if (stage2_scroll_palettes[39] != 0x27) {
        printf("error! avram_pal_tbl2[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 39, stage1_palette_07);
    if (stage2_scroll_palettes[42] != 0x2a) {
        printf("error! avram_pal_tbl2[42]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 42, stage1_palette_04);
    if (stage2_scroll_palettes[45] != 0x2d) {
        printf("error! avram_pal_tbl2[45]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 45, stage2_scroll_palettes_at_45);
    if (stage2_scroll_palettes[48] != 0x30) {
        printf("error! avram_pal_tbl2[48]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 48, stage2_scroll_palettes_at_48);
    if (stage2_scroll_palettes[51] != 0x33) {
        printf("error! avram_pal_tbl2[51]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 51, stage2_scroll_palettes_at_51);
    if (stage2_scroll_palettes[54] != 0x36) {
        printf("error! avram_pal_tbl2[54]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 54, stage2_scroll_palettes_at_54);
    if (stage2_scroll_palettes[57] != 0x39) {
        printf("error! avram_pal_tbl2[57]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 57, stage2_scroll_palettes_at_57);
    if (stage2_scroll_palettes[60] != 0x3c) {
        printf("error! avram_pal_tbl2[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 60, stage2_scroll_palettes_at_60);
    if (stage2_scroll_palettes[63] != 0x3f) {
        printf("error! avram_pal_tbl2[63]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 63, stage2_scroll_palettes_at_63);
    if (stage2_scroll_palettes[66] != 0x42) {
        printf("error! avram_pal_tbl2[66]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 66, stage2_scroll_palettes_at_66);
    if (stage2_scroll_palettes[69] != 0x45) {
        printf("error! avram_pal_tbl2[69]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 69, stage2_scroll_palettes_at_69);
    if (stage2_scroll_palettes[72] != 0x48) {
        printf("error! avram_pal_tbl2[72]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 72, stage2_scroll_palettes_at_72);
    if (stage2_scroll_palettes[75] != 0x4b) {
        printf("error! avram_pal_tbl2[75]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_palettes + 75, stage2_scroll_palettes_at_75);
    if (stage2_scroll_sounds[2] != 0x2) {
        printf("error! avram_snd_tbl2[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_sounds + 2, music_play_bgm3);
    if (stage2_scroll_sounds[8] != 0x8) {
        printf("error! avram_snd_tbl2[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_sounds + 8, music_play_bgm7);
    if (stage2_scroll_events[0] != 0x0) {
        printf("error! avram_tbl2[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_events, stage2_scroll_palettes);
    if (stage2_scroll_events[2] != 0x2) {
        printf("error! avram_tbl2[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage2_scroll_events + 2, stage2_scroll_sounds);
    if (stage3_scroll_palettes[0] != 0x0) {
        printf("error! avram_pal_tbl3[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes, palette_black);
    if (stage3_scroll_palettes[3] != 0x3) {
        printf("error! avram_pal_tbl3[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 3, stage1_palette_10);
    if (stage3_scroll_palettes[6] != 0x6) {
        printf("error! avram_pal_tbl3[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 6, stage_sprite_colors_1a);
    if (stage3_scroll_palettes[9] != 0x9) {
        printf("error! avram_pal_tbl3[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 9, stage1_palette_13);
    if (stage3_scroll_palettes[12] != 0xc) {
        printf("error! avram_pal_tbl3[12]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 12, stage_sprite_colors_1c);
    if (stage3_scroll_palettes[15] != 0xf) {
        printf("error! avram_pal_tbl3[15]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 15, boss_flash_restore_colors);
    if (stage3_scroll_palettes[18] != 0x12) {
        printf("error! avram_pal_tbl3[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 18, stage1_palette_18);
    if (stage3_scroll_palettes[21] != 0x15) {
        printf("error! avram_pal_tbl3[21]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 21, stage_sprite_colors_1f);
    if (stage3_scroll_palettes[24] != 0x18) {
        printf("error! avram_pal_tbl3[24]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 24, stage1_palette_00);
    if (stage3_scroll_palettes[27] != 0x1b) {
        printf("error! avram_pal_tbl3[27]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 27, stage1_palette_01);
    if (stage3_scroll_palettes[30] != 0x1e) {
        printf("error! avram_pal_tbl3[30]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 30, stage1_palette_03);
    if (stage3_scroll_palettes[33] != 0x21) {
        printf("error! avram_pal_tbl3[33]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 33, stage3_palette_16);
    if (stage3_scroll_palettes[36] != 0x24) {
        printf("error! avram_pal_tbl3[36]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 36, stage2_palette_18);
    if (stage3_scroll_palettes[39] != 0x27) {
        printf("error! avram_pal_tbl3[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 39, stage1_palette_07);
    if (stage3_scroll_palettes[42] != 0x2a) {
        printf("error! avram_pal_tbl3[42]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 42, stage1_palette_04);
    if (stage3_scroll_palettes[45] != 0x2d) {
        printf("error! avram_pal_tbl3[45]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 45, stage1_palette_03);
    if (stage3_scroll_palettes[48] != 0x30) {
        printf("error! avram_pal_tbl3[48]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 48, stage3_scroll_palettes_at_48);
    if (stage3_scroll_palettes[51] != 0x33) {
        printf("error! avram_pal_tbl3[51]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 51, stage1_palette_01);
    if (stage3_scroll_palettes[54] != 0x36) {
        printf("error! avram_pal_tbl3[54]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 54, stage3_scroll_palettes_at_54);
    if (stage3_scroll_palettes[57] != 0x39) {
        printf("error! avram_pal_tbl3[57]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 57, stage3_scroll_palettes_at_57);
    if (stage3_scroll_palettes[60] != 0x3c) {
        printf("error! avram_pal_tbl3[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 60, stage3_midboss_flash_palettes_05);
    if (stage3_scroll_palettes[63] != 0x3f) {
        printf("error! avram_pal_tbl3[63]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 63, stage3_scroll_palettes_at_63);
    if (stage3_scroll_palettes[66] != 0x42) {
        printf("error! avram_pal_tbl3[66]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 66, stage3_scroll_palettes_at_66);
    if (stage3_scroll_palettes[69] != 0x45) {
        printf("error! avram_pal_tbl3[69]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_palettes + 69, stage3_scroll_palettes_at_69);
    if (stage3_scroll_sounds[2] != 0x2) {
        printf("error! avram_snd_tbl3[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_sounds + 2, music_play_bgm4);
    if (stage3_scroll_sounds[8] != 0x8) {
        printf("error! avram_snd_tbl3[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_sounds + 8, music_play_bgm7);
    if (stage3_scroll_events[0] != 0x0) {
        printf("error! avram_tbl3[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_events, stage3_scroll_palettes);
    if (stage3_scroll_events[2] != 0x2) {
        printf("error! avram_tbl3[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage3_scroll_events + 2, stage3_scroll_sounds);
    if (stage4_scroll_palettes[0] != 0x0) {
        printf("error! avram_pal_tbl4[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes, palette_black);
    if (stage4_scroll_palettes[3] != 0x3) {
        printf("error! avram_pal_tbl4[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 3, stage1_palette_10);
    if (stage4_scroll_palettes[6] != 0x6) {
        printf("error! avram_pal_tbl4[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 6, stage_sprite_colors_1a);
    if (stage4_scroll_palettes[9] != 0x9) {
        printf("error! avram_pal_tbl4[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 9, stage1_palette_13);
    if (stage4_scroll_palettes[12] != 0xc) {
        printf("error! avram_pal_tbl4[12]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 12, stage_sprite_colors_1c);
    if (stage4_scroll_palettes[15] != 0xf) {
        printf("error! avram_pal_tbl4[15]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 15, boss_flash_restore_colors);
    if (stage4_scroll_palettes[18] != 0x12) {
        printf("error! avram_pal_tbl4[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 18, stage1_palette_18);
    if (stage4_scroll_palettes[21] != 0x15) {
        printf("error! avram_pal_tbl4[21]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 21, stage_sprite_colors_1f);
    if (stage4_scroll_palettes[24] != 0x18) {
        printf("error! avram_pal_tbl4[24]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 24, stage1_palette_00);
    if (stage4_scroll_palettes[27] != 0x1b) {
        printf("error! avram_pal_tbl4[27]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 27, stage1_palette_01);
    if (stage4_scroll_palettes[30] != 0x1e) {
        printf("error! avram_pal_tbl4[30]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 30, stage1_palette_03);
    if (stage4_scroll_palettes[33] != 0x21) {
        printf("error! avram_pal_tbl4[33]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 33, stage2_palette_18);
    if (stage4_scroll_palettes[36] != 0x24) {
        printf("error! avram_pal_tbl4[36]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 36, stage1_palette_07);
    if (stage4_scroll_palettes[39] != 0x27) {
        printf("error! avram_pal_tbl4[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 39, stage4_scroll_palettes_at_39);
    if (stage4_scroll_palettes[42] != 0x2a) {
        printf("error! avram_pal_tbl4[42]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 42, stage4_scroll_palettes_at_42);
    if (stage4_scroll_palettes[45] != 0x2d) {
        printf("error! avram_pal_tbl4[45]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 45, stage4_scroll_palettes_at_45);
    if (stage4_scroll_palettes[48] != 0x30) {
        printf("error! avram_pal_tbl4[48]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 48, ((u16 *)stage4_scroll_palettes_at_48));
    if (stage4_scroll_palettes[51] != 0x33) {
        printf("error! avram_pal_tbl4[51]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 51, stage4_scroll_palettes_at_51);
    if (stage4_scroll_palettes[54] != 0x36) {
        printf("error! avram_pal_tbl4[54]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 54, stage4_scroll_palettes_at_54);
    if (stage4_scroll_palettes[57] != 0x39) {
        printf("error! avram_pal_tbl4[57]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 57, stage4_scroll_palettes_at_57);
    if (stage4_scroll_palettes[60] != 0x3c) {
        printf("error! avram_pal_tbl4[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 60, stage4_scroll_palettes_at_39);
    if (stage4_scroll_palettes[63] != 0x3f) {
        printf("error! avram_pal_tbl4[63]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_palettes + 63, stage4_scroll_palettes_at_63);
    if (stage4_scroll_sounds[2] != 0x2) {
        printf("error! avram_snd_tbl4[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_sounds + 2, music_play_bgm5);
    if (stage4_scroll_sounds[8] != 0x8) {
        printf("error! avram_snd_tbl4[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_sounds + 8, music_play_bgm7);
    if (stage4_scroll_events[0] != 0x0) {
        printf("error! avram_tbl4[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_events, stage4_scroll_palettes);
    if (stage4_scroll_events[2] != 0x2) {
        printf("error! avram_tbl4[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage4_scroll_events + 2, stage4_scroll_sounds);
    if (stage5_scroll_palettes[0] != 0x0) {
        printf("error! avram_pal_tbl5[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes, palette_black);
    if (stage5_scroll_palettes[3] != 0x3) {
        printf("error! avram_pal_tbl5[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 3, stage1_palette_10);
    if (stage5_scroll_palettes[6] != 0x6) {
        printf("error! avram_pal_tbl5[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 6, stage_sprite_colors_1a);
    if (stage5_scroll_palettes[9] != 0x9) {
        printf("error! avram_pal_tbl5[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 9, stage1_palette_13);
    if (stage5_scroll_palettes[12] != 0xc) {
        printf("error! avram_pal_tbl5[12]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 12, stage_sprite_colors_1c);
    if (stage5_scroll_palettes[15] != 0xf) {
        printf("error! avram_pal_tbl5[15]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 15, boss_flash_restore_colors);
    if (stage5_scroll_palettes[18] != 0x12) {
        printf("error! avram_pal_tbl5[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 18, stage1_palette_18);
    if (stage5_scroll_palettes[21] != 0x15) {
        printf("error! avram_pal_tbl5[21]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 21, stage_sprite_colors_1f);
    if (stage5_scroll_palettes[24] != 0x18) {
        printf("error! avram_pal_tbl5[24]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 24, stage1_palette_00);
    if (stage5_scroll_palettes[27] != 0x1b) {
        printf("error! avram_pal_tbl5[27]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 27, stage1_palette_01);
    if (stage5_scroll_palettes[30] != 0x1e) {
        printf("error! avram_pal_tbl5[30]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 30, stage1_palette_03);
    if (stage5_scroll_palettes[33] != 0x21) {
        printf("error! avram_pal_tbl5[33]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 33, stage2_palette_18);
    if (stage5_scroll_palettes[36] != 0x24) {
        printf("error! avram_pal_tbl5[36]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 36, stage1_palette_07);
    if (stage5_scroll_palettes[39] != 0x27) {
        printf("error! avram_pal_tbl5[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 39, stage3_palette_16);
    if (stage5_scroll_palettes[42] != 0x2a) {
        printf("error! avram_pal_tbl5[42]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 42, stage5_scroll_palettes_at_42);
    if (stage5_scroll_palettes[45] != 0x2d) {
        printf("error! avram_pal_tbl5[45]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 45, stage5_scroll_palettes_at_45);
    if (stage5_scroll_palettes[48] != 0x30) {
        printf("error! avram_pal_tbl5[48]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 48, stage1_palette_04);
    if (stage5_scroll_palettes[51] != 0x33) {
        printf("error! avram_pal_tbl5[51]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 51, stage5_scroll_palettes_at_51);
    if (stage5_scroll_palettes[54] != 0x36) {
        printf("error! avram_pal_tbl5[54]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 54, stage5_scroll_palettes_at_54);
    if (stage5_scroll_palettes[57] != 0x39) {
        printf("error! avram_pal_tbl5[57]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_palettes + 57, stage5_scroll_palettes_at_57);
    if (stage5_scroll_sounds[2] != 0x2) {
        printf("error! avram_snd_tbl5[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_sounds + 2, music_play_bgm6);
    if (stage5_scroll_sounds[8] != 0x8) {
        printf("error! avram_snd_tbl5[8]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_sounds + 8, music_play_bgm8);
    if (stage5_scroll_events[0] != 0x0) {
        printf("error! avram_tbl5[0]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_events, stage5_scroll_palettes);
    if (stage5_scroll_events[2] != 0x2) {
        printf("error! avram_tbl5[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_scroll_events + 2, stage5_scroll_sounds);
    if (name_entry_side_begin_table[4] != 0x4) {
        printf("error! name_fin_tbl[4]\n");
    }
    STORE_POINTER(name_entry_side_begin_table + 4, name_entry_and_tally_colors);
    if (name_entry_side_begin_table[11] != 0xb) {
        printf("error! name_fin_tbl[11]\n");
    }
    STORE_POINTER(name_entry_side_begin_table + 11, ((u16 *)name_entry_task_begin_table_2));
    if (name_entry_side_begin_table[18] != 0x12) {
        printf("error! name_fin_tbl[18]\n");
    }
    STORE_POINTER(name_entry_side_begin_table + 18, ((u16 *)name_entry_task_begin_table_3));
    if (name_entry_side_begin_table[25] != 0x19) {
        printf("error! name_fin_tbl[25]\n");
    }
    STORE_POINTER(name_entry_side_begin_table + 25, ((u16 *)name_entry_task_begin_table));
    if (name_entry_letter_table[0] != 0x0) {
        printf("error! nam_mozi_dir[0]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table, name_entry_letter_table_at_0);
    if (name_entry_letter_table[2] != 0x2) {
        printf("error! nam_mozi_dir[2]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 2, name_entry_letter_table_at_2);
    if (name_entry_letter_table[4] != 0x4) {
        printf("error! nam_mozi_dir[4]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 4, name_entry_letter_table_at_4);
    if (name_entry_letter_table[6] != 0x6) {
        printf("error! nam_mozi_dir[6]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 6, name_entry_letter_table_at_6);
    if (name_entry_letter_table[8] != 0x8) {
        printf("error! nam_mozi_dir[8]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 8, name_entry_letter_table_at_8);
    if (name_entry_letter_table[10] != 0xa) {
        printf("error! nam_mozi_dir[10]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 10, name_entry_letter_table_at_10);
    if (name_entry_letter_table[12] != 0xc) {
        printf("error! nam_mozi_dir[12]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 12, name_entry_letter_table_at_12);
    if (name_entry_letter_table[14] != 0xe) {
        printf("error! nam_mozi_dir[14]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 14, name_entry_letter_table_at_14);
    if (name_entry_letter_table[16] != 0x10) {
        printf("error! nam_mozi_dir[16]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 16, name_entry_letter_table_at_16);
    if (name_entry_letter_table[18] != 0x12) {
        printf("error! nam_mozi_dir[18]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 18, name_entry_letter_table_at_18);
    if (name_entry_letter_table[20] != 0x14) {
        printf("error! nam_mozi_dir[20]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 20, name_entry_letter_table_at_20);
    if (name_entry_letter_table[22] != 0x16) {
        printf("error! nam_mozi_dir[22]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 22, name_entry_letter_table_at_22);
    if (name_entry_letter_table[24] != 0x18) {
        printf("error! nam_mozi_dir[24]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 24, name_entry_letter_table_at_24);
    if (name_entry_letter_table[26] != 0x1a) {
        printf("error! nam_mozi_dir[26]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 26, name_entry_letter_table_at_26);
    if (name_entry_letter_table[28] != 0x1c) {
        printf("error! nam_mozi_dir[28]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 28, name_entry_letter_table_at_28);
    if (name_entry_letter_table[30] != 0x1e) {
        printf("error! nam_mozi_dir[30]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 30, name_entry_letter_table_at_30);
    if (name_entry_letter_table[32] != 0x20) {
        printf("error! nam_mozi_dir[32]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 32, name_entry_letter_table_at_32);
    if (name_entry_letter_table[34] != 0x22) {
        printf("error! nam_mozi_dir[34]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 34, name_entry_letter_table_at_34);
    if (name_entry_letter_table[36] != 0x24) {
        printf("error! nam_mozi_dir[36]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 36, name_entry_letter_table_at_36);
    if (name_entry_letter_table[38] != 0x26) {
        printf("error! nam_mozi_dir[38]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 38, name_entry_letter_table_at_38);
    if (name_entry_letter_table[40] != 0x28) {
        printf("error! nam_mozi_dir[40]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 40, name_entry_letter_table_at_40);
    if (name_entry_letter_table[42] != 0x2a) {
        printf("error! nam_mozi_dir[42]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 42, name_entry_letter_table_at_42);
    if (name_entry_letter_table[44] != 0x2c) {
        printf("error! nam_mozi_dir[44]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 44, name_entry_letter_table_at_44);
    if (name_entry_letter_table[46] != 0x2e) {
        printf("error! nam_mozi_dir[46]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 46, name_entry_letter_table_at_46);
    if (name_entry_letter_table[48] != 0x30) {
        printf("error! nam_mozi_dir[48]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 48, name_entry_letter_table_at_48);
    if (name_entry_letter_table[50] != 0x32) {
        printf("error! nam_mozi_dir[50]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 50, name_entry_letter_table_at_50);
    if (name_entry_letter_table[52] != 0x34) {
        printf("error! nam_mozi_dir[52]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 52, name_entry_letter_table_at_52);
    if (name_entry_letter_table[54] != 0x36) {
        printf("error! nam_mozi_dir[54]\n");
    }
    STORE_ARCADE_ADDRESS(name_entry_letter_table + 54, name_entry_letter_table_at_54);
    if (doll_select_p1.held[0] != 0x1) {
        printf("error! dollsel_data_1p[1]\n");
    }
    STORE_ARCADE_ADDRESS(doll_select_p1.held, input_get_p1_held);
    if (doll_select_p1.pressed[0] != 0x3) {
        printf("error! dollsel_data_1p[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_select_p1.pressed, input_get_p1_pressed);
    if (doll_select_p2.held[0] != 0x1) {
        printf("error! dollsel_data_2p[1]\n");
    }
    STORE_ARCADE_ADDRESS(doll_select_p2.held, input_get_p2_held);
    if (doll_select_p2.pressed[0] != 0x3) {
        printf("error! dollsel_data_2p[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_select_p2.pressed, input_get_p2_pressed);
    if (ship_select_sides[0].held[0] != 0x1) {
        printf("error! figsel_data_1p[1]\n");
    }
    STORE_ARCADE_ADDRESS(ship_select_sides[0].held, input_get_p1_held);
    if (ship_select_sides[0].pressed[0] != 0x3) {
        printf("error! figsel_data_1p[3]\n");
    }
    STORE_ARCADE_ADDRESS(ship_select_sides[0].pressed, input_get_p1_pressed);
    if (ship_select_sides[1].held[0] != 0x1) {
        printf("error! figsel_data_2p[1]\n");
    }
    STORE_ARCADE_ADDRESS(ship_select_sides[1].held, input_get_p2_held);
    if (ship_select_sides[1].pressed[0] != 0x3) {
        printf("error! figsel_data_2p[3]\n");
    }
    STORE_ARCADE_ADDRESS(ship_select_sides[1].pressed, input_get_p2_pressed);
    if (join_select_p1_table[2] != 0x2) {
        printf("error! sel_game_tbl_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p1_table + 2, input_get_p1_held);
    if (join_select_p1_table[4] != 0x4) {
        printf("error! sel_game_tbl_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p1_table + 4, input_get_p1_pressed);
    if (join_select_p1_table[6] != 0x6) {
        printf("error! sel_game_tbl_1p[6]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p1_table + 6, p1_credit_spend_one);
    if (join_select_p1_table[8] != 0x8) {
        printf("error! sel_game_tbl_1p[8]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p1_table + 8, ((u16 *)&g_p1_join_choice));
    if (join_select_p2_table[2] != 0x2) {
        printf("error! sel_game_tbl_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p2_table + 2, input_get_p2_held);
    if (join_select_p2_table[4] != 0x4) {
        printf("error! sel_game_tbl_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p2_table + 4, input_get_p2_pressed);
    if (join_select_p2_table[6] != 0x6) {
        printf("error! sel_game_tbl_2p[6]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p2_table + 6, p2_credit_spend_one);
    if (join_select_p2_table[8] != 0x8) {
        printf("error! sel_game_tbl_2p[8]\n");
    }
    STORE_ARCADE_ADDRESS(join_select_p2_table + 8, ((u16 *)&g_p2_join_choice));
    if (join_portrait_art[0].frames[0] != 0x0) {
        printf("error! sel_win_kyok_tbl[0]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[0].frames, join_portrait_sequences[0].frames);
    if (join_portrait_art[0].palette[0] != 0x2) {
        printf("error! sel_win_kyok_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[0].palette, join_portrait_palettes[2]);
    if (join_portrait_art[1].frames[0] != 0x4) {
        printf("error! sel_win_kyok_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[1].frames, join_portrait_sequences[1].frames);
    if (join_portrait_art[1].palette[0] != 0x6) {
        printf("error! sel_win_kyok_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[1].palette, join_portrait_palettes[1]);
    if (join_portrait_art[2].frames[0] != 0x8) {
        printf("error! sel_win_kyok_tbl[8]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[2].frames, join_portrait_sequences[2].frames);
    if (join_portrait_art[2].palette[0] != 0xa) {
        printf("error! sel_win_kyok_tbl[10]\n");
    }
    STORE_ARCADE_ADDRESS(join_portrait_art[2].palette, join_portrait_palettes[0]);
    if (selection_exhaust_by_ship[0][0] != 0x0) {
        printf("error! subsel_fig_barner[0]\n");
    }
    STORE_ARCADE_ADDRESS(selection_exhaust_by_ship[0], type_a_exhaust_animation[SHIP_LEVEL_ROLL]);
    if (selection_exhaust_by_ship[1][0] != 0x2) {
        printf("error! subsel_fig_barner[2]\n");
    }
    STORE_ARCADE_ADDRESS(selection_exhaust_by_ship[1], type_b_exhaust_animation[SHIP_LEVEL_ROLL]);
    if (doll_caption_pages[0].pages.entries[0][0] != 0x0) {
        printf("error! subsel_txt_chr_1p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].pages.entries[0], &doll_caption_pages[0].dolls[0]);
    if (doll_caption_pages[0].pages.entries[1][0] != 0x2) {
        printf("error! subsel_txt_chr_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].pages.entries[1], &doll_caption_pages[0].dolls[1]);
    if (doll_caption_pages[0].pages.entries[2][0] != 0x4) {
        printf("error! subsel_txt_chr_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].pages.entries[2], &doll_caption_pages[0].dolls[2]);
    if (doll_caption_pages[0].dolls[0].entries[0][0] != 0x0) {
        printf("error! subsel_kyok_txt_1p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[0].entries[0], &doll_captions[0][0][0]);
    if (doll_caption_pages[0].dolls[0].entries[1][0] != 0x2) {
        printf("error! subsel_kyok_txt_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[0].entries[1], &doll_captions[0][0][1]);
    if (doll_caption_pages[0].dolls[0].entries[2][0] != 0x4) {
        printf("error! subsel_kyok_txt_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[0].entries[2], &doll_captions[0][0][2]);
    if (doll_caption_pages[0].dolls[1].entries[0][0] != 0x0) {
        printf("error! subsel_setu_txt_1p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[1].entries[0], &doll_captions[0][1][0]);
    if (doll_caption_pages[0].dolls[1].entries[1][0] != 0x2) {
        printf("error! subsel_setu_txt_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[1].entries[1], &doll_captions[0][1][1]);
    if (doll_caption_pages[0].dolls[1].entries[2][0] != 0x4) {
        printf("error! subsel_setu_txt_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[1].entries[2], &doll_captions[0][1][2]);
    if (doll_caption_pages[0].dolls[2].entries[0][0] != 0x0) {
        printf("error! subsel_bom_txt_1p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[2].entries[0], &doll_captions[0][2][0]);
    if (doll_caption_pages[0].dolls[2].entries[1][0] != 0x2) {
        printf("error! subsel_bom_txt_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[2].entries[1], &doll_captions[0][2][1]);
    if (doll_caption_pages[0].dolls[2].entries[2][0] != 0x4) {
        printf("error! subsel_bom_txt_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[0].dolls[2].entries[2], &doll_captions[0][2][2]);
    if (doll_caption_pages[1].pages.entries[0][0] != 0x0) {
        printf("error! subsel_txt_chr_2p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].pages.entries[0], &doll_caption_pages[1].dolls[0]);
    if (doll_caption_pages[1].pages.entries[1][0] != 0x2) {
        printf("error! subsel_txt_chr_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].pages.entries[1], &doll_caption_pages[1].dolls[1]);
    if (doll_caption_pages[1].pages.entries[2][0] != 0x4) {
        printf("error! subsel_txt_chr_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].pages.entries[2], &doll_caption_pages[1].dolls[2]);
    if (doll_caption_pages[1].dolls[0].entries[0][0] != 0x0) {
        printf("error! subsel_kyok_txt_2p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[0].entries[0], &doll_captions[1][0][0]);
    if (doll_caption_pages[1].dolls[0].entries[1][0] != 0x2) {
        printf("error! subsel_kyok_txt_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[0].entries[1], &doll_captions[1][0][1]);
    if (doll_caption_pages[1].dolls[0].entries[2][0] != 0x4) {
        printf("error! subsel_kyok_txt_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[0].entries[2], &doll_captions[1][0][2]);
    if (doll_caption_pages[1].dolls[1].entries[0][0] != 0x0) {
        printf("error! subsel_setu_txt_2p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[1].entries[0], &doll_captions[1][1][0]);
    if (doll_caption_pages[1].dolls[1].entries[1][0] != 0x2) {
        printf("error! subsel_setu_txt_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[1].entries[1], &doll_captions[1][1][1]);
    if (doll_caption_pages[1].dolls[1].entries[2][0] != 0x4) {
        printf("error! subsel_setu_txt_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[1].entries[2], &doll_captions[1][1][2]);
    if (doll_caption_pages[1].dolls[2].entries[0][0] != 0x0) {
        printf("error! subsel_bom_txt_2p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[2].entries[0], &doll_captions[1][2][0]);
    if (doll_caption_pages[1].dolls[2].entries[1][0] != 0x2) {
        printf("error! subsel_bom_txt_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[2].entries[1], &doll_captions[1][2][1]);
    if (doll_caption_pages[1].dolls[2].entries[2][0] != 0x4) {
        printf("error! subsel_bom_txt_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_caption_pages[1].dolls[2].entries[2], &doll_captions[1][2][2]);
    if (doll_captions[0][1][0].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_1p_a[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[0][1][0].art.sequence, doll_caption_frames[0]);
    if (doll_captions[0][1][1].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_1p_b[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[0][1][1].art.sequence, doll_caption_frames[1]);
    if (doll_captions[0][1][2].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_1p_c[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[0][1][2].art.sequence, doll_caption_frames[2]);
    if (doll_captions[1][1][0].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_2p_a[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[1][1][0].art.sequence, doll_caption_frames[0]);
    if (doll_captions[1][1][1].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_2p_b[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[1][1][1].art.sequence, doll_caption_frames[1]);
    if (doll_captions[1][1][2].art.sequence[0] != 0x3) {
        printf("error! subsel_setu_txt_2p_c[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_captions[1][1][2].art.sequence, doll_caption_frames[2]);
    if (doll_preview_choices[0].entries[0][0] != 0x0) {
        printf("error! subsel_att_chr_1p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[0].entries[0], &doll_attack_previews.p1_single[0]);
    if (doll_preview_choices[0].entries[1][0] != 0x2) {
        printf("error! subsel_att_chr_1p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[0].entries[1], &doll_attack_previews.p1_single[1]);
    if (doll_preview_choices[0].entries[2][0] != 0x4) {
        printf("error! subsel_att_chr_1p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[0].entries[2], &doll_attack_previews.p1_pair);
    if (doll_preview_choices[1].entries[0][0] != 0x0) {
        printf("error! subsel_att_chr_2p[0]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[1].entries[0], &doll_attack_previews.p2_single[0]);
    if (doll_preview_choices[1].entries[1][0] != 0x2) {
        printf("error! subsel_att_chr_2p[2]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[1].entries[1], &doll_attack_previews.p2_single[1]);
    if (doll_preview_choices[1].entries[2][0] != 0x4) {
        printf("error! subsel_att_chr_2p[4]\n");
    }
    STORE_ARCADE_ADDRESS(doll_preview_choices[1].entries[2], &doll_attack_previews.p2_pair);
    if (doll_attack_previews.p1_single[0].piece.frames[0] != 0x3) {
        printf("error! subsel_att_chr_1p_a[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p1_single[0].piece.frames, doll_attack_frames[0]);
    if (doll_attack_previews.p1_single[1].piece.frames[0] != 0x3) {
        printf("error! subsel_att_chr_1p_b[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p1_single[1].piece.frames, doll_attack_frames[1]);
    if (doll_attack_previews.p1_pair.pieces[0].frames[0] != 0x3) {
        printf("error! subsel_att_chr_1p_c[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p1_pair.pieces[0].frames, doll_attack_frames[2]);
    if (doll_attack_previews.p1_pair.pieces[1].frames[0] != 0x8) {
        printf("error! subsel_att_chr_1p_c[8]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p1_pair.pieces[1].frames, doll_attack_frames[3]);
    if (doll_attack_previews.p2_single[0].piece.frames[0] != 0x3) {
        printf("error! subsel_att_chr_2p_a[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p2_single[0].piece.frames, doll_attack_frames[0]);
    if (doll_attack_previews.p2_single[1].piece.frames[0] != 0x3) {
        printf("error! subsel_att_chr_2p_b[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p2_single[1].piece.frames, doll_attack_frames[1]);
    if (doll_attack_previews.p2_pair.pieces[0].frames[0] != 0x3) {
        printf("error! subsel_att_chr_2p_c[3]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p2_pair.pieces[0].frames, doll_attack_frames[2]);
    if (doll_attack_previews.p2_pair.pieces[1].frames[0] != 0x8) {
        printf("error! subsel_att_chr_2p_c[8]\n");
    }
    STORE_ARCADE_ADDRESS(doll_attack_previews.p2_pair.pieces[1].frames, doll_attack_frames[3]);
    if (stage5_boss_horn_shot_offsets[0] != 0x0) {
        printf("error! st5b_2_tsuno_sht_ofs_tbl[0]\n");
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(D_002644E0);
    stage5_boss_horn_shot_offsets[0] = reg_tmp.h[1];
    stage5_boss_horn_shot_offsets[1] = reg_tmp.h[0];
    if (stage5_boss_horn_shot_offsets[2] != 0x2) {
        printf("error! st5b_2_tsuno_sht_ofs_tbl[2]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_horn_shot_offsets + 2, stage5_boss_horn_shot_offsets_at_2);
    if (stage5_boss_horn_shot_offsets[4] != 0x4) {
        printf("error! st5b_2_tsuno_sht_ofs_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_horn_shot_offsets + 4, stage5_boss_horn_shot_offsets_at_4);
    if (stage5_boss_horn_shot_offsets[6] != 0x6) {
        printf("error! st5b_2_tsuno_sht_ofs_tbl[6]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_horn_shot_offsets + 6, stage5_boss_horn_shot_offsets_at_6);
    if (stage5_boss_flash_palettes_a[4] != 0x4) {
        printf("error! st5b_mo1_flush_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 4, boss_flash_restore_colors);
    if (stage5_boss_flash_palettes_a[11] != 0xb) {
        printf("error! st5b_mo1_flush_tbl[11]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 11, stage5_boss_palette_slot_10);
    if (stage5_boss_flash_palettes_a[18] != 0x12) {
        printf("error! st5b_mo1_flush_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 18, stage5_boss_palette_slot_11);
    if (stage5_boss_flash_palettes_a[25] != 0x19) {
        printf("error! st5b_mo1_flush_tbl[25]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 25, ((u16 *)stage5_boss_palette_slot_12));
    if (stage5_boss_flash_palettes_a[32] != 0x20) {
        printf("error! st5b_mo1_flush_tbl[32]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 32, ((u16 *)stage5_boss_flash_palettes_a_at_32));
    if (stage5_boss_flash_palettes_a[39] != 0x27) {
        printf("error! st5b_mo1_flush_tbl[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 39, ((u16 *)stage5_boss_flash_palettes_a_at_39));
    if (stage5_boss_flash_palettes_a[46] != 0x2e) {
        printf("error! st5b_mo1_flush_tbl[46]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 46, ((u16 *)stage5_boss_flash_palettes_a_at_46));
    if (stage5_boss_flash_palettes_a[53] != 0x35) {
        printf("error! st5b_mo1_flush_tbl[53]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 53, stage5_boss_palette_slot_16);
    if (stage5_boss_flash_palettes_a[60] != 0x3c) {
        printf("error! st5b_mo1_flush_tbl[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 60, stage5_boss_flash_palettes_a_30);
    if (stage5_boss_flash_palettes_a[67] != 0x43) {
        printf("error! st5b_mo1_flush_tbl[67]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 67, stage5_boss_flash_palettes_a_33);
    if (stage5_boss_flash_palettes_a[74] != 0x4a) {
        printf("error! st5b_mo1_flush_tbl[74]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 74, stage5_boss_flash_palettes_a_37);
    if (stage5_boss_flash_palettes_a[81] != 0x51) {
        printf("error! st5b_mo1_flush_tbl[81]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 81, stage5_boss_flash_palettes_a_40);
    if (stage5_boss_flash_palettes_a[88] != 0x58) {
        printf("error! st5b_mo1_flush_tbl[88]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 88, stage5_boss_flash_palettes_a_44);
    if (stage5_boss_flash_palettes_a[95] != 0x5f) {
        printf("error! st5b_mo1_flush_tbl[95]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_a + 95, stage5_boss_flash_palettes_a_47);
    if (stage5_boss_flash_palettes_b[4] != 0x4) {
        printf("error! st5b_mo3_flush_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 4, boss_flash_restore_colors);
    if (stage5_boss_flash_palettes_b[11] != 0xb) {
        printf("error! st5b_mo3_flush_tbl[11]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 11, ((u16 *)stage5_boss_flash_palettes_b_at_11));
    if (stage5_boss_flash_palettes_b[18] != 0x12) {
        printf("error! st5b_mo3_flush_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 18, ((u16 *)stage5_boss_flash_palettes_b_at_18));
    if (stage5_boss_flash_palettes_b[25] != 0x19) {
        printf("error! st5b_mo3_flush_tbl[25]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 25, stage5_boss_flash_palettes_a_30);
    if (stage5_boss_flash_palettes_b[32] != 0x20) {
        printf("error! st5b_mo3_flush_tbl[32]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 32, stage5_boss_flash_palettes_a_33);
    if (stage5_boss_flash_palettes_b[39] != 0x27) {
        printf("error! st5b_mo3_flush_tbl[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 39, stage5_boss_flash_palettes_a_37);
    if (stage5_boss_flash_palettes_b[46] != 0x2e) {
        printf("error! st5b_mo3_flush_tbl[46]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 46, stage5_boss_flash_palettes_a_40);
    if (stage5_boss_flash_palettes_b[53] != 0x35) {
        printf("error! st5b_mo3_flush_tbl[53]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 53, stage5_boss_flash_palettes_a_44);
    if (stage5_boss_flash_palettes_b[60] != 0x3c) {
        printf("error! st5b_mo3_flush_tbl[60]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_b + 60, stage5_boss_flash_palettes_a_47);
    if (stage5_boss_flash_palettes_c[4] != 0x4) {
        printf("error! st5bflush0_tbl[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 4, boss_flash_restore_colors);
    if (stage5_boss_flash_palettes_c[11] != 0xb) {
        printf("error! st5bflush0_tbl[11]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 11, stage5_boss_flash_palettes_a_30);
    if (stage5_boss_flash_palettes_c[18] != 0x12) {
        printf("error! st5bflush0_tbl[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 18, stage5_boss_flash_palettes_a_33);
    if (stage5_boss_flash_palettes_c[25] != 0x19) {
        printf("error! st5bflush0_tbl[25]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 25, stage5_boss_flash_palettes_a_37);
    if (stage5_boss_flash_palettes_c[32] != 0x20) {
        printf("error! st5bflush0_tbl[32]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 32, stage5_boss_flash_palettes_a_40);
    if (stage5_boss_flash_palettes_c[39] != 0x27) {
        printf("error! st5bflush0_tbl[39]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 39, stage5_boss_flash_palettes_a_44);
    if (stage5_boss_flash_palettes_c[46] != 0x2e) {
        printf("error! st5bflush0_tbl[46]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_flash_palettes_c + 46, stage5_boss_flash_palettes_a_47);
    if (stage5_boss_fade_palettes_a[3] != 0x3) {
        printf("error! st5bmd2_fade_tbl0[3]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_a + 3, boss_destruction_glow_colors);
    if (stage5_boss_fade_palettes_a[9] != 0x9) {
        printf("error! st5bmd2_fade_tbl0[9]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_a + 9, boss_destruction_glow_colors);
    if (stage5_boss_fade_palettes_b[4] != 0x4) {
        printf("error! st5b_siro_fade_tbl0[4]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_b + 4, stage5_boss_palette_slot_10);
    if (stage5_boss_fade_palettes_b[11] != 0xb) {
        printf("error! st5b_siro_fade_tbl0[11]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_b + 11, stage5_boss_palette_slot_11);
    if (stage5_boss_fade_palettes_b[18] != 0x12) {
        printf("error! st5b_siro_fade_tbl0[18]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_b + 18, ((u16 *)stage5_boss_palette_slot_12));
    if (stage5_boss_fade_palettes_b[25] != 0x19) {
        printf("error! st5b_siro_fade_tbl0[25]\n");
    }
    STORE_ARCADE_ADDRESS(stage5_boss_fade_palettes_b + 25, stage5_boss_palette_slot_16);
}
