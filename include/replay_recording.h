#ifndef DDPDOJ_REPLAY_RECORDING_H
#define DDPDOJ_REPLAY_RECORDING_H

#include "player_tables.h"
#include "score_cell.h"
#include "player.h"
#include "replay.h"

typedef struct {
    s16 h[16];
} ReplayGroundState;

typedef union {
    Player ship;
    u8 bytes[sizeof(Player)];
} ReplayPlayerState;

typedef struct {
    u8 pickups[0xC08];
    u16 bullet_count;
    u16 stage_bees_collected;
    u16 bee_value_step;
    u16 p1_stage_stars_large;
    u16 p1_stage_stars_small;
    u16 p2_stage_stars_large;
    u16 p2_stage_stars_small;
    ReplayPlayerState p1_ship;
    ReplayPlayerState p2_ship;
    u8 p1_options[100];
    u8 p2_options[100];
    /* 0x0DA2 */ u8 other_0DA2[0xD80];
    u8 p1_lasers[0x600];
    u8 p2_lasers[0x600];
    u8 p1_laser_segments[0x20];
    u8 p2_laser_segments[0x20];
    /* 0x2762 */ u8 other_2762[0x20];
    /* 0x2782 */ u8 other_2782[0x20];
    u8 bombs[0x870];
    /* 0x3012 */ u8 other_3012[8];
    u16 laser_bomb_impact_frame;
    PlayerWeaponLevels weapon_levels[2];
    s32 p1_afterimage_positions[16];
    s32 p2_afterimage_positions[16];
    s32 p1_afterimage_sprites[16];
    s32 p2_afterimage_sprites[16];
    MaximumBonus p1_maximum, p2_maximum;
    u16 p1_maximum_level;
    u16 p2_maximum_level;
    u16 p1_maximum_anim_delay;
    u16 p1_maximum_anim_delay_reset;
    u16 p2_maximum_anim_delay;
    u16 p2_maximum_anim_delay_reset;
    s32 p1_hyper_ready_sprite;
    s32 p2_hyper_ready_sprite;
    u16 p1_hyper_ready_anim_delay;
    u16 p2_hyper_ready_anim_delay;
    u16 p1_missed;
    u16 p2_missed;
    u16 p1_past_first_ship;
    u16 p2_past_first_ship;
    u16 p1_continued;
    u16 p2_continued;
    u16 p1_death_count;
    u16 p2_death_count;
    u16 p1_stage_misses;
    u16 p2_stage_misses;
    u16 p1_bombs_used;
    u16 p2_bombs_used;
    u16 p1_stage_bomb_used;
    u16 p2_stage_bomb_used;
    u16 p1_loop2_extend_ok;
    u16 p2_loop2_extend_ok;
    u16 p1_laser_bomb_active;
    u16 p2_laser_bomb_active;
    u16 hyper_bullet_speed;
    u16 laser_bomb_hit_position;
    s32 laser_bomb_hit_entity;
    u16 laser_bomb_pushback;
    u16 laser_bomb_hit_flag;
    u16 player_shot_count;
    u16 player_laser_count;
    u16 p1_y_delta;
    u16 p2_y_delta;
    u16 p1_laser_stop_y;
    u16 p2_laser_stop_y;
    u16 laser_bomb_sizzle;
    u16 laser_bomb_sizzle2;
    u16 bomb_afterglow_timer;
    u16 player_shots_disabled;
    u16 players_hidden;
    u16 players_stage_clear;
    u16 p1_died_in_hyper;
    u16 p2_died_in_hyper;
    u16 two_player_game;
    u16 two_player_state;
    u16 two_player_seen;
    u16 stage;
    u16 stage_x2;
    u16 stage_x4;
    u16 loop;
    u16 game_completed;
    u16 true_last_boss;
    u16 rank;
    u16 rank_15_16;
    u16 rank_14_16;
    u16 rank_13_16;
    u16 rank_12_16;
    u16 rank_11_16;
    u16 rank_10_16;
    u16 rank_9_16;
    u16 rank_8_16;
    u16 rank_7_16;
    u16 rank_6_16;
    u16 rank_5_16;
    u16 rank_4_16;
    u16 rank_3_16;
    u16 rank_2_16;
    u16 rank_1_16;
    u16 p1_lives;
    u16 p2_lives;
    /* 0x31E6 */ u8 other_31E6[2];
    s32 play_time;
    u16 damage_blink_counter;
    u8 name_entry_player, name_entry_player_pad;
    u16 scroll_line;
    u16 scroll_line_step;
    u16 scroll_line_offset;
    /* 0x31F6 */ u8 other_31F6[6];
    u16 enemy_signal_0;
    u16 enemy_signal_1;
    u16 enemy_signal_2;
    u16 enemy_signal_3;
    u16 enemy_signal_4;
    u16 enemy_signal_5;
    u16 enemy_signal_6;
    u16 enemy_signal_7;
    u16 enemy_signal_8;
    u16 enemy_signal_9;
    u16 enemy_signal_a;
    u16 enemy_signal_b;
    u16 enemy_signal_c;
    u16 enemy_signal_d;
    u16 enemy_signal_e;
    u16 enemy_signal_f;
    u16 boss_present;
    u8 player_slots[0x48];
    u16 continue_pending_count;
    /* 0x3268 */ u8 other_3268[0x14];
    s32 p1_score;
    s32 p2_score;
    s32 high_score;
    u16 p1_score_billions;
    u16 p2_score_billions;
    u16 high_score_billions;
    u16 p1_score_digits;
    u16 high_score_digits;
    u16 p2_score_digits;
    s32 p1_score_saved;
    s32 p2_score_saved;
    u16 p1_score_billions_saved;
    u16 p2_score_billions_saved;
    s32 p1_extend_score;
    s32 p2_extend_score;
    u16 p1_extend_setting;
    u16 p2_extend_setting;
    s32 p1_score_pending;
    s32 p2_score_pending;
    ScoreDigitRow score_rows[2];
    u8 p1_extra_score[10];
    u8 p2_extra_score[10];
    /* 0x337C */ u8 other_337C[0xDC];
    s32 p1_position_trail[16];
    s32 p2_position_trail[16];
    u16 p1_hyper_items_pending;
    u16 p2_hyper_items_pending;
    u16 boss_hyper_wait;
    u16 hyper_hit_scratch;
    u16 hyper_level_hit_scratch;
    u16 boss_double_speed;
    u16 hyper_debug_check;
    u16 score_panel_intro;
    u16 score_task_active;
    /* 0x34EA */ u8 other_34EA[2];
    s32 p1_hyper_effect_sprite;
    s32 p2_hyper_effect_sprite;
    u16 p1_hyper_effect_frame;
    u16 p2_hyper_effect_frame;
    u16 p1_hyper_effect_flag;
    u16 p2_hyper_effect_flag;
    u16 p1_hyper_effect_delay;
    u16 p2_hyper_effect_delay;
    u16 game_frame;
    u16 frame_mod2;
    u16 frame_mod3;
    u16 frame_mod4;
    u16 frame_mod8;
    u16 frame_mod16;
    u8 difficulty, extend, ship_stock, loop_count, start_round;
    s8 text_layer[0x2000];
    ReplayGroundState ground_state;
    u8 p1_stage_start_timer, p2_stage_start_timer;
} ReplaySnapshot;

typedef struct {
    u16 held, pressed, previous;
} ReplayPadState;

typedef struct {
    ReplayHeader header;
    u8 header_extra[0x400 - sizeof(ReplayHeader)];
    ReplaySnapshot snapshot;
    u8 stage_start[0x3A4];
    ReplayPadState pads[2];
    s32 checksum;
    u8 input_mask[32];
    u8 inputs[0x1A5E0];
} ReplayPayload;

typedef struct {
    ReplayPayload payload;
    /* 0x202E8 */ u8 unused_202E8[8];
} ReplayRecording;

typedef struct {
    ReplayPayload payload;
    s32 checksum;
    /* 0x202EC */ u8 other_202EC[0x400];
} ReplayCardFile;

extern ReplayCardFile g_replay_file_loaded;
extern ReplayRecording g_recorded_replay;

void replay_file_pointers_decode(void *data);
s32 replay_snapshot_checksum(const u8 *data);
void replay_snapshot_save(ReplaySnapshot *snapshot);
void replay_snapshot_load(u8 *bytes);

#endif
