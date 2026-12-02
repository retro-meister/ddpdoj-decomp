#include "player_bomb.h"
#include "text_layer.h"
#include "replay_recording.h"
#include "common.h"
#include "player_tables.h"

extern BombDisplayTable bomb_display_data;
#include "score_cell.h"
#include "pickups.h"
#ifdef DDPDOJ_PC
#include "pc_replay_storage.h"
#include "pc_player_state.h"
#include <string.h>
#endif
#include "enemy.h"
#include "ground.h"
#include "player.h"
#include "sdk/ps2sdk.h"

/* Everything a saved pointer field may point at, by field kind. Pointers are
   stored as an index into one of these tables so that a snapshot does not depend
   on where the tables are in memory. */
extern u8 option_style_param_00_04[];
extern u8 option_style_param_01_04[];
extern u8 option_style_param_02_04[];
extern u8 option_style_param_00_15[];
extern u8 option_style_param_01_15[];
extern u8 option_style_param_02_15[];
extern u8 option_style_param_00_19[];
extern u8 option_style_param_01_19[];
extern u8 option_style_param_02_19[];
extern u8 ship0_shot_list_1_00_00_07[];
extern u8 ship0_shot_list_1_00_01_07[];
extern u8 ship0_shot_list_1_00_02_07[];
extern u8 ship0_shot_list_1_00_03_07[];
extern u8 ship0_shot_list_1_00_04_07[];
extern u8 ship0_shot_list_1_02_00_07[];
extern u8 ship0_shot_list_1_02_01_07[];
extern u8 ship0_shot_list_1_02_02_07[];
extern u8 ship0_shot_list_1_02_03_07[];
extern u8 ship0_shot_list_1_02_04_07[];
extern u8 ship0_shot_list_1_04_00_07[];
extern u8 ship0_shot_list_1_04_01_07[];
extern u8 ship0_shot_list_1_04_02_07[];
extern u8 ship0_shot_list_1_04_03_07[];
extern u8 ship0_shot_list_1_04_04_07[];
extern u8 option_shot_list_1_00_00_07[];
extern u8 option_shot_list_1_00_01_07[];
extern u8 option_shot_list_1_00_02_07[];
extern u8 option_shot_list_1_00_03_07[];
extern u8 option_shot_list_1_00_04_07[];
extern u8 option_shot_list_3_00_00_00_00_01[];
extern u8 option_shot_list_3_00_00_00_01_01[];
extern u8 option_shot_list_3_00_00_00_02_01[];
extern u8 option_shot_list_3_00_00_00_03_01[];
extern u8 option_shot_list_3_00_00_00_04_01[];
extern u8 option_shot_list_3_00_00_00_05_01[];
extern u8 option_shot_list_3_00_00_00_06_01[];
extern u8 option_shot_list_3_00_00_00_07_01[];
extern u8 option_shot_list_3_00_00_00_08_01[];
extern u8 option_shot_list_3_00_00_00_09_01[];
extern u8 option_shot_list_3_00_00_00_10_01[];
extern u8 option_shot_list_3_00_00_00_11_01[];
extern u8 option_shot_list_3_00_00_00_12_01[];
extern u8 option_shot_list_3_00_00_00_13_01[];
extern u8 option_shot_list_3_00_00_00_14_01[];
extern u8 option_shot_list_3_00_00_00_15_01[];
extern u8 option_shot_list_3_00_00_00_16_01[];
extern u8 option_shot_list_3_00_01_00_00_01[];
extern u8 option_shot_list_3_00_01_00_01_01[];
extern u8 option_shot_list_3_00_01_00_02_01[];
extern u8 option_shot_list_3_00_01_00_03_01[];
extern u8 option_shot_list_3_00_01_00_04_01[];
extern u8 option_shot_list_3_00_01_00_05_01[];
extern u8 option_shot_list_3_00_01_00_06_01[];
extern u8 option_shot_list_3_00_01_00_07_01[];
extern u8 option_shot_list_3_00_01_00_08_01[];
extern u8 option_shot_list_3_00_01_00_09_01[];
extern u8 option_shot_list_3_00_01_00_10_01[];
extern u8 option_shot_list_3_00_01_00_11_01[];
extern u8 option_shot_list_3_00_01_00_12_01[];
extern u8 option_shot_list_3_00_01_00_13_01[];
extern u8 option_shot_list_3_00_01_00_14_01[];
extern u8 option_shot_list_3_00_01_00_15_01[];
extern u8 option_shot_list_3_00_01_00_16_01[];
extern u8 option_shot_list_3_00_02_00_00_01[];
extern u8 option_shot_list_3_00_02_00_01_01[];
extern u8 option_shot_list_3_00_02_00_02_01[];
extern u8 option_shot_list_3_00_02_00_03_01[];
extern u8 option_shot_list_3_00_02_00_04_01[];
extern u8 option_shot_list_3_00_02_00_05_01[];
extern u8 option_shot_list_3_00_02_00_06_01[];
extern u8 option_shot_list_3_00_02_00_07_01[];
extern u8 option_shot_list_3_00_02_00_08_01[];
extern u8 option_shot_list_3_00_02_00_09_01[];
extern u8 option_shot_list_3_00_02_00_10_01[];
extern u8 option_shot_list_3_00_02_00_11_01[];
extern u8 option_shot_list_3_00_02_00_12_01[];
extern u8 option_shot_list_3_00_02_00_13_01[];
extern u8 option_shot_list_3_00_02_00_14_01[];
extern u8 option_shot_list_3_00_02_00_15_01[];
extern u8 option_shot_list_3_00_02_00_16_01[];
extern u8 option_shot_list_3_00_03_00_00_01[];
extern u8 option_shot_list_3_00_03_00_01_01[];
extern u8 option_shot_list_3_00_03_00_02_01[];
extern u8 option_shot_list_3_00_03_00_03_01[];
extern u8 option_shot_list_3_00_03_00_04_01[];
extern u8 option_shot_list_3_00_03_00_05_01[];
extern u8 option_shot_list_3_00_03_00_06_01[];
extern u8 option_shot_list_3_00_03_00_07_01[];
extern u8 option_shot_list_3_00_03_00_08_01[];
extern u8 option_shot_list_3_00_03_00_09_01[];
extern u8 option_shot_list_3_00_03_00_10_01[];
extern u8 option_shot_list_3_00_03_00_11_01[];
extern u8 option_shot_list_3_00_03_00_12_01[];
extern u8 option_shot_list_3_00_03_00_13_01[];
extern u8 option_shot_list_3_00_03_00_14_01[];
extern u8 option_shot_list_3_00_03_00_15_01[];
extern u8 option_shot_list_3_00_03_00_16_01[];
extern u8 option_shot_list_3_00_04_00_00_01[];
extern u8 option_shot_list_3_00_04_00_01_01[];
extern u8 option_shot_list_3_00_04_00_02_01[];
extern u8 option_shot_list_3_00_04_00_03_01[];
extern u8 option_shot_list_3_00_04_00_04_01[];
extern u8 option_shot_list_3_00_04_00_05_01[];
extern u8 option_shot_list_3_00_04_00_06_01[];
extern u8 option_shot_list_3_00_04_00_07_01[];
extern u8 option_shot_list_3_00_04_00_08_01[];
extern u8 option_shot_list_3_00_04_00_09_01[];
extern u8 option_shot_list_3_00_04_00_10_01[];
extern u8 option_shot_list_3_00_04_00_11_01[];
extern u8 option_shot_list_3_00_04_00_12_01[];
extern u8 option_shot_list_3_00_04_00_13_01[];
extern u8 option_shot_list_3_00_04_00_14_01[];
extern u8 option_shot_list_3_00_04_00_15_01[];
extern u8 option_shot_list_3_00_04_00_16_01[];
extern u8 option_shot_list_4_00_00_07[];
extern u8 option_shot_list_4_00_01_07[];
extern u8 option_shot_list_4_00_02_07[];
extern u8 option_shot_list_4_00_03_07[];
extern u8 option_shot_list_4_00_04_07[];
extern u8 player_shot_3_impact_frames_00[];
extern u8 player_shot_3_impact_frames_04[];
extern u8 player_shot_3_impact_frames_08[];
extern u8 player_shot_3_impact_frames_10[];
extern u8 player_shot_3_impact_frames_12[];
extern u8 player_shot_3_impact_frames_14[];
extern u8 player_shot_3_impact_frames_15[];
extern u8 player_shot_3_impact_frames_19[];
extern u8 player_shot_3_impact_frames_23[];
extern u8 player_shot_5_impact_frames_00[];
extern u8 player_shot_5_impact_frames_02[];
extern u8 player_shot_5_impact_frames_04[];
extern u8 player_shot_5_impact_frames_06[];
extern u8 player_shot_5_impact_frames_08[];
extern u8 player_shot_5_impact_frames_10[];
extern u8 player_shot_5_impact_frames_11[];
extern u8 player_shot_5_impact_frames_12[];
extern u8 player_shot_5_impact_frames_13[];
extern u8 player_shot_5_impact_frames_14[];
extern u8 player_shot_5_impact_frames_15[];
extern u8 player_shot_5_impact_frames_17[];
extern u8 player_shot_5_impact_frames_19[];
extern u8 player_shot_5_impact_frames_21[];
extern u8 player_shot_5_impact_frames_23[];
extern u8 option_shot_list_1_01_00_07[];
extern u8 player_shot_7_flight_028_01[];
extern u8 player_shot_7_flight_048_01[];
extern u8 player_shot_7_flight_068_01[];
extern u8 player_shot_7_flight_088_01[];
extern u8 player_shot_7_direction_5_00_01[];
extern u8 option_shot_list_4_01_00_07[];
extern u8 ship0_shot_list_1_01_00_07[];
extern u8 ship0_shot_list_1_03_00_07[];
extern u8 ship0_shot_list_1_05_00_07[];
extern u8 player_shot_7_impact_frames_00[];
extern u8 player_shot_7_impact_frames_02[];
extern u8 player_shot_7_impact_frames_06[];
extern u8 player_shot_7_impact_frames_10[];
extern u8 player_shot_7_impact_frames_11[];
extern u8 player_shot_7_impact_frames_13[];
extern u8 player_shot_7_impact_frames_15[];
extern u8 player_shot_7_impact_frames_17[];
extern u8 player_shot_7_impact_frames_21[];
extern u8 ship0_shot_list_3_00_00_07[];
extern u8 ship0_shot_list_3_00_01_07[];
extern u8 ship0_shot_list_3_00_02_07[];
extern u8 ship0_shot_list_3_00_03_07[];
extern u8 ship0_shot_list_3_00_04_07[];
extern u8 ship0_shot_list_3_02_00_07[];
extern u8 ship0_shot_list_3_02_01_07[];
extern u8 ship0_shot_list_3_02_02_07[];
extern u8 ship0_shot_list_3_02_03_07[];
extern u8 ship0_shot_list_3_02_04_07[];
extern u8 ship0_shot_list_3_04_00_07[];
extern u8 ship0_shot_list_3_04_01_07[];
extern u8 ship0_shot_list_3_04_02_07[];
extern u8 ship0_shot_list_3_04_03_07[];
extern u8 ship0_shot_list_3_04_04_07[];
extern u8 option_shot_list_1_02_00_07[];
extern u8 option_shot_list_1_02_01_07[];
extern u8 option_shot_list_1_02_02_07[];
extern u8 option_shot_list_1_02_03_07[];
extern u8 option_shot_list_1_02_04_07[];
extern u8 option_shot_list_3_02_00_00_00_01[];
extern u8 option_shot_list_3_02_00_00_01_01[];
extern u8 option_shot_list_3_02_00_00_02_01[];
extern u8 option_shot_list_3_02_00_00_03_01[];
extern u8 option_shot_list_3_02_00_00_04_01[];
extern u8 option_shot_list_3_02_00_00_05_01[];
extern u8 option_shot_list_3_02_00_00_06_01[];
extern u8 option_shot_list_3_02_00_00_07_01[];
extern u8 option_shot_list_3_02_00_00_08_01[];
extern u8 option_shot_list_3_02_00_00_09_01[];
extern u8 option_shot_list_3_02_00_00_10_01[];
extern u8 option_shot_list_3_02_00_00_11_01[];
extern u8 option_shot_list_3_02_00_00_12_01[];
extern u8 option_shot_list_3_02_00_00_13_01[];
extern u8 option_shot_list_3_02_00_00_14_01[];
extern u8 option_shot_list_3_02_00_00_15_01[];
extern u8 option_shot_list_3_02_00_00_16_01[];
extern u8 option_shot_list_3_02_01_00_00_01[];
extern u8 option_shot_list_3_02_01_00_01_01[];
extern u8 option_shot_list_3_02_01_00_02_01[];
extern u8 option_shot_list_3_02_01_00_03_01[];
extern u8 option_shot_list_3_02_01_00_04_01[];
extern u8 option_shot_list_3_02_01_00_05_01[];
extern u8 option_shot_list_3_02_01_00_06_01[];
extern u8 option_shot_list_3_02_01_00_07_01[];
extern u8 option_shot_list_3_02_01_00_08_01[];
extern u8 option_shot_list_3_02_01_00_09_01[];
extern u8 option_shot_list_3_02_01_00_10_01[];
extern u8 option_shot_list_3_02_01_00_11_01[];
extern u8 option_shot_list_3_02_01_00_12_01[];
extern u8 option_shot_list_3_02_01_00_13_01[];
extern u8 option_shot_list_3_02_01_00_14_01[];
extern u8 option_shot_list_3_02_01_00_15_01[];
extern u8 option_shot_list_3_02_01_00_16_01[];
extern u8 option_shot_list_3_02_02_00_00_01[];
extern u8 option_shot_list_3_02_02_00_01_01[];
extern u8 option_shot_list_3_02_02_00_02_01[];
extern u8 option_shot_list_3_02_02_00_03_01[];
extern u8 option_shot_list_3_02_02_00_04_01[];
extern u8 option_shot_list_3_02_02_00_05_01[];
extern u8 option_shot_list_3_02_02_00_06_01[];
extern u8 option_shot_list_3_02_02_00_07_01[];
extern u8 option_shot_list_3_02_02_00_08_01[];
extern u8 option_shot_list_3_02_02_00_09_01[];
extern u8 option_shot_list_3_02_02_00_10_01[];
extern u8 option_shot_list_3_02_02_00_11_01[];
extern u8 option_shot_list_3_02_02_00_12_01[];
extern u8 option_shot_list_3_02_02_00_13_01[];
extern u8 option_shot_list_3_02_02_00_14_01[];
extern u8 option_shot_list_3_02_02_00_15_01[];
extern u8 option_shot_list_3_02_02_00_16_01[];
extern u8 option_shot_list_3_02_03_00_00_01[];
extern u8 option_shot_list_3_02_03_00_01_01[];
extern u8 option_shot_list_3_02_03_00_02_01[];
extern u8 option_shot_list_3_02_03_00_03_01[];
extern u8 option_shot_list_3_02_03_00_04_01[];
extern u8 option_shot_list_3_02_03_00_05_01[];
extern u8 option_shot_list_3_02_03_00_06_01[];
extern u8 option_shot_list_3_02_03_00_07_01[];
extern u8 option_shot_list_3_02_03_00_08_01[];
extern u8 option_shot_list_3_02_03_00_09_01[];
extern u8 option_shot_list_3_02_03_00_10_01[];
extern u8 option_shot_list_3_02_03_00_11_01[];
extern u8 option_shot_list_3_02_03_00_12_01[];
extern u8 option_shot_list_3_02_03_00_13_01[];
extern u8 option_shot_list_3_02_03_00_14_01[];
extern u8 option_shot_list_3_02_03_00_15_01[];
extern u8 option_shot_list_3_02_03_00_16_01[];
extern u8 option_shot_list_3_02_04_00_00_01[];
extern u8 option_shot_list_3_02_04_00_01_01[];
extern u8 option_shot_list_3_02_04_00_02_01[];
extern u8 option_shot_list_3_02_04_00_03_01[];
extern u8 option_shot_list_3_02_04_00_04_01[];
extern u8 option_shot_list_3_02_04_00_05_01[];
extern u8 option_shot_list_3_02_04_00_06_01[];
extern u8 option_shot_list_3_02_04_00_07_01[];
extern u8 option_shot_list_3_02_04_00_08_01[];
extern u8 option_shot_list_3_02_04_00_09_01[];
extern u8 option_shot_list_3_02_04_00_10_01[];
extern u8 option_shot_list_3_02_04_00_11_01[];
extern u8 option_shot_list_3_02_04_00_12_01[];
extern u8 option_shot_list_3_02_04_00_13_01[];
extern u8 option_shot_list_3_02_04_00_14_01[];
extern u8 option_shot_list_3_02_04_00_15_01[];
extern u8 option_shot_list_3_02_04_00_16_01[];
extern u8 option_shot_list_4_02_00_07[];
extern u8 option_shot_list_4_02_01_07[];
extern u8 option_shot_list_4_02_02_07[];
extern u8 option_shot_list_4_02_03_07[];
extern u8 option_shot_list_4_02_04_07[];
extern u8 player_shot_4_impact_frames_00[];
extern u8 player_shot_4_impact_frames_04[];
extern u8 player_shot_4_impact_frames_08[];
extern u8 player_shot_4_impact_frames_10[];
extern u8 player_shot_4_impact_frames_12[];
extern u8 player_shot_4_impact_frames_14[];
extern u8 player_shot_4_impact_frames_15[];
extern u8 player_shot_4_impact_frames_19[];
extern u8 player_shot_4_impact_frames_23[];
extern u8 player_shot_6_impact_frames_00[];
extern u8 player_shot_6_impact_frames_02[];
extern u8 player_shot_6_impact_frames_04[];
extern u8 player_shot_6_impact_frames_06[];
extern u8 player_shot_6_impact_frames_08[];
extern u8 player_shot_6_impact_frames_10[];
extern u8 player_shot_6_impact_frames_11[];
extern u8 player_shot_6_impact_frames_12[];
extern u8 player_shot_6_impact_frames_13[];
extern u8 player_shot_6_impact_frames_14[];
extern u8 player_shot_6_impact_frames_15[];
extern u8 player_shot_6_impact_frames_17[];
extern u8 player_shot_6_impact_frames_19[];
extern u8 player_shot_6_impact_frames_21[];
extern u8 player_shot_6_impact_frames_23[];
extern u8 option_shot_list_1_03_00_07[];
extern u8 player_shot_8_flight_028_01[];
extern u8 player_shot_8_flight_048_01[];
extern u8 player_shot_8_flight_068_01[];
extern u8 player_shot_8_flight_088_01[];
extern u8 replay_targets_shot_lists_292[];
extern u8 option_shot_list_4_03_00_07[];
extern u8 ship0_shot_list_3_01_00_07[];
extern u8 ship0_shot_list_3_03_00_07[];
extern u8 ship0_shot_list_3_05_00_07[];
extern u8 player_shot_8_impact_frames_00[];
extern u8 player_shot_8_impact_frames_02[];
extern u8 player_shot_8_impact_frames_06[];
extern u8 player_shot_8_impact_frames_10[];
extern u8 player_shot_8_impact_frames_11[];
extern u8 player_shot_8_impact_frames_13[];
extern u8 player_shot_8_impact_frames_15[];
extern u8 player_shot_8_impact_frames_17[];
extern u8 player_shot_8_impact_frames_21[];
extern u8 player_shot_1_impact_frames_00[];
extern u8 player_shot_1_impact_frames_02[];
extern u8 player_shot_1_impact_frames_04[];
extern u8 player_shot_1_impact_frames_06[];
extern u8 player_shot_1_impact_frames_08[];
extern u8 player_shot_1_impact_frames_10[];
extern u8 player_shot_1_impact_frames_11[];
extern u8 player_shot_1_impact_frames_12[];
extern u8 player_shot_1_impact_frames_13[];
extern u8 player_shot_1_impact_frames_14[];
extern u8 player_shot_1_impact_frames_15[];
extern u8 player_shot_1_impact_frames_17[];
extern u8 player_shot_1_impact_frames_19[];
extern u8 player_shot_1_impact_frames_21[];
extern u8 player_shot_1_impact_frames_23[];
extern u8 player_shot_2_impact_frames_00[];
extern u8 player_shot_2_impact_frames_02[];
extern u8 player_shot_2_impact_frames_04[];
extern u8 player_shot_2_impact_frames_06[];
extern u8 player_shot_2_impact_frames_08[];
extern u8 player_shot_2_impact_frames_10[];
extern u8 player_shot_2_impact_frames_11[];
extern u8 player_shot_2_impact_frames_12[];
extern u8 player_shot_2_impact_frames_13[];
extern u8 player_shot_2_impact_frames_14[];
extern u8 player_shot_2_impact_frames_15[];
extern u8 player_shot_2_impact_frames_17[];
extern u8 player_shot_2_impact_frames_19[];
extern u8 player_shot_2_impact_frames_21[];
extern u8 player_shot_2_impact_frames_23[];
extern u8 option_sprites_b_00_01_05[];
extern u8 option_sprites_b_00_02_05[];
extern u8 option_sprites_b_00_03_05[];
extern u8 option_sprites_b_00_04_05[];
extern u8 option_sprites_b_01_00_05[];
extern u8 option_sprites_b_01_01_05[];
extern u8 option_sprites_b_01_02_05[];
extern u8 option_sprites_b_01_03_05[];
extern u8 option_sprites_b_01_04_05[];
extern u8 option_hyper_sprite_b_00_05[];
extern u8 replay_targets_option_sprites_11[];
extern u8 replay_targets_option_sprites_12[];
extern u8 replay_targets_option_sprites_13[];
extern u8 replay_targets_option_sprites_14[];
extern u8 replay_targets_option_sprites_15[];
extern u8 replay_targets_option_sprites_16[];
extern u8 replay_targets_option_sprites_17[];
extern u8 replay_targets_option_sprites_18[];
extern u8 option_power_value_00[];
extern u8 option_power_value_01[];
extern u8 option_power_value_02[];
extern u8 option_power_value_03[];
extern u8 option_power_value_04[];
extern u8 option_power_value_05[];
extern u8 option_power_value_06[];
extern u8 option_power_value_07[];
extern u8 option_power_value_08[];
extern u8 option_power_value_09[];
extern u8 option_strong_param_00[];
extern u8 option_strong_param_01[];
extern u8 option_strong_param_02[];
extern u8 option_strong_param_03[];
extern u8 option_strong_param_04[];
extern u8 option_strong_param_05[];
extern u8 option_strong_param_06[];
extern u8 option_strong_param_07[];
extern u8 option_strong_param_08[];
extern u8 option_strong_param_09[];
extern u8 option_hyper_param_00[];
extern u8 option_hyper_param_01[];
extern u8 option_hyper_param_02[];
extern u8 option_hyper_param_03[];
extern u8 option_hyper_param_04[];
extern u8 option_power_value_00_07[];
extern u8 option_power_value_05_07[];
extern u8 option_strong_param_00_07[];
extern u8 option_strong_param_05_07[];
extern u8 option_hyper_param_00_07[];
extern u8 option_power_value_00_05[];
extern u8 option_power_value_05_05[];
extern u8 option_strong_param_00_05[];
extern u8 option_hyper_param_00_05[];
extern u8 option_power_value_00_08[];
extern u8 option_power_value_01_08[];
extern u8 option_power_value_02_08[];
extern u8 option_power_value_03_08[];
extern u8 option_power_value_04_08[];
extern u8 option_power_value_05_08[];
extern u8 option_power_value_06_08[];
extern u8 option_power_value_07_08[];
extern u8 option_power_value_08_08[];
extern u8 option_power_value_09_08[];
extern u8 option_strong_param_00_08[];
extern u8 option_strong_param_01_08[];
extern u8 option_strong_param_02_08[];
extern u8 option_strong_param_03_08[];
extern u8 option_strong_param_04_08[];
extern u8 replay_blocks_option_params_19[];
extern u8 replay_blocks_option_params_20[];
extern u8 replay_blocks_option_params_21[];
extern u8 replay_blocks_option_params_22[];
extern u8 option_hyper_param_00_08[];
extern u8 replay_targets_option_params_b_0[];
extern u8 replay_targets_option_params_b_1[];
extern u8 replay_targets_option_params_b_2[];
extern u8 replay_targets_option_params_b_3[];
extern u8 replay_targets_option_params_b_4[];
extern u8 replay_targets_option_params_b_5[];
extern u8 replay_targets_option_params_b_6[];
extern u8 replay_targets_option_params_b_7[];
extern u8 replay_targets_option_params_b_8[];
extern u8 replay_targets_option_params_b_9[];
extern u8 replay_targets_option_params_b_10[];
extern u8 replay_targets_option_params_b_11[];
extern u8 replay_targets_option_params_b_12[];
extern u8 replay_targets_option_params_b_13[];
extern u8 replay_targets_option_params_b_14[];
extern u8 replay_targets_option_params_b_15[];
extern u8 replay_targets_option_params_b_16[];
extern u8 replay_targets_option_params_b_17[];
extern u8 replay_targets_option_params_b_18[];
extern u8 replay_targets_option_params_b_19[];
extern u8 spread_bomb_a_phase1_frames[];
extern u8 spread_bomb_b_phase1_frames[];
extern u8 spread_bomb_a_phase2_frames[];
extern u8 spread_bomb_b_phase2_frames[];
extern u8 spread_bomb_a_phase3_frames[];
extern u8 spread_bomb_b_phase3_frames[];
extern u8 laser_bomb_a_base_frames[];
extern u8 laser_bomb_a_muzzle_frames[];
extern u8 laser_bomb_a_tip_frames[];
extern u8 laser_bomb_a_impact_frames[];
extern u8 laser_bomb_a_beam_frames[];
extern u8 laser_bomb_a_beam_frame_07[];
extern u8 laser_bomb_a_beam_frame_06[];
extern u8 laser_bomb_a_beam_frame_05[];
extern u8 laser_bomb_a_beam_frame_04[];
extern u8 laser_bomb_a_beam_frame_03[];
extern u8 laser_bomb_a_beam_frame_02[];
extern u8 laser_bomb_a_beam_frame_01[];
extern u8 laser_bomb_a_beam_frame_00[];
extern u8 laser_bomb_a_beam_table[];
extern u8 laser_bomb_a_beam_row_00[];
extern u8 laser_bomb_a_beam_row_01[];
extern u8 laser_bomb_a_beam_row_02[];
extern u8 laser_bomb_a_beam_row_03[];
extern u8 laser_bomb_a_beam_row_04[];
extern u8 laser_bomb_a_beam_row_05[];
extern u8 laser_bomb_a_beam_row_06[];
extern u8 laser_bomb_a_beam_row_07[];
extern u8 laser_bomb_a_beam_row_08[];
extern u8 laser_bomb_a_beam_row_09[];
extern u8 laser_bomb_a_beam_row_10[];
extern u8 laser_bomb_a_beam_row_11[];
extern u8 laser_bomb_b_base_frames[];
extern u8 laser_bomb_b_muzzle_frames[];
extern u8 laser_bomb_b_tip_frames[];
extern u8 laser_bomb_b_impact_frames[];
extern u8 laser_bomb_b_beam_frames[];
extern u8 laser_bomb_b_beam_frame_07[];
extern u8 laser_bomb_b_beam_frame_06[];
extern u8 laser_bomb_b_beam_frame_05[];
extern u8 laser_bomb_b_beam_frame_04[];
extern u8 laser_bomb_b_beam_frame_03[];
extern u8 laser_bomb_b_beam_frame_02[];
extern u8 laser_bomb_b_beam_frame_01[];
extern u8 laser_bomb_b_beam_frame_00[];
extern u8 laser_bomb_b_beam_table[];
extern u8 laser_bomb_b_beam_row_00[];
extern u8 laser_bomb_b_beam_row_01[];
extern u8 laser_bomb_b_beam_row_02[];
extern u8 laser_bomb_b_beam_row_03[];
extern u8 laser_bomb_b_beam_row_04[];
extern u8 laser_bomb_b_beam_row_05[];
extern u8 laser_bomb_b_beam_row_06[];
extern u8 laser_bomb_b_beam_row_07[];
extern u8 laser_bomb_b_beam_row_08[];
extern u8 laser_bomb_b_beam_row_09[];
extern u8 laser_bomb_b_beam_row_10[];
extern u8 laser_bomb_b_beam_row_11[];
extern u8 laser_bomb_template[];
extern u8 laser_bomb_segment_template[];
extern u8 player_shot_levels_0[];
extern u8 player_laser_levels_0[];
extern u8 player_shot_levels_1[];
extern u8 player_laser_levels_1[];
extern u8 player_shot_levels_2[];
extern u8 player_laser_levels_2[];
extern u8 player_shot_levels_3[];
extern u8 player_laser_levels_3[];
extern u8 player_shot_levels_4[];
extern u8 player_laser_levels_4[];
extern u8 player_shot_levels_5[];
extern u8 player_laser_levels_5[];

void *replay_targets_option_style_a[] = {
    option_style_param_00_04,
    option_style_param_01_04,
    option_style_param_02_04,
};

void *replay_targets_option_style_b[] = {
    option_style_param_00_15,
    option_style_param_01_15,
    option_style_param_02_15,
};

void *replay_targets_option_style_c[] = {
    option_style_param_00_19,
    option_style_param_01_19,
    option_style_param_02_19,
};

void *replay_targets_shot_lists[] = {
    ship0_shot_list_1_00_00_07,
    ship0_shot_list_1_00_01_07,
    ship0_shot_list_1_00_02_07,
    ship0_shot_list_1_00_03_07,
    ship0_shot_list_1_00_04_07,
    ship0_shot_list_1_02_00_07,
    ship0_shot_list_1_02_01_07,
    ship0_shot_list_1_02_02_07,
    ship0_shot_list_1_02_03_07,
    ship0_shot_list_1_02_04_07,
    ship0_shot_list_1_04_00_07,
    ship0_shot_list_1_04_01_07,
    ship0_shot_list_1_04_02_07,
    ship0_shot_list_1_04_03_07,
    ship0_shot_list_1_04_04_07,
    option_shot_list_1_00_00_07,
    option_shot_list_1_00_01_07,
    option_shot_list_1_00_02_07,
    option_shot_list_1_00_03_07,
    option_shot_list_1_00_04_07,
    option_shot_list_3_00_00_00_00_01,
    option_shot_list_3_00_00_00_01_01,
    option_shot_list_3_00_00_00_02_01,
    option_shot_list_3_00_00_00_03_01,
    option_shot_list_3_00_00_00_04_01,
    option_shot_list_3_00_00_00_05_01,
    option_shot_list_3_00_00_00_06_01,
    option_shot_list_3_00_00_00_07_01,
    option_shot_list_3_00_00_00_08_01,
    option_shot_list_3_00_00_00_09_01,
    option_shot_list_3_00_00_00_10_01,
    option_shot_list_3_00_00_00_11_01,
    option_shot_list_3_00_00_00_12_01,
    option_shot_list_3_00_00_00_13_01,
    option_shot_list_3_00_00_00_14_01,
    option_shot_list_3_00_00_00_15_01,
    option_shot_list_3_00_00_00_16_01,
    option_shot_list_3_00_01_00_00_01,
    option_shot_list_3_00_01_00_01_01,
    option_shot_list_3_00_01_00_02_01,
    option_shot_list_3_00_01_00_03_01,
    option_shot_list_3_00_01_00_04_01,
    option_shot_list_3_00_01_00_05_01,
    option_shot_list_3_00_01_00_06_01,
    option_shot_list_3_00_01_00_07_01,
    option_shot_list_3_00_01_00_08_01,
    option_shot_list_3_00_01_00_09_01,
    option_shot_list_3_00_01_00_10_01,
    option_shot_list_3_00_01_00_11_01,
    option_shot_list_3_00_01_00_12_01,
    option_shot_list_3_00_01_00_13_01,
    option_shot_list_3_00_01_00_14_01,
    option_shot_list_3_00_01_00_15_01,
    option_shot_list_3_00_01_00_16_01,
    option_shot_list_3_00_02_00_00_01,
    option_shot_list_3_00_02_00_01_01,
    option_shot_list_3_00_02_00_02_01,
    option_shot_list_3_00_02_00_03_01,
    option_shot_list_3_00_02_00_04_01,
    option_shot_list_3_00_02_00_05_01,
    option_shot_list_3_00_02_00_06_01,
    option_shot_list_3_00_02_00_07_01,
    option_shot_list_3_00_02_00_08_01,
    option_shot_list_3_00_02_00_09_01,
    option_shot_list_3_00_02_00_10_01,
    option_shot_list_3_00_02_00_11_01,
    option_shot_list_3_00_02_00_12_01,
    option_shot_list_3_00_02_00_13_01,
    option_shot_list_3_00_02_00_14_01,
    option_shot_list_3_00_02_00_15_01,
    option_shot_list_3_00_02_00_16_01,
    option_shot_list_3_00_03_00_00_01,
    option_shot_list_3_00_03_00_01_01,
    option_shot_list_3_00_03_00_02_01,
    option_shot_list_3_00_03_00_03_01,
    option_shot_list_3_00_03_00_04_01,
    option_shot_list_3_00_03_00_05_01,
    option_shot_list_3_00_03_00_06_01,
    option_shot_list_3_00_03_00_07_01,
    option_shot_list_3_00_03_00_08_01,
    option_shot_list_3_00_03_00_09_01,
    option_shot_list_3_00_03_00_10_01,
    option_shot_list_3_00_03_00_11_01,
    option_shot_list_3_00_03_00_12_01,
    option_shot_list_3_00_03_00_13_01,
    option_shot_list_3_00_03_00_14_01,
    option_shot_list_3_00_03_00_15_01,
    option_shot_list_3_00_03_00_16_01,
    option_shot_list_3_00_04_00_00_01,
    option_shot_list_3_00_04_00_01_01,
    option_shot_list_3_00_04_00_02_01,
    option_shot_list_3_00_04_00_03_01,
    option_shot_list_3_00_04_00_04_01,
    option_shot_list_3_00_04_00_05_01,
    option_shot_list_3_00_04_00_06_01,
    option_shot_list_3_00_04_00_07_01,
    option_shot_list_3_00_04_00_08_01,
    option_shot_list_3_00_04_00_09_01,
    option_shot_list_3_00_04_00_10_01,
    option_shot_list_3_00_04_00_11_01,
    option_shot_list_3_00_04_00_12_01,
    option_shot_list_3_00_04_00_13_01,
    option_shot_list_3_00_04_00_14_01,
    option_shot_list_3_00_04_00_15_01,
    option_shot_list_3_00_04_00_16_01,
    option_shot_list_4_00_00_07,
    option_shot_list_4_00_01_07,
    option_shot_list_4_00_02_07,
    option_shot_list_4_00_03_07,
    option_shot_list_4_00_04_07,
    player_shot_3_impact_frames_00,
    player_shot_3_impact_frames_04,
    player_shot_3_impact_frames_08,
    player_shot_3_impact_frames_10,
    player_shot_3_impact_frames_12,
    player_shot_3_impact_frames_14,
    player_shot_3_impact_frames_15,
    player_shot_3_impact_frames_19,
    player_shot_3_impact_frames_23,
    player_shot_5_impact_frames_00,
    player_shot_5_impact_frames_02,
    player_shot_5_impact_frames_04,
    player_shot_5_impact_frames_06,
    player_shot_5_impact_frames_08,
    player_shot_5_impact_frames_10,
    player_shot_5_impact_frames_11,
    player_shot_5_impact_frames_12,
    player_shot_5_impact_frames_13,
    player_shot_5_impact_frames_14,
    player_shot_5_impact_frames_15,
    player_shot_5_impact_frames_17,
    player_shot_5_impact_frames_19,
    player_shot_5_impact_frames_21,
    player_shot_5_impact_frames_23,
    option_shot_list_1_01_00_07,
    player_shot_7_flight_028_01,
    player_shot_7_flight_048_01,
    player_shot_7_flight_068_01,
    player_shot_7_flight_088_01,
    player_shot_7_direction_5_00_01,
    option_shot_list_4_01_00_07,
    ship0_shot_list_1_01_00_07,
    ship0_shot_list_1_03_00_07,
    ship0_shot_list_1_05_00_07,
    player_shot_7_impact_frames_00,
    player_shot_7_impact_frames_02,
    player_shot_7_impact_frames_06,
    player_shot_7_impact_frames_10,
    player_shot_7_impact_frames_11,
    player_shot_7_impact_frames_13,
    player_shot_7_impact_frames_15,
    player_shot_7_impact_frames_17,
    player_shot_7_impact_frames_21,
    ship0_shot_list_3_00_00_07,
    ship0_shot_list_3_00_01_07,
    ship0_shot_list_3_00_02_07,
    ship0_shot_list_3_00_03_07,
    ship0_shot_list_3_00_04_07,
    ship0_shot_list_3_02_00_07,
    ship0_shot_list_3_02_01_07,
    ship0_shot_list_3_02_02_07,
    ship0_shot_list_3_02_03_07,
    ship0_shot_list_3_02_04_07,
    ship0_shot_list_3_04_00_07,
    ship0_shot_list_3_04_01_07,
    ship0_shot_list_3_04_02_07,
    ship0_shot_list_3_04_03_07,
    ship0_shot_list_3_04_04_07,
    option_shot_list_1_02_00_07,
    option_shot_list_1_02_01_07,
    option_shot_list_1_02_02_07,
    option_shot_list_1_02_03_07,
    option_shot_list_1_02_04_07,
    option_shot_list_3_02_00_00_00_01,
    option_shot_list_3_02_00_00_01_01,
    option_shot_list_3_02_00_00_02_01,
    option_shot_list_3_02_00_00_03_01,
    option_shot_list_3_02_00_00_04_01,
    option_shot_list_3_02_00_00_05_01,
    option_shot_list_3_02_00_00_06_01,
    option_shot_list_3_02_00_00_07_01,
    option_shot_list_3_02_00_00_08_01,
    option_shot_list_3_02_00_00_09_01,
    option_shot_list_3_02_00_00_10_01,
    option_shot_list_3_02_00_00_11_01,
    option_shot_list_3_02_00_00_12_01,
    option_shot_list_3_02_00_00_13_01,
    option_shot_list_3_02_00_00_14_01,
    option_shot_list_3_02_00_00_15_01,
    option_shot_list_3_02_00_00_16_01,
    option_shot_list_3_02_01_00_00_01,
    option_shot_list_3_02_01_00_01_01,
    option_shot_list_3_02_01_00_02_01,
    option_shot_list_3_02_01_00_03_01,
    option_shot_list_3_02_01_00_04_01,
    option_shot_list_3_02_01_00_05_01,
    option_shot_list_3_02_01_00_06_01,
    option_shot_list_3_02_01_00_07_01,
    option_shot_list_3_02_01_00_08_01,
    option_shot_list_3_02_01_00_09_01,
    option_shot_list_3_02_01_00_10_01,
    option_shot_list_3_02_01_00_11_01,
    option_shot_list_3_02_01_00_12_01,
    option_shot_list_3_02_01_00_13_01,
    option_shot_list_3_02_01_00_14_01,
    option_shot_list_3_02_01_00_15_01,
    option_shot_list_3_02_01_00_16_01,
    option_shot_list_3_02_02_00_00_01,
    option_shot_list_3_02_02_00_01_01,
    option_shot_list_3_02_02_00_02_01,
    option_shot_list_3_02_02_00_03_01,
    option_shot_list_3_02_02_00_04_01,
    option_shot_list_3_02_02_00_05_01,
    option_shot_list_3_02_02_00_06_01,
    option_shot_list_3_02_02_00_07_01,
    option_shot_list_3_02_02_00_08_01,
    option_shot_list_3_02_02_00_09_01,
    option_shot_list_3_02_02_00_10_01,
    option_shot_list_3_02_02_00_11_01,
    option_shot_list_3_02_02_00_12_01,
    option_shot_list_3_02_02_00_13_01,
    option_shot_list_3_02_02_00_14_01,
    option_shot_list_3_02_02_00_15_01,
    option_shot_list_3_02_02_00_16_01,
    option_shot_list_3_02_03_00_00_01,
    option_shot_list_3_02_03_00_01_01,
    option_shot_list_3_02_03_00_02_01,
    option_shot_list_3_02_03_00_03_01,
    option_shot_list_3_02_03_00_04_01,
    option_shot_list_3_02_03_00_05_01,
    option_shot_list_3_02_03_00_06_01,
    option_shot_list_3_02_03_00_07_01,
    option_shot_list_3_02_03_00_08_01,
    option_shot_list_3_02_03_00_09_01,
    option_shot_list_3_02_03_00_10_01,
    option_shot_list_3_02_03_00_11_01,
    option_shot_list_3_02_03_00_12_01,
    option_shot_list_3_02_03_00_13_01,
    option_shot_list_3_02_03_00_14_01,
    option_shot_list_3_02_03_00_15_01,
    option_shot_list_3_02_03_00_16_01,
    option_shot_list_3_02_04_00_00_01,
    option_shot_list_3_02_04_00_01_01,
    option_shot_list_3_02_04_00_02_01,
    option_shot_list_3_02_04_00_03_01,
    option_shot_list_3_02_04_00_04_01,
    option_shot_list_3_02_04_00_05_01,
    option_shot_list_3_02_04_00_06_01,
    option_shot_list_3_02_04_00_07_01,
    option_shot_list_3_02_04_00_08_01,
    option_shot_list_3_02_04_00_09_01,
    option_shot_list_3_02_04_00_10_01,
    option_shot_list_3_02_04_00_11_01,
    option_shot_list_3_02_04_00_12_01,
    option_shot_list_3_02_04_00_13_01,
    option_shot_list_3_02_04_00_14_01,
    option_shot_list_3_02_04_00_15_01,
    option_shot_list_3_02_04_00_16_01,
    option_shot_list_4_02_00_07,
    option_shot_list_4_02_01_07,
    option_shot_list_4_02_02_07,
    option_shot_list_4_02_03_07,
    option_shot_list_4_02_04_07,
    player_shot_4_impact_frames_00,
    player_shot_4_impact_frames_04,
    player_shot_4_impact_frames_08,
    player_shot_4_impact_frames_10,
    player_shot_4_impact_frames_12,
    player_shot_4_impact_frames_14,
    player_shot_4_impact_frames_15,
    player_shot_4_impact_frames_19,
    player_shot_4_impact_frames_23,
    player_shot_6_impact_frames_00,
    player_shot_6_impact_frames_02,
    player_shot_6_impact_frames_04,
    player_shot_6_impact_frames_06,
    player_shot_6_impact_frames_08,
    player_shot_6_impact_frames_10,
    player_shot_6_impact_frames_11,
    player_shot_6_impact_frames_12,
    player_shot_6_impact_frames_13,
    player_shot_6_impact_frames_14,
    player_shot_6_impact_frames_15,
    player_shot_6_impact_frames_17,
    player_shot_6_impact_frames_19,
    player_shot_6_impact_frames_21,
    player_shot_6_impact_frames_23,
    option_shot_list_1_03_00_07,
    player_shot_8_flight_028_01,
    player_shot_8_flight_048_01,
    player_shot_8_flight_068_01,
    player_shot_8_flight_088_01,
    replay_targets_shot_lists_292,
    option_shot_list_4_03_00_07,
    ship0_shot_list_3_01_00_07,
    ship0_shot_list_3_03_00_07,
    ship0_shot_list_3_05_00_07,
    player_shot_8_impact_frames_00,
    player_shot_8_impact_frames_02,
    player_shot_8_impact_frames_06,
    player_shot_8_impact_frames_10,
    player_shot_8_impact_frames_11,
    player_shot_8_impact_frames_13,
    player_shot_8_impact_frames_15,
    player_shot_8_impact_frames_17,
    player_shot_8_impact_frames_21,
    player_shot_1_impact_frames_00,
    player_shot_1_impact_frames_02,
    player_shot_1_impact_frames_04,
    player_shot_1_impact_frames_06,
    player_shot_1_impact_frames_08,
    player_shot_1_impact_frames_10,
    player_shot_1_impact_frames_11,
    player_shot_1_impact_frames_12,
    player_shot_1_impact_frames_13,
    player_shot_1_impact_frames_14,
    player_shot_1_impact_frames_15,
    player_shot_1_impact_frames_17,
    player_shot_1_impact_frames_19,
    player_shot_1_impact_frames_21,
    player_shot_1_impact_frames_23,
    player_shot_2_impact_frames_00,
    player_shot_2_impact_frames_02,
    player_shot_2_impact_frames_04,
    player_shot_2_impact_frames_06,
    player_shot_2_impact_frames_08,
    player_shot_2_impact_frames_10,
    player_shot_2_impact_frames_11,
    player_shot_2_impact_frames_12,
    player_shot_2_impact_frames_13,
    player_shot_2_impact_frames_14,
    player_shot_2_impact_frames_15,
    player_shot_2_impact_frames_17,
    player_shot_2_impact_frames_19,
    player_shot_2_impact_frames_21,
    player_shot_2_impact_frames_23,
};

void *replay_targets_option_sprites[] = {
    bomb_display_data.option_frames,
    option_sprites_b_00_01_05,
    option_sprites_b_00_02_05,
    option_sprites_b_00_03_05,
    option_sprites_b_00_04_05,
    option_sprites_b_01_00_05,
    option_sprites_b_01_01_05,
    option_sprites_b_01_02_05,
    option_sprites_b_01_03_05,
    option_sprites_b_01_04_05,
    option_hyper_sprite_b_00_05,
    replay_targets_option_sprites_11,
    replay_targets_option_sprites_12,
    replay_targets_option_sprites_13,
    replay_targets_option_sprites_14,
    replay_targets_option_sprites_15,
    replay_targets_option_sprites_16,
    replay_targets_option_sprites_17,
    replay_targets_option_sprites_18,
    option_power_value_00,
    option_power_value_01,
    option_power_value_02,
    option_power_value_03,
    option_power_value_04,
    option_power_value_05,
    option_power_value_06,
    option_power_value_07,
    option_power_value_08,
    option_power_value_09,
    option_strong_param_00,
    option_strong_param_01,
    option_strong_param_02,
    option_strong_param_03,
    option_strong_param_04,
    option_strong_param_05,
    option_strong_param_06,
    option_strong_param_07,
    option_strong_param_08,
    option_strong_param_09,
    option_hyper_param_00,
    option_hyper_param_01,
    option_hyper_param_02,
    option_hyper_param_03,
    option_hyper_param_04,
};

void *replay_targets_option_params_a[] = {
    option_power_value_00_07,
    option_power_value_05_07,
    option_strong_param_00_07,
    option_strong_param_05_07,
    option_hyper_param_00_07,
};

void *replay_blocks_option_params[] = {
    option_power_value_00_05,
    option_power_value_05_05,
    option_strong_param_00_05,
    option_hyper_param_00_05,
    option_power_value_00_08,
    option_power_value_01_08,
    option_power_value_02_08,
    option_power_value_03_08,
    option_power_value_04_08,
    option_power_value_05_08,
    option_power_value_06_08,
    option_power_value_07_08,
    option_power_value_08_08,
    option_power_value_09_08,
    option_strong_param_00_08,
    option_strong_param_01_08,
    option_strong_param_02_08,
    option_strong_param_03_08,
    option_strong_param_04_08,
    replay_blocks_option_params_19,
    replay_blocks_option_params_20,
    replay_blocks_option_params_21,
    replay_blocks_option_params_22,
    option_hyper_param_00_08,
};

s32 replay_block_sizes_option_params[] = {
    50, 50, 50, 50, 14, 14, 14, 14,
    14, 14, 14, 14, 14, 14, 14, 14,
    14, 14, 14,
#ifdef DDPDOJ_PC
    14, 14, 14, 14, 14,
#endif
};

void *replay_targets_option_params_b[] = {
    replay_targets_option_params_b_0,
    replay_targets_option_params_b_1,
    replay_targets_option_params_b_2,
    replay_targets_option_params_b_3,
    replay_targets_option_params_b_4,
    replay_targets_option_params_b_5,
    replay_targets_option_params_b_6,
    replay_targets_option_params_b_7,
    replay_targets_option_params_b_8,
    replay_targets_option_params_b_9,
    replay_targets_option_params_b_10,
    replay_targets_option_params_b_11,
    replay_targets_option_params_b_12,
    replay_targets_option_params_b_13,
    replay_targets_option_params_b_14,
    replay_targets_option_params_b_15,
    replay_targets_option_params_b_16,
    replay_targets_option_params_b_17,
    replay_targets_option_params_b_18,
    replay_targets_option_params_b_19,
};

void *replay_blocks_bomb[] = {
    spread_bomb_a_phase1_frames,
    spread_bomb_b_phase1_frames,
    spread_bomb_a_phase2_frames,
    spread_bomb_b_phase2_frames,
    spread_bomb_a_phase3_frames,
    spread_bomb_b_phase3_frames,
};

s32 replay_block_sizes_bomb[] = {
    50, 50, 32, 32, 20, 20,
};

void *replay_targets_bomb[] = {
    laser_bomb_a_base_frames,
    laser_bomb_a_muzzle_frames,
    laser_bomb_a_tip_frames,
    laser_bomb_a_impact_frames,
    laser_bomb_a_beam_frames,
    laser_bomb_a_beam_frame_07,
    laser_bomb_a_beam_frame_06,
    laser_bomb_a_beam_frame_05,
    laser_bomb_a_beam_frame_04,
    laser_bomb_a_beam_frame_03,
    laser_bomb_a_beam_frame_02,
    laser_bomb_a_beam_frame_01,
    laser_bomb_a_beam_frame_00,
    laser_bomb_a_beam_table,
    laser_bomb_a_beam_row_00,
    laser_bomb_a_beam_row_01,
    laser_bomb_a_beam_row_02,
    laser_bomb_a_beam_row_03,
    laser_bomb_a_beam_row_04,
    laser_bomb_a_beam_row_05,
    laser_bomb_a_beam_row_06,
    laser_bomb_a_beam_row_07,
    laser_bomb_a_beam_row_08,
    laser_bomb_a_beam_row_09,
    laser_bomb_a_beam_row_10,
    laser_bomb_a_beam_row_11,
    laser_bomb_b_base_frames,
    laser_bomb_b_muzzle_frames,
    laser_bomb_b_tip_frames,
    laser_bomb_b_impact_frames,
    laser_bomb_b_beam_frames,
    laser_bomb_b_beam_frame_07,
    laser_bomb_b_beam_frame_06,
    laser_bomb_b_beam_frame_05,
    laser_bomb_b_beam_frame_04,
    laser_bomb_b_beam_frame_03,
    laser_bomb_b_beam_frame_02,
    laser_bomb_b_beam_frame_01,
    laser_bomb_b_beam_frame_00,
    laser_bomb_b_beam_table,
    laser_bomb_b_beam_row_00,
    laser_bomb_b_beam_row_01,
    laser_bomb_b_beam_row_02,
    laser_bomb_b_beam_row_03,
    laser_bomb_b_beam_row_04,
    laser_bomb_b_beam_row_05,
    laser_bomb_b_beam_row_06,
    laser_bomb_b_beam_row_07,
    laser_bomb_b_beam_row_08,
    laser_bomb_b_beam_row_09,
    laser_bomb_b_beam_row_10,
    laser_bomb_b_beam_row_11,
    laser_bomb_template,
    laser_bomb_segment_template,
};

void *replay_blocks_weapon_levels[] = {
    player_shot_levels_0,
    player_laser_levels_0,
    player_shot_levels_1,
    player_laser_levels_1,
    player_shot_levels_2,
    player_laser_levels_2,
    player_shot_levels_3,
    player_laser_levels_3,
    player_shot_levels_4,
    player_laser_levels_4,
    player_shot_levels_5,
    player_laser_levels_5,
};

s32 replay_block_sizes_weapon_levels[] = {
    10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10,
};

void replay_text_layer_load(const ReplaySnapshot *src);

typedef struct {
    f32 v[4];
} Vec4;




#ifdef DDPDOJ_PC
_Static_assert(sizeof(ReplaySnapshot) == 0x5534, "recorded snapshot size");
_Static_assert(offsetof(ReplayHeader, session) == REPLAY_SESSION_OFFSET, "replay session offset");
_Static_assert(sizeof(ReplaySession) == 8, "replay session size");
_Static_assert(offsetof(ReplayHeader, session) == 0x38, "replay session offset");
_Static_assert(offsetof(ReplayPayload, snapshot) == 0x400, "recorded snapshot offset");
_Static_assert(offsetof(ReplayPayload, stage_start) == 0x5934, "stage start snapshot offset");
_Static_assert(offsetof(ReplayPayload, pads) == 0x5CD8, "recorded controller state offset");
_Static_assert(offsetof(ReplayPayload, inputs) == 0x5D08, "recorded input stream offset");
_Static_assert(offsetof(ReplaySnapshot, p1_score) == 0x327c, "replay score offset");
_Static_assert(offsetof(ReplaySnapshot, p2_score_digits) == 0x3292, "replay score digit offset");
_Static_assert(offsetof(ReplayStageStart, players) == 0xc, "stage start player images");
_Static_assert(offsetof(ReplayStageStart, score_rows) == 0x1ec, "stage start score row offset");
_Static_assert(sizeof(ReplayStageStart) == 0x3a4, "stage start snapshot size");
_Static_assert(sizeof(ReplayPayload) == 0x202e8, "replay payload size");
_Static_assert(offsetof(ReplayCardFile, checksum) == 0x202e8, "card checksum offset");
_Static_assert(sizeof(ReplayCardFile) == 0x206ec, "replay card file size");
_Static_assert(sizeof(ReplayRecording) == 0x202F0, "recording storage size");
_Static_assert(sizeof(PlayerWeaponLevels) == 8, "shot and option level cursors");
_Static_assert(offsetof(ReplaySnapshot, weapon_levels) == 0x301C, "replay weapon level cursors");
_Static_assert(offsetof(ReplaySnapshot, ground_state) == 0x5512, "replay ground state offset");
_Static_assert(offsetof(ReplaySnapshot, p1_position_trail) == 0x3458, "replay position trail offset");
_Static_assert(offsetof(ReplaySnapshot, p1_afterimage_positions) == 0x302C, "replay trails follow weapon levels");
#endif

extern u16 g_p2_died_in_hyper;
extern u16 g_p1_died_in_hyper;
extern u16 g_players_stage_clear;
extern u16 g_players_hidden;
extern u16 g_player_shots_disabled;
extern u16 g_bomb_afterglow_timer;
extern u16 g_laser_bomb_sizzle2;
extern u16 g_laser_bomb_sizzle;
extern u16 g_p2_laser_stop_y;
extern u16 g_p1_laser_stop_y;
extern u16 g_p2_y_delta;
extern u16 g_p1_y_delta;
extern u16 g_player_laser_count;
extern u16 g_player_shot_count;
extern u16 g_laser_bomb_hit_flag;
extern u16 g_laser_bomb_pushback;
extern s32 g_laser_bomb_hit_entity;
extern u16 g_laser_bomb_hit_position;
extern u16 g_hyper_bullet_speed;
extern u16 g_p2_laser_bomb_active;
extern u16 g_p1_laser_bomb_active;
extern u16 g_p2_loop2_extend_ok;
extern u16 g_p1_loop2_extend_ok;
extern u16 g_p2_stage_bomb_used;
extern u16 g_p1_stage_bomb_used;
extern u16 g_p2_bombs_used;
extern u16 g_p1_bombs_used;
extern u16 g_p2_stage_misses;
extern u16 g_p1_stage_misses;
extern u16 g_p2_death_count;
extern u16 g_p1_death_count;
extern u16 g_p2_continued;
extern u16 g_p1_continued;
extern u16 g_p2_past_first_ship;
extern u16 g_p1_past_first_ship;
extern u16 g_p2_missed;
extern u16 g_p1_missed;
extern u16 g_p2_hyper_ready_anim_delay;
extern u16 g_p1_hyper_ready_anim_delay;
extern s32 g_p2_hyper_ready_sprite;
extern s32 g_p1_hyper_ready_sprite;
extern u16 g_p2_maximum_anim_delay_reset;
extern u16 g_p2_maximum_anim_delay;
extern u16 g_p1_maximum_anim_delay_reset;
extern u16 g_p1_maximum_anim_delay;
extern u16 g_p2_maximum_level;
extern u16 g_p1_maximum_level;
extern u16 g_laser_bomb_impact_frame;
extern u8 g_p2_stage_start_timer;
extern u8 g_p1_stage_start_timer;
extern u8 g_setting_loop_count;
extern u8 g_setting_start_round;
extern u8 g_setting_ship_stock;
extern u8 g_setting_extend;
extern u8 g_setting_difficulty;
extern u16 g_frame_mod16;
extern u16 g_frame_mod8;
extern u16 g_frame_mod4;
extern u16 g_frame_mod3;
extern u16 g_frame_mod2;
extern u16 g_game_frame;
extern u16 g_p2_hyper_effect_delay;
extern u16 g_p1_hyper_effect_delay;
extern u16 g_p2_hyper_effect_flag;
extern u16 g_p1_hyper_effect_flag;
extern u16 g_p2_hyper_effect_frame;
extern u16 g_p1_hyper_effect_frame;
extern s32 g_p2_hyper_effect_sprite;
extern s32 g_p1_hyper_effect_sprite;
extern u16 g_score_task_active;
extern u16 g_score_panel_intro;
extern u16 g_hyper_debug_check;
extern u16 g_boss_double_speed;
extern u16 g_hyper_level_hit_scratch;
extern u16 g_hyper_hit_scratch;
extern u16 g_boss_hyper_wait;
extern u16 g_p2_hyper_items_pending;
extern u16 g_p1_hyper_items_pending;
extern u16 g_p2_hyper_items;
extern u16 g_p1_hyper_items;
extern u16 g_p2_hyper_in_effect;
extern u16 g_p1_hyper_in_effect;
extern u16 g_p2_hyper_level;
extern u16 g_p1_hyper_level;
extern u16 g_hyper_text_slide;
extern u16 g_p2_hyper_combo_decay;
extern u16 g_p1_hyper_combo_decay;
extern u16 g_p2_hyper_gauge;
extern u16 g_p1_hyper_gauge;
extern u16 g_p2_hyper_total;
extern u16 g_p1_hyper_total;
extern u16 g_p2_hyper_time;
extern u16 g_p1_hyper_time;
extern u16 g_p2_hyper_active;
extern u16 g_p1_hyper_active;
extern u16 g_p2_shot_hyper_timer;
extern u16 g_p1_shot_hyper_timer;
extern u16 g_p2_laser_hyper_timer;
extern u16 g_p1_laser_hyper_timer;
extern u16 g_p2_max_hits;
extern u16 g_p1_max_hits;
extern u16 g_boss_explosion_flash;
extern u16 g_boss_near_death;
extern u8 *g_boss_hp;
extern s32 g_boss_hp_unit;
extern u16 g_lives_display_move_x;
extern u16 g_lives_display_move_y;
extern u16 g_boss_hp_bar_move_count;
extern s8 g_boss_hp_bar_flags;
extern s32 g_boss_score;
extern s32 g_boss_hit_bonus;
extern u16 g_boss_hit_bonus_timer;
extern s16 g_boss_hit_palette;
extern u16 g_boss_hits;
extern u16 g_boss_hit_anim_count;
extern u16 g_boss_hit_decay_timer;
extern u16 g_p2_laser_hit_step;
extern u16 g_p2_laser_hit_timer;
extern u16 g_p2_hits_shown;
extern u16 g_p2_hits;
extern s32 g_p2_chain_points_shown2;
extern s32 g_p2_chain_points_shown;
extern s32 g_p2_chain_points;
extern u16 g_p2_hit10_anim_count;
extern u16 g_p2_hit10_color_timer;
extern s16 g_p2_hit10_display_timer;
extern u16 g_p2_combo_break_color_timer;
extern u16 g_p2_hit_display_timer;
extern s16 g_p2_chain_points_display_timer;
extern u16 g_p2_combo_timer;
extern s32 g_p2_chain_first_score_shown;
extern s32 g_p2_chain_first_score;
extern u16 g_p1_laser_hit_step;
extern u16 g_p1_laser_hit_timer;
extern u16 g_p1_hits_shown;
extern u16 g_p1_hits;
extern s32 g_p1_chain_points_shown2;
extern s32 g_p1_chain_points_shown;
extern s32 g_p1_chain_points;
extern u16 g_p1_hit10_anim_count;
extern u16 g_p1_hit10_color_timer;
extern s16 g_p1_hit10_display_timer;
extern u16 g_p1_combo_break_color_timer;
extern u16 g_p1_hit_display_timer;
extern s16 g_p1_chain_points_display_timer;
extern u16 g_p1_combo_timer;
extern s32 g_p1_chain_first_score_shown;
extern s32 g_p1_chain_first_score;
extern u16 g_score_player_flag;
extern u16 g_boss_hit_carry;
extern u16 g_max_combo_time;
extern u16 g_p2_combo_at_bomb;
extern u16 g_p1_combo_at_bomb;
extern s32 g_score_scratch;
extern u16 g_max_level_display_timer;
extern s32 g_maximum_text_anim_sprite;
extern u16 g_maximum_text_anim_frame;
extern u16 g_maximum_text_anim_delay;
extern s32 g_hyper_text_anim_sprite;
extern u16 g_hyper_text_anim_frame;
extern u16 g_hyper_text_anim_delay;
extern u8 g_p2_score_panel_flags;
extern u8 g_p1_score_panel_flags;
extern u16 g_score_check_billions;
extern s32 g_score_check_scratch;
extern s32 g_p2_score_pending;
extern s32 g_p1_score_pending;
extern u16 g_p2_extend_setting;
extern u16 g_p1_extend_setting;
extern s32 g_p2_extend_score;
extern s32 g_p1_extend_score;
extern u16 g_p2_score_billions_saved;
extern u16 g_p1_score_billions_saved;
extern u32 g_p2_score_saved;
extern u32 g_p1_score_saved;
extern u16 g_p2_score_digits;
extern u16 g_high_score_digits;
extern u16 g_p1_score_digits;
extern u16 g_high_score_billions;
extern u16 g_p2_score_billions;
extern u16 g_p1_score_billions;
extern s32 g_high_score;
extern u32 g_p2_score;
extern u32 g_p1_score;
extern u16 g_continue_pending_count;
extern u8 g_boss_present;
extern u16 g_enemy_signal_f;
extern u16 g_enemy_signal_e;
extern u16 g_enemy_signal_d;
extern u16 g_enemy_signal_c;
extern u16 g_enemy_signal_b;
extern u16 g_enemy_signal_a;
extern u16 g_enemy_signal_9;
extern u16 g_enemy_signal_8;
extern u16 g_enemy_signal_7;
extern u16 g_enemy_signal_6;
extern u16 g_enemy_signal_5;
extern u16 g_enemy_signal_4;
extern u16 g_enemy_signal_3;
extern u16 g_enemy_signal_2;
extern u16 g_enemy_signal_1;
extern u16 g_enemy_signal_0;
extern u16 g_scroll_line_step;
extern u16 g_scroll_line;
extern u16 g_scroll_line_offset;
extern u8 g_name_entry_player_pad;
extern u8 g_name_entry_player;
extern u16 g_damage_blink_counter;
extern s32 g_play_time;
extern u16 g_p2_lives;
extern u16 g_p1_lives;
extern u16 g_rank_1_16;
extern u16 g_rank_2_16;
extern u16 g_rank_3_16;
extern u16 g_rank_4_16;
extern u16 g_rank_5_16;
extern u16 g_rank_6_16;
extern u16 g_rank_7_16;
extern u16 g_rank_8_16;
extern u16 g_rank_9_16;
extern u16 g_rank_10_16;
extern u16 g_rank_11_16;
extern u16 g_rank_12_16;
extern u16 g_rank_13_16;
extern u16 g_rank_14_16;
extern u16 g_rank_15_16;
extern u16 g_rank;
extern u16 g_true_last_boss;
extern u16 g_game_completed;
extern u16 g_loop;
extern u16 g_stage_x4;
extern u16 g_stage_x2;
extern u16 g_stage;
extern u16 g_two_player_seen;
extern u16 g_two_player_state;
extern u16 g_two_player_game;
extern u16 g_p2_stage_stars_small;
extern u16 g_p2_stage_stars_large;
extern u16 g_p1_stage_stars_small;
extern u16 g_p1_stage_stars_large;
extern u16 g_bee_value_step;
extern u16 g_stage_bees_collected;
extern u16 g_bullet_count;
/* MWCC addresses these four streams independently in the retail copy loops. */
#ifdef DDPDOJ_PC
#define REPLAY_TRAIL(side, kind) g_player_afterimages.side##_##kind
#else
extern s32 g_p1_afterimage_positions[], g_p1_afterimage_sprites[];
extern s32 g_p2_afterimage_positions[], g_p2_afterimage_sprites[];
#define REPLAY_TRAIL(side, kind) g_##side##_afterimage_##kind
#endif
extern u8 g_p2_laser_segments[];
extern u8 g_p1_laser_segments[];
extern s32 g_p2_position_trail[];
extern s32 g_p1_position_trail[];
extern u8 g_player_slots[];
extern u8 g_pickups[];
#ifdef DDPDOJ_PC
/* The replay stores the original address of the HP field in an enemy slot. */
static const u32 replay_boss_hp_base = MAIN_OR_DEATH_LABEL(0x2be0c0u, 0x690c30u);

static bool replay_boss_hp_offset_valid(uintptr_t offset)
{
    return offset < sizeof(g_enemy_slots) && offset % sizeof(EnemyState) == offsetof(EnemyState, own);
}

static u32 replay_boss_hp_save(void)
{
    uintptr_t offset = (uintptr_t)g_boss_hp - (uintptr_t)&g_enemy_slots;
    return replay_boss_hp_offset_valid(offset) ? replay_boss_hp_base + (u32)offset : 0;
}

static u8 *replay_boss_hp_load(u32 address)
{
    u32 offset = address - replay_boss_hp_base;
    return replay_boss_hp_offset_valid(offset) ? (u8 *)&g_enemy_slots + offset : NULL;
}
#endif

#ifdef DDPDOJ_PC
static void capture_replay_snapshot(ReplaySnapshot *buf, bool update_menu) {
#else
void replay_snapshot_save(ReplaySnapshot *buf) {
#endif
    s32 i;
    s32 v;
    u8 *p = (u8 *)buf;

#ifdef DDPDOJ_PC
    if (update_menu)
#endif
    printf("replay size[%d]\n", 0x5534);
    for (i = 0; i < 0xC08; i++) {
        buf->pickups[i] = ACTIVE_PICKUPS[i];
    }
    buf->bullet_count = g_bullet_count;
    buf->stage_bees_collected = g_stage_bees_collected;
    buf->bee_value_step = g_bee_value_step;
    buf->p1_stage_stars_large = g_p1_stage_stars_large;
    buf->p1_stage_stars_small = g_p1_stage_stars_small;
    buf->p2_stage_stars_large = g_p2_stage_stars_large;
    buf->p2_stage_stars_small = g_p2_stage_stars_small;
    for (i = 0; i < 98; i++) {
        buf->p1_ship.bytes[i] = g_player1.bytes[i];
        buf->p2_ship.bytes[i] = g_player2.bytes[i];
    }
    for (i = 0; i < 100; i++) {
        buf->p1_options.bytes[i] = g_p1_options.active.bytes[i];
        buf->p2_options.bytes[i] = g_p2_options.active.bytes[i];
    }
    for (i = 0; i < 0xD80; i++) {
        buf->player_shots.bytes[i] = g_player_shots.bytes[i];
    }
    for (i = 0; i < 0x600; i++) {
        buf->p1_lasers.bytes[i] = g_p1_laser_entities.bytes[i];
        buf->p2_lasers.bytes[i] = g_p2_laser_entities.bytes[i];
    }
    for (i = 0; i < 0x20; i++) {
        buf->p1_laser_segments[i] = g_p1_laser_segments[i];
        buf->p2_laser_segments[i] = g_p2_laser_segments[i];
    }
    for (i = 0; i < 0x20; i++) {
        buf->p1_laser_impact.bytes[i] = g_p1_laser_impact.bytes[i];
        buf->p2_laser_impact.bytes[i] = g_p2_laser_impact.bytes[i];
    }
    for (i = 0; i < 0x870; i++) {
        buf->bombs.bytes[i] = g_bomb_entities.bytes[i];
    }
    buf->laser_bomb_impact_frame = g_laser_bomb_impact_frame;
    buf->weapon_levels[0].shot.replay_word = g_p1_weapon_levels[0].shot.replay_word;
    buf->weapon_levels[1].shot.replay_word = g_p2_weapon_levels[0].shot.replay_word;
    buf->weapon_levels[0].option.replay_word = g_p1_weapon_levels[0].option.replay_word;
    buf->weapon_levels[1].option.replay_word = g_p2_weapon_levels[0].option.replay_word;
    for (i = 0; i < 16; i++) {
        buf->p1_afterimage_positions[i] = REPLAY_TRAIL(p1, positions)[i];
        buf->p2_afterimage_positions[i] = REPLAY_TRAIL(p2, positions)[i];
        buf->p1_afterimage_sprites[i] = REPLAY_TRAIL(p1, sprites)[i];
        buf->p2_afterimage_sprites[i] = REPLAY_TRAIL(p2, sprites)[i];
    }
    buf->p1_maximum = g_player_afterimages.p1_maximum;
    buf->p2_maximum = g_player_afterimages.p2_maximum;
    buf->p1_maximum_level = g_p1_maximum_level;
    buf->p2_maximum_level = g_p2_maximum_level;
    buf->p1_maximum_anim_delay = g_p1_maximum_anim_delay;
    buf->p1_maximum_anim_delay_reset = g_p1_maximum_anim_delay_reset;
    buf->p2_maximum_anim_delay = g_p2_maximum_anim_delay;
    buf->p2_maximum_anim_delay_reset = g_p2_maximum_anim_delay_reset;
    buf->p1_hyper_ready_sprite = g_p1_hyper_ready_sprite;
    buf->p2_hyper_ready_sprite = g_p2_hyper_ready_sprite;
    buf->p1_hyper_ready_anim_delay = g_p1_hyper_ready_anim_delay;
    buf->p2_hyper_ready_anim_delay = g_p2_hyper_ready_anim_delay;
    buf->p1_missed = g_p1_missed;
    buf->p2_missed = g_p2_missed;
    buf->p1_past_first_ship = g_p1_past_first_ship;
    buf->p2_past_first_ship = g_p2_past_first_ship;
    buf->p1_continued = g_p1_continued;
    buf->p2_continued = g_p2_continued;
    buf->p1_death_count = g_p1_death_count;
    buf->p2_death_count = g_p2_death_count;
    buf->p1_stage_misses = g_p1_stage_misses;
    buf->p2_stage_misses = g_p2_stage_misses;
    buf->p1_bombs_used = g_p1_bombs_used;
    buf->p2_bombs_used = g_p2_bombs_used;
    buf->p1_stage_bomb_used = g_p1_stage_bomb_used;
    buf->p2_stage_bomb_used = g_p2_stage_bomb_used;
    buf->p1_loop2_extend_ok = g_p1_loop2_extend_ok;
    buf->p2_loop2_extend_ok = g_p2_loop2_extend_ok;
    buf->p1_laser_bomb_active = g_p1_laser_bomb_active;
    buf->p2_laser_bomb_active = g_p2_laser_bomb_active;
    buf->hyper_bullet_speed = g_hyper_bullet_speed;
    buf->laser_bomb_hit_position = g_laser_bomb_hit_position;
    buf->laser_bomb_hit_entity = g_laser_bomb_hit_entity;
    buf->laser_bomb_pushback = g_laser_bomb_pushback;
    buf->laser_bomb_hit_flag = g_laser_bomb_hit_flag;
    buf->player_shot_count = g_player_shot_count;
    buf->player_laser_count = g_player_laser_count;
    buf->p1_y_delta = g_p1_y_delta;
    buf->p2_y_delta = g_p2_y_delta;
    buf->p1_laser_stop_y = g_p1_laser_stop_y;
    buf->p2_laser_stop_y = g_p2_laser_stop_y;
    buf->laser_bomb_sizzle = g_laser_bomb_sizzle;
    buf->laser_bomb_sizzle2 = g_laser_bomb_sizzle2;
    buf->bomb_afterglow_timer = g_bomb_afterglow_timer;
    buf->player_shots_disabled = g_player_shots_disabled;
    buf->players_hidden = g_players_hidden;
    buf->players_stage_clear = g_players_stage_clear;
    buf->p1_died_in_hyper = g_p1_died_in_hyper;
    buf->p2_died_in_hyper = g_p2_died_in_hyper;
    buf->two_player_game = g_two_player_game;
    buf->two_player_state = g_two_player_state;
    buf->two_player_seen = g_two_player_seen;
    buf->stage = g_stage;
    buf->stage_x2 = g_stage_x2;
    buf->stage_x4 = g_stage_x4;
    buf->loop = g_loop;
    buf->game_completed = g_game_completed;
    buf->true_last_boss = g_true_last_boss;
    buf->rank = g_rank;
    buf->rank_15_16 = g_rank_15_16;
    buf->rank_14_16 = g_rank_14_16;
    buf->rank_13_16 = g_rank_13_16;
    buf->rank_12_16 = g_rank_12_16;
    buf->rank_11_16 = g_rank_11_16;
    buf->rank_10_16 = g_rank_10_16;
    buf->rank_9_16 = g_rank_9_16;
    buf->rank_8_16 = g_rank_8_16;
    buf->rank_7_16 = g_rank_7_16;
    buf->rank_6_16 = g_rank_6_16;
    buf->rank_5_16 = g_rank_5_16;
    buf->rank_4_16 = g_rank_4_16;
    buf->rank_3_16 = g_rank_3_16;
    buf->rank_2_16 = g_rank_2_16;
    buf->rank_1_16 = g_rank_1_16;
    buf->p1_lives = g_p1_lives;
    buf->p2_lives = g_p2_lives;
    buf->play_time = g_play_time;
    buf->damage_blink_counter = g_damage_blink_counter;
    buf->name_entry_player = g_name_entry_player;
    buf->name_entry_player_pad = g_name_entry_player_pad;
    buf->scroll_line = g_scroll_line;
    buf->scroll_line_step = g_scroll_line_step;
    buf->scroll_line_offset = g_scroll_line_offset;
    buf->enemy_signal_0 = g_enemy_signal_0;
    buf->enemy_signal_1 = g_enemy_signal_1;
    buf->enemy_signal_2 = g_enemy_signal_2;
    buf->enemy_signal_3 = g_enemy_signal_3;
    buf->enemy_signal_4 = g_enemy_signal_4;
    buf->enemy_signal_5 = g_enemy_signal_5;
    buf->enemy_signal_6 = g_enemy_signal_6;
    buf->enemy_signal_7 = g_enemy_signal_7;
    buf->enemy_signal_8 = g_enemy_signal_8;
    buf->enemy_signal_9 = g_enemy_signal_9;
    buf->enemy_signal_a = g_enemy_signal_a;
    buf->enemy_signal_b = g_enemy_signal_b;
    buf->enemy_signal_c = g_enemy_signal_c;
    buf->enemy_signal_d = g_enemy_signal_d;
    buf->enemy_signal_e = g_enemy_signal_e;
    buf->enemy_signal_f = g_enemy_signal_f;
    buf->boss_present = (*(u16 *)&g_boss_present);
    for (i = 0; i < 0x48; i++) {
        buf->player_slots[i] = g_player_slots[i];
    }
    buf->continue_pending_count = g_continue_pending_count;
    buf->p1_score = (s32)g_p1_score;
    buf->p2_score = (s32)g_p2_score;
    buf->high_score = g_high_score;
    buf->p1_score_billions = g_p1_score_billions;
    buf->p2_score_billions = g_p2_score_billions;
    buf->high_score_billions = g_high_score_billions;
    buf->p1_score_digits = g_p1_score_digits;
    buf->high_score_digits = g_high_score_digits;
    buf->p2_score_digits = g_p2_score_digits;
    buf->p1_score_saved = (s32)g_p1_score_saved;
    buf->p2_score_saved = (s32)g_p2_score_saved;
    buf->p1_score_billions_saved = g_p1_score_billions_saved;
    buf->p2_score_billions_saved = g_p2_score_billions_saved;
    buf->p1_extend_score = g_p1_extend_score;
    buf->p2_extend_score = g_p2_extend_score;
    buf->p1_extend_setting = g_p1_extend_setting;
    buf->p2_extend_setting = g_p2_extend_setting;
    buf->p1_score_pending = g_p1_score_pending;
    buf->p2_score_pending = g_p2_score_pending;
    for (i = 0; i < 90; i++) {
        buf->score_rows[0].bytes[i] = g_score_display.rows.bytes.p1[i];
    }
    for (i = 0; i < 90; i++) {
        buf->score_rows[1].bytes[i] = g_score_display.rows.bytes.p2[i];
    }
    for (i = 0; i < 10; i++) {
        buf->p1_extra_score[i] = g_extra_score_cells.pair.bytes.p1[i];
    }
    for (i = 0; i < 10; i++) {
        buf->p2_extra_score[i] = g_extra_score_cells.pair.bytes.p2[i];
    }
    *(s32 *)(p + 0x337C) = g_score_check_scratch;
    *(u16 *)(p + 0x3380) = g_score_check_billions;
    p[0x3382] = g_p1_score_panel_flags;
    p[0x3383] = g_p2_score_panel_flags;
    *(u16 *)(p + 0x3384) = g_hyper_text_anim_delay;
    *(u16 *)(p + 0x3386) = g_hyper_text_anim_frame;
    *(s32 *)(p + 0x3388) = g_hyper_text_anim_sprite;
    *(u16 *)(p + 0x338C) = g_maximum_text_anim_delay;
    *(u16 *)(p + 0x338E) = g_maximum_text_anim_frame;
    *(s32 *)(p + 0x3390) = g_maximum_text_anim_sprite;
    *(u16 *)(p + 0x3394) = g_max_level_display_timer;
    *(s32 *)(p + 0x3398) = g_score_scratch;
    *(u16 *)(p + 0x339C) = g_p1_combo_at_bomb;
    *(u16 *)(p + 0x339E) = g_p2_combo_at_bomb;
    *(u16 *)(p + 0x33A0) = g_max_combo_time;
    *(u16 *)(p + 0x33A2) = g_boss_hit_carry;
    *(u16 *)(p + 0x33A4) = g_score_player_flag;
    *(s32 *)(p + 0x33A8) = g_p1_chain_first_score;
    *(s32 *)(p + 0x33AC) = g_p1_chain_first_score_shown;
    *(u16 *)(p + 0x33B0) = g_p1_combo_timer;
    *(u16 *)(p + 0x33B2) = (*(u16 *)&g_p1_chain_points_display_timer);
    *(u16 *)(p + 0x33B4) = g_p1_hit_display_timer;
    *(u16 *)(p + 0x33B6) = g_p1_combo_break_color_timer;
    *(u16 *)(p + 0x33B8) = (*(u16 *)&g_p1_hit10_display_timer);
    *(u16 *)(p + 0x33BA) = g_p1_hit10_color_timer;
    *(u16 *)(p + 0x33BC) = g_p1_hit10_anim_count;
    *(s32 *)(p + 0x33C0) = g_p1_chain_points;
    *(s32 *)(p + 0x33C4) = g_p1_chain_points_shown;
    *(s32 *)(p + 0x33C8) = g_p1_chain_points_shown2;
    *(u16 *)(p + 0x33CC) = g_p1_hits;
    *(u16 *)(p + 0x33CE) = g_p1_hits_shown;
    *(u16 *)(p + 0x33D0) = g_p1_laser_hit_timer;
    *(u16 *)(p + 0x33D2) = g_p1_laser_hit_step;
    *(s32 *)(p + 0x33D4) = g_p2_chain_first_score;
    *(s32 *)(p + 0x33D8) = g_p2_chain_first_score_shown;
    *(u16 *)(p + 0x33DC) = g_p2_combo_timer;
    *(u16 *)(p + 0x33DE) = (*(u16 *)&g_p2_chain_points_display_timer);
    *(u16 *)(p + 0x33E0) = g_p2_hit_display_timer;
    *(u16 *)(p + 0x33E2) = g_p2_combo_break_color_timer;
    *(u16 *)(p + 0x33E4) = (*(u16 *)&g_p2_hit10_display_timer);
    *(u16 *)(p + 0x33E6) = g_p2_hit10_color_timer;
    *(u16 *)(p + 0x33E8) = g_p2_hit10_anim_count;
    *(s32 *)(p + 0x33EC) = g_p2_chain_points;
    *(s32 *)(p + 0x33F0) = g_p2_chain_points_shown;
    *(s32 *)(p + 0x33F4) = g_p2_chain_points_shown2;
    *(u16 *)(p + 0x33F8) = g_p2_hits;
    *(u16 *)(p + 0x33FA) = g_p2_hits_shown;
    *(u16 *)(p + 0x33FC) = g_p2_laser_hit_timer;
    *(u16 *)(p + 0x33FE) = g_p2_laser_hit_step;
    *(u16 *)(p + 0x3400) = g_boss_hit_decay_timer;
    *(u16 *)(p + 0x3402) = g_boss_hit_anim_count;
    *(u16 *)(p + 0x3404) = g_boss_hits;
    *(u16 *)(p + 0x3406) = (*(u16 *)&g_boss_hit_palette);
    *(u16 *)(p + 0x3408) = g_boss_hit_bonus_timer;
    *(s32 *)(p + 0x340C) = g_boss_hit_bonus;
    *(s32 *)(p + 0x3410) = g_boss_score;
    *(u16 *)(p + 0x3414) = (*(u16 *)&g_boss_hp_bar_flags);
    *(u16 *)(p + 0x3416) = g_boss_hp_bar_move_count;
    *(u16 *)(p + 0x3418) = g_lives_display_move_y;
    *(u16 *)(p + 0x341A) = g_lives_display_move_x;
    *(s32 *)(p + 0x341C) = g_boss_hp_unit;
#ifdef DDPDOJ_PC
    *(u32 *)(p + 0x3420) = replay_boss_hp_save();
#else
    *(s32 *)(p + 0x3420) = (*(s32 *)&g_boss_hp);
#endif
    *(u16 *)(p + 0x3424) = g_boss_near_death;
    *(u16 *)(p + 0x3426) = g_boss_explosion_flash;
    *(u16 *)(p + 0x3428) = g_p1_max_hits;
    *(u16 *)(p + 0x342A) = g_p2_max_hits;
    *(u16 *)(p + 0x342C) = g_p1_laser_hyper_timer;
    *(u16 *)(p + 0x342E) = g_p2_laser_hyper_timer;
    *(u16 *)(p + 0x3430) = g_p1_shot_hyper_timer;
    *(u16 *)(p + 0x3432) = g_p2_shot_hyper_timer;
    *(u16 *)(p + 0x3434) = g_p1_hyper_active;
    *(u16 *)(p + 0x3436) = g_p2_hyper_active;
    *(u16 *)(p + 0x3438) = g_p1_hyper_time;
    *(u16 *)(p + 0x343A) = g_p2_hyper_time;
    *(u16 *)(p + 0x343C) = g_p1_hyper_total;
    *(u16 *)(p + 0x343E) = g_p2_hyper_total;
    *(u16 *)(p + 0x3440) = g_p1_hyper_gauge;
    *(u16 *)(p + 0x3442) = g_p2_hyper_gauge;
    *(u16 *)(p + 0x3444) = g_p1_hyper_combo_decay;
    *(u16 *)(p + 0x3446) = g_p2_hyper_combo_decay;
    *(u16 *)(p + 0x3448) = g_hyper_text_slide;
    *(u16 *)(p + 0x344A) = g_p1_hyper_level;
    *(u16 *)(p + 0x344C) = g_p2_hyper_level;
    *(u16 *)(p + 0x344E) = g_p1_hyper_in_effect;
    *(u16 *)(p + 0x3450) = g_p2_hyper_in_effect;
    *(u16 *)(p + 0x3452) = g_p1_hyper_items;
    *(u16 *)(p + 0x3454) = g_p2_hyper_items;
    for (i = 0; i < 16; i++) {
        buf->p1_position_trail[i] = g_p1_position_trail[i];
    }
    for (i = 0; i < 16; i++) {
        buf->p2_position_trail[i] = g_p2_position_trail[i];
    }
    buf->p1_hyper_items_pending = g_p1_hyper_items_pending;
    buf->p2_hyper_items_pending = g_p2_hyper_items_pending;
    buf->boss_hyper_wait = g_boss_hyper_wait;
    buf->hyper_hit_scratch = g_hyper_hit_scratch;
    buf->hyper_level_hit_scratch = g_hyper_level_hit_scratch;
    buf->boss_double_speed = g_boss_double_speed;
    buf->hyper_debug_check = g_hyper_debug_check;
    buf->score_panel_intro = g_score_panel_intro;
    buf->score_task_active = g_score_task_active;
    buf->p1_hyper_effect_sprite = g_p1_hyper_effect_sprite;
    buf->p2_hyper_effect_sprite = g_p2_hyper_effect_sprite;
    buf->p1_hyper_effect_frame = g_p1_hyper_effect_frame;
    buf->p2_hyper_effect_frame = g_p2_hyper_effect_frame;
    buf->p1_hyper_effect_flag = g_p1_hyper_effect_flag;
    buf->p2_hyper_effect_flag = g_p2_hyper_effect_flag;
    buf->p1_hyper_effect_delay = g_p1_hyper_effect_delay;
    buf->p2_hyper_effect_delay = g_p2_hyper_effect_delay;
    buf->difficulty = g_setting_difficulty;
    buf->extend = g_setting_extend;
    buf->ship_stock = g_setting_ship_stock;
    buf->loop_count = g_setting_loop_count;
    buf->start_round = g_setting_start_round;
    buf->game_frame = g_game_frame;
    buf->frame_mod2 = g_frame_mod2;
    buf->frame_mod3 = g_frame_mod3;
    buf->frame_mod4 = g_frame_mod4;
    buf->frame_mod8 = g_frame_mod8;
    buf->frame_mod16 = g_frame_mod16;
    *(ReplayGroundState *)(p + 0x5512) = *(ReplayGroundState *)&g_ground_state;
    for (i = 0; i < 0x2000; i++) {
        buf->text_layer[i] = ((s8 *)g_text_layer.bytes)[i];
    }
    buf->p1_stage_start_timer = g_p1_stage_start_timer;
    buf->p2_stage_start_timer = g_p2_stage_start_timer;
#ifdef DDPDOJ_PC
    if (!update_menu) return;
#endif
    g_recorded_replay.payload.header.format_version = MAIN_OR_DEATH_LABEL(0xCB, 0x6E);
    g_recorded_replay.payload.header.difficulty = g_setting_difficulty;
    g_recorded_replay.payload.header.extend = g_setting_extend;
    if (PLAYER(g_player1.bytes)->flags.sh < 0) {
        g_recorded_replay.payload.header.ship_stock = g_p1_lives;
    } else {
        g_recorded_replay.payload.header.ship_stock = g_p2_lives;
    }
    g_recorded_replay.payload.header.start = 0;
    g_recorded_replay.payload.header.custom_rank = 1;
    g_recorded_replay.payload.header.death = 0;
#ifdef DEATH_LABEL
    g_recorded_replay.payload.header.dropped_powerups = 0;
#endif
    g_recorded_replay.payload.header.rank = g_rank;
    if (PLAYER(g_player1.bytes)->flags.sh < 0) {
#ifndef DEATH_LABEL
        g_recorded_replay.payload.header.dropped_powerups = g_p1_death_count;
        if (g_recorded_replay.payload.header.dropped_powerups > 8) {
            g_recorded_replay.payload.header.dropped_powerups = 8;
        }
#endif
        v = PLAYER(g_player1.bytes)->shot_power.h;
        if (v != 0) {
            v /= 2;
        }
        g_recorded_replay.payload.header.shot_level = v;
        v = PLAYER(g_player1.bytes)->laser_power.h;
        if (v != 0) {
            v /= 2;
        }
        g_recorded_replay.payload.header.laser_level = v;
        g_recorded_replay.payload.header.hyper_uses = g_p1_hyper_total;
        if (g_p1_hyper_gauge != 0) {
            v = (u16)g_p1_hyper_gauge * 100 / 2400;
        } else {
            v = MAIN_OR_DEATH_LABEL(0, 1);
        }
        v += g_p1_hyper_items_pending * 100;
        g_recorded_replay.payload.header.hyper_gauge = v;
        if (g_p1_hyper_time != 0) {
            v = (u16)g_p1_hyper_time * 100 / 2400;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.hyper_time_percent = v;
        if (g_p1_hyper_in_effect != 0) {
            g_recorded_replay.payload.header.hyper_active = 1;
            g_recorded_replay.payload.header.hyper_stock = g_p1_hyper_level;
        } else {
            g_recorded_replay.payload.header.hyper_active = 0;
            g_recorded_replay.payload.header.hyper_time_percent = 0;
            g_recorded_replay.payload.header.hyper_stock = g_p1_hyper_items;
        }
        g_recorded_replay.payload.header.max_bomb = PLAYER(g_player1.bytes)->bombs.b.capacity;
        if (g_recorded_replay.payload.header.max_bomb != 0) {
            g_recorded_replay.payload.header.max_bomb -= 1;
        }
        g_recorded_replay.payload.header.stock_bomb = PLAYER(g_player1.bytes)->bombs.b.count;
#ifdef DEATH_LABEL
        if (PLAYER(g_player1.bytes)->flags.b[0] & 2) {
            g_recorded_replay.payload.header.stock_bomb = 7;
        }
#else
        if ((PLAYER(g_player1.bytes)->flags.b[0] & 2) && !(PLAYER(g_player1.bytes)->flags.b[1] & 0x40) && g_player_afterimages.p1_maximum.value != 0) {
            g_recorded_replay.payload.header.stock_bomb = 7;
        }
        if (PLAYER(g_player1.bytes)->flags.b[0] & 2) {
            printf("------1  on-\n");
        } else {
            printf("------1  off-\n");
        }
        if (PLAYER(g_player1.bytes)->flags.b[1] & 0x40) {
            printf("------6  on-\n");
        } else {
            printf("------6  off-\n");
        }
        printf("------[%d]\n", g_player_afterimages.p1_maximum.value);
#endif
        if (g_player_afterimages.p1_maximum.count != 0) {
            v = (u16)g_player_afterimages.p1_maximum.count - 1;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.maximum_multiplier = v;
        if (g_p1_maximum_level != 0) {
            v = (u16)g_p1_maximum_level / 4;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.maximum_level = v;
    } else {
#ifndef DEATH_LABEL
        g_recorded_replay.payload.header.dropped_powerups = g_p2_death_count;
        if (g_recorded_replay.payload.header.dropped_powerups > 8) {
            g_recorded_replay.payload.header.dropped_powerups = 8;
        }
#endif
        v = PLAYER(g_player2.bytes)->shot_power.h;
        if (v != 0) {
            v /= 2;
        }
        g_recorded_replay.payload.header.shot_level = v;
        v = PLAYER(g_player2.bytes)->laser_power.h;
        if (v != 0) {
            v /= 2;
        }
        g_recorded_replay.payload.header.laser_level = v;
        g_recorded_replay.payload.header.hyper_uses = g_p2_hyper_total;
        if (g_p2_hyper_gauge != 0) {
            v = (u16)g_p2_hyper_gauge * 100 / 2400;
        } else {
            v = MAIN_OR_DEATH_LABEL(0, 1);
        }
        v += g_p2_hyper_items_pending * 100;
        g_recorded_replay.payload.header.hyper_gauge = v;
        if (g_p2_hyper_time != 0) {
            v = (u16)g_p2_hyper_time * 100 / 2400;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.hyper_time_percent = v;
        if (g_p2_hyper_in_effect != 0) {
            g_recorded_replay.payload.header.hyper_active = 1;
            g_recorded_replay.payload.header.hyper_stock = g_p2_hyper_level;
        } else {
            g_recorded_replay.payload.header.hyper_active = 0;
            g_recorded_replay.payload.header.hyper_time_percent = 0;
            g_recorded_replay.payload.header.hyper_stock = g_p2_hyper_items;
        }
        g_recorded_replay.payload.header.max_bomb = PLAYER(g_player2.bytes)->bombs.b.capacity;
        if (g_recorded_replay.payload.header.max_bomb != 0) {
            g_recorded_replay.payload.header.max_bomb -= 1;
        }
        g_recorded_replay.payload.header.stock_bomb = PLAYER(g_player2.bytes)->bombs.b.count;
#ifdef DEATH_LABEL
        if (PLAYER(g_player2.bytes)->flags.b[0] & 2) {
            g_recorded_replay.payload.header.stock_bomb = 7;
        }
#else
        if ((PLAYER(g_player2.bytes)->flags.b[0] & 2) && !(PLAYER(g_player2.bytes)->flags.b[1] & 0x40) && g_player_afterimages.p2_maximum.value != 0) {
            g_recorded_replay.payload.header.stock_bomb = 7;
        }
        if (PLAYER(g_player2.bytes)->flags.b[0] & 2) {
            printf("------1  on-\n");
        } else {
            printf("------1  off-\n");
        }
        if (PLAYER(g_player2.bytes)->flags.b[1] & 0x40) {
            printf("------6  on-\n");
        } else {
            printf("------6  off-\n");
        }
        printf("------[%d]\n", g_player_afterimages.p2_maximum.value);
#endif
        if (g_player_afterimages.p2_maximum.count != 0) {
            v = (u16)g_player_afterimages.p2_maximum.count - 1;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.maximum_multiplier = v;
        if (g_p2_maximum_level != 0) {
            v = (u16)g_p2_maximum_level / 4;
        } else {
            v = 0;
        }
        g_recorded_replay.payload.header.maximum_level = v;
    }
}

void replay_snapshot_load(u8 *p) {
    s32 i;

    for (i = 0; i < 0xC08; i++) {
        ACTIVE_PICKUPS[i] = p[0x0 + i];
    }
    g_bullet_count = ((ReplaySnapshot *)p)->bullet_count;
    g_stage_bees_collected = ((ReplaySnapshot *)p)->stage_bees_collected;
    g_bee_value_step = ((ReplaySnapshot *)p)->bee_value_step;
    g_p1_stage_stars_large = ((ReplaySnapshot *)p)->p1_stage_stars_large;
    g_p1_stage_stars_small = ((ReplaySnapshot *)p)->p1_stage_stars_small;
    g_p2_stage_stars_large = ((ReplaySnapshot *)p)->p2_stage_stars_large;
    g_p2_stage_stars_small = ((ReplaySnapshot *)p)->p2_stage_stars_small;
    for (i = 0; i < 98; i++) {
        g_player1.bytes[i] = ((ReplaySnapshot *)p)->p1_ship.bytes[i];
        g_player2.bytes[i] = ((ReplaySnapshot *)p)->p2_ship.bytes[i];
    }
    for (i = 0; i < 100; i++) {
        g_p1_options.active.bytes[i] = ((ReplaySnapshot *)p)->p1_options.bytes[i];
        g_p2_options.active.bytes[i] = ((ReplaySnapshot *)p)->p2_options.bytes[i];
    }
    for (i = 0; i < 0xD80; i++) {
        g_player_shots.bytes[i] = ((ReplaySnapshot *)p)->player_shots.bytes[i];
    }
    for (i = 0; i < 0x600; i++) {
        g_p1_laser_entities.bytes[i] = ((ReplaySnapshot *)p)->p1_lasers.bytes[i];
        g_p2_laser_entities.bytes[i] = ((ReplaySnapshot *)p)->p2_lasers.bytes[i];
    }
    for (i = 0; i < 0x20; i++) {
        g_p1_laser_segments[i] = p[0x2722 + i];
        g_p2_laser_segments[i] = p[0x2742 + i];
    }
    for (i = 0; i < 0x20; i++) {
        g_p1_laser_impact.bytes[i] = ((ReplaySnapshot *)p)->p1_laser_impact.bytes[i];
        g_p2_laser_impact.bytes[i] = ((ReplaySnapshot *)p)->p2_laser_impact.bytes[i];
    }
    for (i = 0; i < 0x870; i++) {
        g_bomb_entities.bytes[i] = ((ReplaySnapshot *)p)->bombs.bytes[i];
    }
    g_laser_bomb_impact_frame = ((ReplaySnapshot *)p)->laser_bomb_impact_frame;
    for (i = 0; i < 16; i++) {
        REPLAY_TRAIL(p1, positions)[i] = ((ReplaySnapshot *)p)->p1_afterimage_positions[i];
        REPLAY_TRAIL(p2, positions)[i] = ((ReplaySnapshot *)p)->p2_afterimage_positions[i];
        REPLAY_TRAIL(p1, sprites)[i] = ((ReplaySnapshot *)p)->p1_afterimage_sprites[i];
        REPLAY_TRAIL(p2, sprites)[i] = ((ReplaySnapshot *)p)->p2_afterimage_sprites[i];
    }
    g_p1_weapon_levels[0].shot.replay_word = ((ReplaySnapshot *)p)->weapon_levels[0].shot.replay_word;
    g_p2_weapon_levels[0].shot.replay_word = ((ReplaySnapshot *)p)->weapon_levels[1].shot.replay_word;
    g_p1_weapon_levels[0].option.replay_word = ((ReplaySnapshot *)p)->weapon_levels[0].option.replay_word;
    g_p2_weapon_levels[0].option.replay_word = ((ReplaySnapshot *)p)->weapon_levels[1].option.replay_word;
    g_player_afterimages.p1_maximum = ((ReplaySnapshot *)p)->p1_maximum;
    g_player_afterimages.p2_maximum = ((ReplaySnapshot *)p)->p2_maximum;
    g_p1_maximum_level = ((ReplaySnapshot *)p)->p1_maximum_level;
    g_p2_maximum_level = ((ReplaySnapshot *)p)->p2_maximum_level;
    g_p1_maximum_anim_delay = ((ReplaySnapshot *)p)->p1_maximum_anim_delay;
    g_p1_maximum_anim_delay_reset = ((ReplaySnapshot *)p)->p1_maximum_anim_delay_reset;
    g_p2_maximum_anim_delay = ((ReplaySnapshot *)p)->p2_maximum_anim_delay;
    g_p2_maximum_anim_delay_reset = ((ReplaySnapshot *)p)->p2_maximum_anim_delay_reset;
    g_p1_hyper_ready_sprite = ((ReplaySnapshot *)p)->p1_hyper_ready_sprite;
    g_p2_hyper_ready_sprite = ((ReplaySnapshot *)p)->p2_hyper_ready_sprite;
    g_p1_hyper_ready_anim_delay = ((ReplaySnapshot *)p)->p1_hyper_ready_anim_delay;
    g_p2_hyper_ready_anim_delay = ((ReplaySnapshot *)p)->p2_hyper_ready_anim_delay;
    g_p1_missed = ((ReplaySnapshot *)p)->p1_missed;
    g_p2_missed = ((ReplaySnapshot *)p)->p2_missed;
    g_p1_past_first_ship = ((ReplaySnapshot *)p)->p1_past_first_ship;
    g_p2_past_first_ship = ((ReplaySnapshot *)p)->p2_past_first_ship;
    g_p1_continued = ((ReplaySnapshot *)p)->p1_continued;
    g_p2_continued = ((ReplaySnapshot *)p)->p2_continued;
    g_p1_death_count = ((ReplaySnapshot *)p)->p1_death_count;
    g_p2_death_count = ((ReplaySnapshot *)p)->p2_death_count;
    g_p1_stage_misses = ((ReplaySnapshot *)p)->p1_stage_misses;
    g_p2_stage_misses = ((ReplaySnapshot *)p)->p2_stage_misses;
    g_p1_bombs_used = ((ReplaySnapshot *)p)->p1_bombs_used;
    g_p2_bombs_used = ((ReplaySnapshot *)p)->p2_bombs_used;
    g_p1_stage_bomb_used = ((ReplaySnapshot *)p)->p1_stage_bomb_used;
    g_p2_stage_bomb_used = ((ReplaySnapshot *)p)->p2_stage_bomb_used;
    g_p1_loop2_extend_ok = ((ReplaySnapshot *)p)->p1_loop2_extend_ok;
    g_p2_loop2_extend_ok = ((ReplaySnapshot *)p)->p2_loop2_extend_ok;
    g_p1_laser_bomb_active = ((ReplaySnapshot *)p)->p1_laser_bomb_active;
    g_p2_laser_bomb_active = ((ReplaySnapshot *)p)->p2_laser_bomb_active;
    g_hyper_bullet_speed = ((ReplaySnapshot *)p)->hyper_bullet_speed;
    g_laser_bomb_hit_position = ((ReplaySnapshot *)p)->laser_bomb_hit_position;
    g_laser_bomb_hit_entity = ((ReplaySnapshot *)p)->laser_bomb_hit_entity;
    g_laser_bomb_pushback = ((ReplaySnapshot *)p)->laser_bomb_pushback;
    g_laser_bomb_hit_flag = ((ReplaySnapshot *)p)->laser_bomb_hit_flag;
    g_player_shot_count = ((ReplaySnapshot *)p)->player_shot_count;
    g_player_laser_count = ((ReplaySnapshot *)p)->player_laser_count;
    g_p1_y_delta = ((ReplaySnapshot *)p)->p1_y_delta;
    g_p2_y_delta = ((ReplaySnapshot *)p)->p2_y_delta;
    g_p1_laser_stop_y = ((ReplaySnapshot *)p)->p1_laser_stop_y;
    g_p2_laser_stop_y = ((ReplaySnapshot *)p)->p2_laser_stop_y;
    g_laser_bomb_sizzle = ((ReplaySnapshot *)p)->laser_bomb_sizzle;
    g_laser_bomb_sizzle2 = ((ReplaySnapshot *)p)->laser_bomb_sizzle2;
    g_bomb_afterglow_timer = ((ReplaySnapshot *)p)->bomb_afterglow_timer;
    g_player_shots_disabled = ((ReplaySnapshot *)p)->player_shots_disabled;
    g_players_hidden = ((ReplaySnapshot *)p)->players_hidden;
    g_players_stage_clear = ((ReplaySnapshot *)p)->players_stage_clear;
    g_p1_died_in_hyper = ((ReplaySnapshot *)p)->p1_died_in_hyper;
    g_p2_died_in_hyper = ((ReplaySnapshot *)p)->p2_died_in_hyper;
    g_two_player_game = ((ReplaySnapshot *)p)->two_player_game;
    g_two_player_state = ((ReplaySnapshot *)p)->two_player_state;
    g_two_player_seen = ((ReplaySnapshot *)p)->two_player_seen;
    g_stage = ((ReplaySnapshot *)p)->stage;
    g_stage_x2 = ((ReplaySnapshot *)p)->stage_x2;
    g_stage_x4 = ((ReplaySnapshot *)p)->stage_x4;
    g_loop = ((ReplaySnapshot *)p)->loop;
    g_game_completed = ((ReplaySnapshot *)p)->game_completed;
    g_true_last_boss = ((ReplaySnapshot *)p)->true_last_boss;
    g_rank = ((ReplaySnapshot *)p)->rank;
    g_rank_15_16 = ((ReplaySnapshot *)p)->rank_15_16;
    g_rank_14_16 = ((ReplaySnapshot *)p)->rank_14_16;
    g_rank_13_16 = ((ReplaySnapshot *)p)->rank_13_16;
    g_rank_12_16 = ((ReplaySnapshot *)p)->rank_12_16;
    g_rank_11_16 = ((ReplaySnapshot *)p)->rank_11_16;
    g_rank_10_16 = ((ReplaySnapshot *)p)->rank_10_16;
    g_rank_9_16 = ((ReplaySnapshot *)p)->rank_9_16;
    g_rank_8_16 = ((ReplaySnapshot *)p)->rank_8_16;
    g_rank_7_16 = ((ReplaySnapshot *)p)->rank_7_16;
    g_rank_6_16 = ((ReplaySnapshot *)p)->rank_6_16;
    g_rank_5_16 = ((ReplaySnapshot *)p)->rank_5_16;
    g_rank_4_16 = ((ReplaySnapshot *)p)->rank_4_16;
    g_rank_3_16 = ((ReplaySnapshot *)p)->rank_3_16;
    g_rank_2_16 = ((ReplaySnapshot *)p)->rank_2_16;
    g_rank_1_16 = ((ReplaySnapshot *)p)->rank_1_16;
    g_p1_lives = ((ReplaySnapshot *)p)->p1_lives;
    g_p2_lives = ((ReplaySnapshot *)p)->p2_lives;
    g_play_time = ((ReplaySnapshot *)p)->play_time;
    g_damage_blink_counter = ((ReplaySnapshot *)p)->damage_blink_counter;
    g_name_entry_player = ((ReplaySnapshot *)p)->name_entry_player;
    g_name_entry_player_pad = ((ReplaySnapshot *)p)->name_entry_player_pad;
    g_scroll_line = ((ReplaySnapshot *)p)->scroll_line;
    g_scroll_line_step = ((ReplaySnapshot *)p)->scroll_line_step;
    g_scroll_line_offset = ((ReplaySnapshot *)p)->scroll_line_offset;
    g_enemy_signal_0 = ((ReplaySnapshot *)p)->enemy_signal_0;
    g_enemy_signal_1 = ((ReplaySnapshot *)p)->enemy_signal_1;
    g_enemy_signal_2 = ((ReplaySnapshot *)p)->enemy_signal_2;
    g_enemy_signal_3 = ((ReplaySnapshot *)p)->enemy_signal_3;
    g_enemy_signal_4 = ((ReplaySnapshot *)p)->enemy_signal_4;
    g_enemy_signal_5 = ((ReplaySnapshot *)p)->enemy_signal_5;
    g_enemy_signal_6 = ((ReplaySnapshot *)p)->enemy_signal_6;
    g_enemy_signal_7 = ((ReplaySnapshot *)p)->enemy_signal_7;
    g_enemy_signal_8 = ((ReplaySnapshot *)p)->enemy_signal_8;
    g_enemy_signal_9 = ((ReplaySnapshot *)p)->enemy_signal_9;
    g_enemy_signal_a = ((ReplaySnapshot *)p)->enemy_signal_a;
    g_enemy_signal_b = ((ReplaySnapshot *)p)->enemy_signal_b;
    g_enemy_signal_c = ((ReplaySnapshot *)p)->enemy_signal_c;
    g_enemy_signal_d = ((ReplaySnapshot *)p)->enemy_signal_d;
    g_enemy_signal_e = ((ReplaySnapshot *)p)->enemy_signal_e;
    g_enemy_signal_f = ((ReplaySnapshot *)p)->enemy_signal_f;
    (*(u16 *)&g_boss_present) = ((ReplaySnapshot *)p)->boss_present;
    for (i = 0; i < 0x48; i++) {
        g_player_slots[i] = ((ReplaySnapshot *)p)->player_slots[i];
    }
    g_continue_pending_count = ((ReplaySnapshot *)p)->continue_pending_count;
    g_p1_score = ((ReplaySnapshot *)p)->p1_score;
    g_p2_score = ((ReplaySnapshot *)p)->p2_score;
    g_high_score = ((ReplaySnapshot *)p)->high_score;
    g_p1_score_billions = ((ReplaySnapshot *)p)->p1_score_billions;
    g_p2_score_billions = ((ReplaySnapshot *)p)->p2_score_billions;
    g_high_score_billions = ((ReplaySnapshot *)p)->high_score_billions;
    g_p1_score_digits = ((ReplaySnapshot *)p)->p1_score_digits;
    g_high_score_digits = ((ReplaySnapshot *)p)->high_score_digits;
    g_p2_score_digits = ((ReplaySnapshot *)p)->p2_score_digits;
    g_p1_score_saved = ((ReplaySnapshot *)p)->p1_score_saved;
    g_p2_score_saved = ((ReplaySnapshot *)p)->p2_score_saved;
    g_p1_score_billions_saved = ((ReplaySnapshot *)p)->p1_score_billions_saved;
    g_p2_score_billions_saved = ((ReplaySnapshot *)p)->p2_score_billions_saved;
    g_p1_extend_score = ((ReplaySnapshot *)p)->p1_extend_score;
    g_p2_extend_score = ((ReplaySnapshot *)p)->p2_extend_score;
    g_p1_extend_setting = ((ReplaySnapshot *)p)->p1_extend_setting;
    g_p2_extend_setting = ((ReplaySnapshot *)p)->p2_extend_setting;
    g_p1_score_pending = ((ReplaySnapshot *)p)->p1_score_pending;
    g_p2_score_pending = ((ReplaySnapshot *)p)->p2_score_pending;
    for (i = 0; i < 90; i++) {
        g_score_display.rows.bytes.p1[i] = ((ReplaySnapshot *)p)->score_rows[0].bytes[i];
    }
    for (i = 0; i < 90; i++) {
        g_score_display.rows.bytes.p2[i] = ((ReplaySnapshot *)p)->score_rows[1].bytes[i];
    }
    for (i = 0; i < 10; i++) {
        g_extra_score_cells.pair.bytes.p1[i] = ((ReplaySnapshot *)p)->p1_extra_score[i];
    }
    for (i = 0; i < 10; i++) {
        g_extra_score_cells.pair.bytes.p2[i] = ((ReplaySnapshot *)p)->p2_extra_score[i];
    }
    g_score_check_scratch = *(s32 *)(p + 0x337C);
    g_score_check_billions = *(u16 *)(p + 0x3380);
    g_p1_score_panel_flags = p[0x3382];
    g_p2_score_panel_flags = p[0x3383];
    g_hyper_text_anim_delay = *(u16 *)(p + 0x3384);
    g_hyper_text_anim_frame = *(u16 *)(p + 0x3386);
    g_hyper_text_anim_sprite = *(s32 *)(p + 0x3388);
    g_maximum_text_anim_delay = *(u16 *)(p + 0x338C);
    g_maximum_text_anim_frame = *(u16 *)(p + 0x338E);
    g_maximum_text_anim_sprite = *(s32 *)(p + 0x3390);
    g_max_level_display_timer = *(u16 *)(p + 0x3394);
    g_score_scratch = *(s32 *)(p + 0x3398);
    g_p1_combo_at_bomb = *(u16 *)(p + 0x339C);
    g_p2_combo_at_bomb = *(u16 *)(p + 0x339E);
    g_max_combo_time = *(u16 *)(p + 0x33A0);
    g_boss_hit_carry = *(u16 *)(p + 0x33A2);
    g_score_player_flag = *(u16 *)(p + 0x33A4);
    g_p1_chain_first_score = *(s32 *)(p + 0x33A8);
    g_p1_chain_first_score_shown = *(s32 *)(p + 0x33AC);
    g_p1_combo_timer = *(u16 *)(p + 0x33B0);
    g_p1_chain_points_display_timer = *(u16 *)(p + 0x33B2);
    g_p1_hit_display_timer = *(u16 *)(p + 0x33B4);
    g_p1_combo_break_color_timer = *(u16 *)(p + 0x33B6);
    g_p1_hit10_display_timer = *(u16 *)(p + 0x33B8);
    g_p1_hit10_color_timer = *(u16 *)(p + 0x33BA);
    g_p1_hit10_anim_count = *(u16 *)(p + 0x33BC);
    g_p1_chain_points = *(s32 *)(p + 0x33C0);
    g_p1_chain_points_shown = *(s32 *)(p + 0x33C4);
    g_p1_chain_points_shown2 = *(s32 *)(p + 0x33C8);
    g_p1_hits = *(u16 *)(p + 0x33CC);
    g_p1_hits_shown = *(u16 *)(p + 0x33CE);
    g_p1_laser_hit_timer = *(u16 *)(p + 0x33D0);
    g_p1_laser_hit_step = *(u16 *)(p + 0x33D2);
    g_p2_chain_first_score = *(s32 *)(p + 0x33D4);
    g_p2_chain_first_score_shown = *(s32 *)(p + 0x33D8);
    g_p2_combo_timer = *(u16 *)(p + 0x33DC);
    g_p2_chain_points_display_timer = *(u16 *)(p + 0x33DE);
    g_p2_hit_display_timer = *(u16 *)(p + 0x33E0);
    g_p2_combo_break_color_timer = *(u16 *)(p + 0x33E2);
    g_p2_hit10_display_timer = *(u16 *)(p + 0x33E4);
    g_p2_hit10_color_timer = *(u16 *)(p + 0x33E6);
    g_p2_hit10_anim_count = *(u16 *)(p + 0x33E8);
    g_p2_chain_points = *(s32 *)(p + 0x33EC);
    g_p2_chain_points_shown = *(s32 *)(p + 0x33F0);
    g_p2_chain_points_shown2 = *(s32 *)(p + 0x33F4);
    g_p2_hits = *(u16 *)(p + 0x33F8);
    g_p2_hits_shown = *(u16 *)(p + 0x33FA);
    g_p2_laser_hit_timer = *(u16 *)(p + 0x33FC);
    g_p2_laser_hit_step = *(u16 *)(p + 0x33FE);
    g_boss_hit_decay_timer = *(u16 *)(p + 0x3400);
    g_boss_hit_anim_count = *(u16 *)(p + 0x3402);
    g_boss_hits = *(u16 *)(p + 0x3404);
    g_boss_hit_palette = *(u16 *)(p + 0x3406);
    g_boss_hit_bonus_timer = *(u16 *)(p + 0x3408);
    g_boss_hit_bonus = *(s32 *)(p + 0x340C);
    g_boss_score = *(s32 *)(p + 0x3410);
    (*(u16 *)&g_boss_hp_bar_flags) = *(u16 *)(p + 0x3414);
    if (g_stage != 0) {
        g_boss_hp_bar_move_count = *(u16 *)(p + 0x3416);
    }
    g_lives_display_move_y = *(u16 *)(p + 0x3418);
    g_lives_display_move_x = *(u16 *)(p + 0x341A);
    g_boss_hp_unit = *(s32 *)(p + 0x341C);
#ifdef DDPDOJ_PC
    g_boss_hp = replay_boss_hp_load(*(u32 *)(p + 0x3420));
#else
    (*(s32 *)&g_boss_hp) = *(s32 *)(p + 0x3420);
#endif
    g_boss_near_death = *(u16 *)(p + 0x3424);
    g_boss_explosion_flash = *(u16 *)(p + 0x3426);
    g_p1_max_hits = *(u16 *)(p + 0x3428);
    g_p2_max_hits = *(u16 *)(p + 0x342A);
    g_p1_laser_hyper_timer = *(u16 *)(p + 0x342C);
    g_p2_laser_hyper_timer = *(u16 *)(p + 0x342E);
    g_p1_shot_hyper_timer = *(u16 *)(p + 0x3430);
    g_p2_shot_hyper_timer = *(u16 *)(p + 0x3432);
    g_p1_hyper_active = *(u16 *)(p + 0x3434);
    g_p2_hyper_active = *(u16 *)(p + 0x3436);
    g_p1_hyper_time = *(u16 *)(p + 0x3438);
    g_p2_hyper_time = *(u16 *)(p + 0x343A);
    g_p1_hyper_total = *(u16 *)(p + 0x343C);
    g_p2_hyper_total = *(u16 *)(p + 0x343E);
    g_p1_hyper_gauge = *(u16 *)(p + 0x3440);
    g_p2_hyper_gauge = *(u16 *)(p + 0x3442);
    g_p1_hyper_combo_decay = *(u16 *)(p + 0x3444);
    g_p2_hyper_combo_decay = *(u16 *)(p + 0x3446);
    g_hyper_text_slide = *(u16 *)(p + 0x3448);
    g_p1_hyper_level = *(u16 *)(p + 0x344A);
    g_p2_hyper_level = *(u16 *)(p + 0x344C);
    g_p1_hyper_in_effect = *(u16 *)(p + 0x344E);
    g_p2_hyper_in_effect = *(u16 *)(p + 0x3450);
    g_p1_hyper_items = *(u16 *)(p + 0x3452);
    g_p2_hyper_items = *(u16 *)(p + 0x3454);
    for (i = 0; i < 16; i++) {
        g_p1_position_trail[i] = ((ReplaySnapshot *)p)->p1_position_trail[i];
    }
    for (i = 0; i < 16; i++) {
        g_p2_position_trail[i] = ((ReplaySnapshot *)p)->p2_position_trail[i];
    }
    g_p1_hyper_items_pending = ((ReplaySnapshot *)p)->p1_hyper_items_pending;
    g_p2_hyper_items_pending = ((ReplaySnapshot *)p)->p2_hyper_items_pending;
    g_boss_hyper_wait = ((ReplaySnapshot *)p)->boss_hyper_wait;
    g_hyper_hit_scratch = ((ReplaySnapshot *)p)->hyper_hit_scratch;
    g_hyper_level_hit_scratch = ((ReplaySnapshot *)p)->hyper_level_hit_scratch;
    g_boss_double_speed = ((ReplaySnapshot *)p)->boss_double_speed;
    g_hyper_debug_check = ((ReplaySnapshot *)p)->hyper_debug_check;
    g_score_panel_intro = ((ReplaySnapshot *)p)->score_panel_intro;
    g_score_task_active = ((ReplaySnapshot *)p)->score_task_active;
    g_p1_hyper_effect_sprite = ((ReplaySnapshot *)p)->p1_hyper_effect_sprite;
    g_p2_hyper_effect_sprite = ((ReplaySnapshot *)p)->p2_hyper_effect_sprite;
    g_p1_hyper_effect_frame = ((ReplaySnapshot *)p)->p1_hyper_effect_frame;
    g_p2_hyper_effect_frame = ((ReplaySnapshot *)p)->p2_hyper_effect_frame;
    g_p1_hyper_effect_flag = ((ReplaySnapshot *)p)->p1_hyper_effect_flag;
    g_p2_hyper_effect_flag = ((ReplaySnapshot *)p)->p2_hyper_effect_flag;
    g_p1_hyper_effect_delay = ((ReplaySnapshot *)p)->p1_hyper_effect_delay;
    g_p2_hyper_effect_delay = ((ReplaySnapshot *)p)->p2_hyper_effect_delay;
    g_setting_difficulty = ((ReplaySnapshot *)p)->difficulty;
    g_setting_extend = ((ReplaySnapshot *)p)->extend;
    g_setting_ship_stock = ((ReplaySnapshot *)p)->ship_stock;
    g_setting_loop_count = ((ReplaySnapshot *)p)->loop_count;
    g_setting_start_round = ((ReplaySnapshot *)p)->start_round;
    g_game_frame = ((ReplaySnapshot *)p)->game_frame;
    g_frame_mod2 = ((ReplaySnapshot *)p)->frame_mod2;
    g_frame_mod3 = ((ReplaySnapshot *)p)->frame_mod3;
    g_frame_mod4 = ((ReplaySnapshot *)p)->frame_mod4;
    g_frame_mod8 = ((ReplaySnapshot *)p)->frame_mod8;
    g_frame_mod16 = ((ReplaySnapshot *)p)->frame_mod16;
    *(ReplayGroundState *)&g_ground_state = ((ReplaySnapshot *)p)->ground_state;
    g_p1_stage_start_timer = ((ReplaySnapshot *)p)->p1_stage_start_timer;
    g_p2_stage_start_timer = ((ReplaySnapshot *)p)->p2_stage_start_timer;
    replay_text_layer_load((const ReplaySnapshot *)p);
}


#ifdef DDPDOJ_PC
void replay_snapshot_save(ReplaySnapshot *buf) {
    capture_replay_snapshot(buf, true);
}

extern u8 *g_stage_base_ranks;

void pc_player_state_capture(PcPlayerState *state) {
    memset(state, 0, sizeof(*state));
    capture_replay_snapshot((ReplaySnapshot *)state->replay, false);
    memcpy(state->player_tail[0], g_player1.record.other_62, sizeof(state->player_tail[0]));
    memcpy(state->player_tail[1], g_player2.record.other_62, sizeof(state->player_tail[1]));
    memcpy(state->option_tail[0], g_p1_options.other_64, sizeof(state->option_tail[0]));
    memcpy(state->option_tail[1], g_p2_options.other_64, sizeof(state->option_tail[1]));
    memcpy(state->slot_tail, g_player_slots + 0x48, sizeof(state->slot_tail));
    state->boss_hp = ARCADE_ADDRESS_ENCODE(g_boss_hp);
    state->stage_base_ranks = ARCADE_ADDRESS_ENCODE(g_stage_base_ranks);
    state->rng_cursor = rng_cursor;
}

bool pc_player_state_restore(PcPlayerState *state) {
    if (state->boss_hp > pc_arcade_image_size || state->stage_base_ranks > pc_arcade_image_size) return false;
    replay_snapshot_load(state->replay);
    memcpy(g_player1.record.other_62, state->player_tail[0], sizeof(state->player_tail[0]));
    memcpy(g_player2.record.other_62, state->player_tail[1], sizeof(state->player_tail[1]));
    memcpy(g_p1_options.other_64, state->option_tail[0], sizeof(state->option_tail[0]));
    memcpy(g_p2_options.other_64, state->option_tail[1], sizeof(state->option_tail[1]));
    memcpy(g_player_slots + 0x48, state->slot_tail, sizeof(state->slot_tail));
    /* A stage-start replay skips this field on stage one. A frame save needs it. */
    memcpy(&g_boss_hp_bar_move_count, state->replay + 0x3416, sizeof(g_boss_hp_bar_move_count));
    g_boss_hp = ARCADE_ADDRESS_DECODE(u8 *, state->boss_hp);
    g_stage_base_ranks = ARCADE_ADDRESS_DECODE(u8 *, state->stage_base_ranks);
    rng_cursor = state->rng_cursor;
    return true;
}
#endif

void replay_text_layer_load(const ReplaySnapshot *src) {
    s32 i;
    for (i = 0; i < 0x2000; i++) {
        ((s8 *)g_text_layer.bytes)[i] = src->text_layer[i];
    }
}

extern void pickups_clear(void);
extern void bullets_clear(void);
extern void game_state_clear(void);
extern void enemy_anims_clear(void);
extern void explosions_clear(void);
extern void players_clear(void);
extern void enemies_reset(void);
extern void items_clear(void);
extern void score_cells_init(void);
extern void scores_reset(void);
extern void debris_clear(void);
extern void sparks_clear(void);
extern void wrecks_clear(void);
void replay_start_state_load(const ReplayStageStart *buf) {
    s32 i;

    enemies_reset();
    explosions_clear();
    debris_clear();
    wrecks_clear();
    enemy_anims_clear();
    sparks_clear();
    items_clear();
    bullets_clear();
    game_state_clear();
    pickups_clear();
    scores_reset();
    score_cells_init();
    players_clear();
    g_stage_bees_collected = buf->stage_bees_collected;
    g_bee_value_step = buf->bee_value_step;
    g_p1_stage_stars_large = buf->p1_stage_stars_large;
    g_p1_stage_stars_small = buf->p1_stage_stars_small;
    g_p2_stage_stars_large = buf->p2_stage_stars_large;
    g_p2_stage_stars_small = buf->p2_stage_stars_small;
    for (i = 0; i < 98; i++) {
        g_player1.bytes[i] = buf->players[0].bytes[i];
        g_player2.bytes[i] = buf->players[1].bytes[i];
    }
    g_player_afterimages.p1_maximum = buf->p1_maximum;
    g_player_afterimages.p2_maximum = buf->p2_maximum;
    g_p1_maximum_level = buf->p1_maximum_level;
    g_p2_maximum_level = buf->p2_maximum_level;
    g_p1_maximum_anim_delay = buf->p1_maximum_anim_delay;
    g_p1_maximum_anim_delay_reset = buf->p1_maximum_anim_delay_reset;
    g_p2_maximum_anim_delay = buf->p2_maximum_anim_delay;
    g_p2_maximum_anim_delay_reset = buf->p2_maximum_anim_delay_reset;
    g_p1_hyper_ready_sprite = buf->p1_hyper_ready_sprite;
    g_p2_hyper_ready_sprite = buf->p2_hyper_ready_sprite;
    g_p1_hyper_ready_anim_delay = buf->p1_hyper_ready_anim_delay;
    g_p2_hyper_ready_anim_delay = buf->p2_hyper_ready_anim_delay;
    g_p1_missed = buf->p1_missed;
    g_p2_missed = buf->p2_missed;
    g_p1_past_first_ship = buf->p1_past_first_ship;
    g_p2_past_first_ship = buf->p2_past_first_ship;
    g_p1_continued = buf->p1_continued;
    g_p2_continued = buf->p2_continued;
    g_p1_death_count = buf->p1_death_count;
    g_p2_death_count = buf->p2_death_count;
    g_p1_stage_misses = buf->p1_stage_misses;
    g_p2_stage_misses = buf->p2_stage_misses;
    g_p1_bombs_used = buf->p1_bombs_used;
    g_p2_bombs_used = buf->p2_bombs_used;
    g_p1_stage_bomb_used = buf->p1_stage_bomb_used;
    g_p2_stage_bomb_used = buf->p2_stage_bomb_used;
    g_p1_loop2_extend_ok = buf->p1_loop2_extend_ok;
    g_p2_loop2_extend_ok = buf->p2_loop2_extend_ok;
    g_p1_laser_bomb_active = buf->p1_laser_bomb_active;
    g_p2_laser_bomb_active = buf->p2_laser_bomb_active;
    g_hyper_bullet_speed = buf->hyper_bullet_speed;
    g_laser_bomb_hit_position = buf->laser_bomb_hit_position;
    g_laser_bomb_pushback = buf->laser_bomb_pushback;
    g_laser_bomb_hit_flag = buf->laser_bomb_hit_flag;
    g_player_shot_count = buf->player_shot_count;
    g_player_laser_count = buf->player_laser_count;
    g_p1_y_delta = buf->p1_y_delta;
    g_p2_y_delta = buf->p2_y_delta;
    g_p1_laser_stop_y = buf->p1_laser_stop_y;
    g_p2_laser_stop_y = buf->p2_laser_stop_y;
    g_laser_bomb_sizzle = buf->laser_bomb_sizzle;
    g_laser_bomb_sizzle2 = buf->laser_bomb_sizzle2;
    g_bomb_afterglow_timer = buf->bomb_afterglow_timer;
    g_player_shots_disabled = buf->player_shots_disabled;
    g_players_hidden = buf->players_hidden;
    g_players_stage_clear = buf->players_stage_clear;
    g_p1_died_in_hyper = buf->p1_died_in_hyper;
    g_p2_died_in_hyper = buf->p2_died_in_hyper;
    g_two_player_game = buf->two_player_game;
    g_two_player_state = buf->two_player_state;
    g_two_player_seen = buf->two_player_seen;
    g_stage = buf->stage;
    g_stage_x2 = buf->stage_x2;
    g_stage_x4 = buf->stage_x4;
    g_loop = buf->loop;
    g_game_completed = buf->game_completed;
    g_true_last_boss = buf->true_last_boss;
    g_rank = buf->rank;
    g_rank_15_16 = buf->rank_15_16;
    g_rank_14_16 = buf->rank_14_16;
    g_rank_13_16 = buf->rank_13_16;
    g_rank_12_16 = buf->rank_12_16;
    g_rank_11_16 = buf->rank_11_16;
    g_rank_10_16 = buf->rank_10_16;
    g_rank_9_16 = buf->rank_9_16;
    g_rank_8_16 = buf->rank_8_16;
    g_rank_7_16 = buf->rank_7_16;
    g_rank_6_16 = buf->rank_6_16;
    g_rank_5_16 = buf->rank_5_16;
    g_rank_4_16 = buf->rank_4_16;
    g_rank_3_16 = buf->rank_3_16;
    g_rank_2_16 = buf->rank_2_16;
    g_rank_1_16 = buf->rank_1_16;
    g_p1_lives = buf->p1_lives;
    g_p2_lives = buf->p2_lives;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) g_black_label_single_loop = buf->single_loop == 1;
#endif
    g_play_time = buf->play_time;
    g_damage_blink_counter = buf->damage_blink_counter;
    g_name_entry_player = buf->name_entry_player;
    g_name_entry_player_pad = buf->name_entry_player_pad;
    g_enemy_signal_0 = buf->enemy_signal_0;
    g_enemy_signal_1 = buf->enemy_signal_1;
    g_enemy_signal_2 = buf->enemy_signal_2;
    g_enemy_signal_3 = buf->enemy_signal_3;
    g_enemy_signal_4 = buf->enemy_signal_4;
    g_enemy_signal_5 = buf->enemy_signal_5;
    g_enemy_signal_6 = buf->enemy_signal_6;
    g_enemy_signal_7 = buf->enemy_signal_7;
    g_enemy_signal_8 = buf->enemy_signal_8;
    g_enemy_signal_9 = buf->enemy_signal_9;
    g_enemy_signal_a = buf->enemy_signal_a;
    g_enemy_signal_b = buf->enemy_signal_b;
    g_enemy_signal_c = buf->enemy_signal_c;
    g_enemy_signal_d = buf->enemy_signal_d;
    g_enemy_signal_e = buf->enemy_signal_e;
    g_enemy_signal_f = buf->enemy_signal_f;
    (*(u16 *)&g_boss_present) = buf->boss_present;
    g_p1_score = buf->p1_score;
    g_p2_score = buf->p2_score;
    g_high_score = buf->high_score;
    g_p1_score_billions = buf->p1_score_billions;
    g_p2_score_billions = buf->p2_score_billions;
    g_high_score_billions = buf->high_score_billions;
    g_p1_score_digits = buf->p1_score_digits;
    g_high_score_digits = buf->high_score_digits;
    g_p2_score_digits = buf->p2_score_digits;
    g_p1_score_saved = buf->p1_score_saved;
    g_p2_score_saved = buf->p2_score_saved;
    g_p1_score_billions_saved = buf->p1_score_billions_saved;
    g_p2_score_billions_saved = buf->p2_score_billions_saved;
    g_p1_extend_score = buf->p1_extend_score;
    g_p2_extend_score = buf->p2_extend_score;
    g_p1_extend_setting = buf->p1_extend_setting;
    g_p2_extend_setting = buf->p2_extend_setting;
    g_p1_score_pending = buf->p1_score_pending;
    g_p2_score_pending = buf->p2_score_pending;
    for (i = 0; i < 90; i++) {
        g_score_display.rows.bytes.p1[i] = buf->score_rows[0].bytes[i];
    }
    for (i = 0; i < 90; i++) {
        g_score_display.rows.bytes.p2[i] = buf->score_rows[1].bytes[i];
    }
    for (i = 0; i < 10; i++) {
        g_extra_score_cells.pair.bytes.p1[i] = buf->extra_score.bytes[0][i];
    }
    for (i = 0; i < 10; i++) {
        g_extra_score_cells.pair.bytes.p2[i] = buf->extra_score.bytes[1][i];
    }
    g_score_check_scratch = buf->score_check_scratch;
    g_score_check_billions = buf->score_check_billions;
    g_p1_score_panel_flags = buf->p1_score_panel_flags;
    g_p2_score_panel_flags = buf->p2_score_panel_flags;
    g_hyper_text_anim_delay = buf->hyper_text_anim_delay;
    g_hyper_text_anim_frame = buf->hyper_text_anim_frame;
    g_hyper_text_anim_sprite = buf->hyper_text_anim_sprite;
    g_maximum_text_anim_delay = buf->maximum_text_anim_delay;
    g_maximum_text_anim_frame = buf->maximum_text_anim_frame;
    g_maximum_text_anim_sprite = buf->maximum_text_anim_sprite;
    g_max_level_display_timer = buf->max_level_display_timer;
    g_score_scratch = buf->score_scratch;
    g_p1_combo_at_bomb = buf->p1_combo_at_bomb;
    g_p2_combo_at_bomb = buf->p2_combo_at_bomb;
    g_max_combo_time = buf->max_combo_time;
    g_boss_hit_carry = buf->boss_hit_carry;
    g_score_player_flag = buf->score_player_flag;
    g_p1_chain_first_score = buf->p1_chain_first_score;
    g_p1_chain_first_score_shown = buf->p1_chain_first_score_shown;
    g_p1_combo_timer = buf->p1_combo_timer;
    g_p1_chain_points_display_timer = buf->p1_chain_points_display_timer;
    g_p1_hit_display_timer = buf->p1_hit_display_timer;
    g_p1_combo_break_color_timer = buf->p1_combo_break_color_timer;
    g_p1_hit10_display_timer = buf->p1_hit10_display_timer;
    g_p1_hit10_color_timer = buf->p1_hit10_color_timer;
    g_p1_hit10_anim_count = buf->p1_hit10_anim_count;
    g_p1_chain_points = buf->p1_chain_points;
    g_p1_chain_points_shown = buf->p1_chain_points_shown;
    g_p1_chain_points_shown2 = buf->p1_chain_points_shown2;
    g_p1_hits = buf->p1_hits;
    g_p1_hits_shown = buf->p1_hits_shown;
    g_p1_laser_hit_timer = buf->p1_laser_hit_timer;
    g_p1_laser_hit_step = buf->p1_laser_hit_step;
    g_p2_chain_first_score = buf->p2_chain_first_score;
    g_p2_chain_first_score_shown = buf->p2_chain_first_score_shown;
    g_p2_combo_timer = buf->p2_combo_timer;
    g_p2_chain_points_display_timer = buf->p2_chain_points_display_timer;
    g_p2_hit_display_timer = buf->p2_hit_display_timer;
    g_p2_combo_break_color_timer = buf->p2_combo_break_color_timer;
    g_p2_hit10_display_timer = buf->p2_hit10_display_timer;
    g_p2_hit10_color_timer = buf->p2_hit10_color_timer;
    g_p2_hit10_anim_count = buf->p2_hit10_anim_count;
    g_p2_chain_points = buf->p2_chain_points;
    g_p2_chain_points_shown = buf->p2_chain_points_shown;
    g_p2_chain_points_shown2 = buf->p2_chain_points_shown2;
    g_p2_hits = buf->p2_hits;
    g_p2_hits_shown = buf->p2_hits_shown;
    g_p2_laser_hit_timer = buf->p2_laser_hit_timer;
    g_p2_laser_hit_step = buf->p2_laser_hit_step;
    g_boss_hit_decay_timer = buf->boss_hit_decay_timer;
    g_boss_hit_anim_count = buf->boss_hit_anim_count;
    g_boss_hits = buf->boss_hits;
    g_boss_hit_palette = buf->boss_hit_palette;
    g_boss_hit_bonus_timer = buf->boss_hit_bonus_timer;
    g_boss_hit_bonus = buf->boss_hit_bonus;
    g_boss_score = buf->boss_score;
    (*(u16 *)&g_boss_hp_bar_flags) = buf->boss_hp_bar_flags;
    g_p1_max_hits = buf->p1_max_hits;
    g_p2_max_hits = buf->p2_max_hits;
    g_p1_laser_hyper_timer = buf->p1_laser_hyper_timer;
    g_p2_laser_hyper_timer = buf->p2_laser_hyper_timer;
    g_p1_shot_hyper_timer = buf->p1_shot_hyper_timer;
    g_p2_shot_hyper_timer = buf->p2_shot_hyper_timer;
    g_p1_hyper_active = buf->p1_hyper_active;
    g_p2_hyper_active = buf->p2_hyper_active;
    g_p1_hyper_time = buf->p1_hyper_time;
    g_p2_hyper_time = buf->p2_hyper_time;
    g_p1_hyper_total = buf->p1_hyper_total;
    g_p2_hyper_total = buf->p2_hyper_total;
    g_p1_hyper_gauge = buf->p1_hyper_gauge;
    g_p2_hyper_gauge = buf->p2_hyper_gauge;
    g_p1_hyper_combo_decay = buf->p1_hyper_combo_decay;
    g_p2_hyper_combo_decay = buf->p2_hyper_combo_decay;
    g_hyper_text_slide = buf->hyper_text_slide;
    g_p1_hyper_level = buf->p1_hyper_level;
    g_p2_hyper_level = buf->p2_hyper_level;
    g_p1_hyper_in_effect = buf->p1_hyper_in_effect;
    g_p2_hyper_in_effect = buf->p2_hyper_in_effect;
    g_p1_hyper_items = buf->p1_hyper_items;
    g_p2_hyper_items = buf->p2_hyper_items;
    g_p1_hyper_items_pending = buf->p1_hyper_items_pending;
    g_p2_hyper_items_pending = buf->p2_hyper_items_pending;
    g_boss_hyper_wait = buf->boss_hyper_wait;
    g_hyper_hit_scratch = buf->hyper_hit_scratch;
    g_hyper_level_hit_scratch = buf->hyper_level_hit_scratch;
    g_boss_double_speed = buf->boss_double_speed;
    g_hyper_debug_check = buf->hyper_debug_check;
    g_score_panel_intro = buf->score_panel_intro;
    g_score_task_active = buf->score_task_active;
    g_p1_hyper_effect_sprite = buf->p1_hyper_effect_sprite;
    g_p2_hyper_effect_sprite = buf->p2_hyper_effect_sprite;
    g_p1_hyper_effect_frame = buf->p1_hyper_effect_frame;
    g_p2_hyper_effect_frame = buf->p2_hyper_effect_frame;
    g_p1_hyper_effect_flag = buf->p1_hyper_effect_flag;
    g_p2_hyper_effect_flag = buf->p2_hyper_effect_flag;
    g_p1_hyper_effect_delay = buf->p1_hyper_effect_delay;
    g_p2_hyper_effect_delay = buf->p2_hyper_effect_delay;
}

void replay_start_state_save(ReplayStageStart *buf) {
    s32 i;

    buf->stage_bees_collected = g_stage_bees_collected;
    buf->bee_value_step = g_bee_value_step;
    buf->p1_stage_stars_large = g_p1_stage_stars_large;
    buf->p1_stage_stars_small = g_p1_stage_stars_small;
    buf->p2_stage_stars_large = g_p2_stage_stars_large;
    buf->p2_stage_stars_small = g_p2_stage_stars_small;
    for (i = 0; i < 98; i++) {
        buf->players[0].bytes[i] = g_player1.bytes[i];
        buf->players[1].bytes[i] = g_player2.bytes[i];
    }
    buf->p1_maximum = g_player_afterimages.p1_maximum;
    buf->p2_maximum = g_player_afterimages.p2_maximum;
    buf->p1_maximum_level = g_p1_maximum_level;
    buf->p2_maximum_level = g_p2_maximum_level;
    buf->p1_maximum_anim_delay = g_p1_maximum_anim_delay;
    buf->p1_maximum_anim_delay_reset = g_p1_maximum_anim_delay_reset;
    buf->p2_maximum_anim_delay = g_p2_maximum_anim_delay;
    buf->p2_maximum_anim_delay_reset = g_p2_maximum_anim_delay_reset;
    buf->p1_hyper_ready_sprite = g_p1_hyper_ready_sprite;
    buf->p2_hyper_ready_sprite = g_p2_hyper_ready_sprite;
    buf->p1_hyper_ready_anim_delay = g_p1_hyper_ready_anim_delay;
    buf->p2_hyper_ready_anim_delay = g_p2_hyper_ready_anim_delay;
    buf->p1_missed = g_p1_missed;
    buf->p2_missed = g_p2_missed;
    buf->p1_past_first_ship = g_p1_past_first_ship;
    buf->p2_past_first_ship = g_p2_past_first_ship;
    buf->p1_continued = g_p1_continued;
    buf->p2_continued = g_p2_continued;
    buf->p1_death_count = g_p1_death_count;
    buf->p2_death_count = g_p2_death_count;
    buf->p1_stage_misses = g_p1_stage_misses;
    buf->p2_stage_misses = g_p2_stage_misses;
    buf->p1_bombs_used = g_p1_bombs_used;
    buf->p2_bombs_used = g_p2_bombs_used;
    buf->p1_stage_bomb_used = g_p1_stage_bomb_used;
    buf->p2_stage_bomb_used = g_p2_stage_bomb_used;
    buf->p1_loop2_extend_ok = g_p1_loop2_extend_ok;
    buf->p2_loop2_extend_ok = g_p2_loop2_extend_ok;
    buf->p1_laser_bomb_active = g_p1_laser_bomb_active;
    buf->p2_laser_bomb_active = g_p2_laser_bomb_active;
    buf->hyper_bullet_speed = g_hyper_bullet_speed;
    buf->laser_bomb_hit_position = g_laser_bomb_hit_position;
    buf->laser_bomb_pushback = g_laser_bomb_pushback;
    buf->laser_bomb_hit_flag = g_laser_bomb_hit_flag;
    buf->player_shot_count = g_player_shot_count;
    buf->player_laser_count = g_player_laser_count;
    buf->p1_y_delta = g_p1_y_delta;
    buf->p2_y_delta = g_p2_y_delta;
    buf->p1_laser_stop_y = g_p1_laser_stop_y;
    buf->p2_laser_stop_y = g_p2_laser_stop_y;
    buf->laser_bomb_sizzle = g_laser_bomb_sizzle;
    buf->laser_bomb_sizzle2 = g_laser_bomb_sizzle2;
    buf->bomb_afterglow_timer = g_bomb_afterglow_timer;
    buf->player_shots_disabled = g_player_shots_disabled;
    buf->players_hidden = g_players_hidden;
    buf->players_stage_clear = g_players_stage_clear;
    buf->p1_died_in_hyper = g_p1_died_in_hyper;
    buf->p2_died_in_hyper = g_p2_died_in_hyper;
    buf->two_player_game = g_two_player_game;
    buf->two_player_state = g_two_player_state;
    buf->two_player_seen = g_two_player_seen;
    buf->stage = g_stage;
    buf->stage_x2 = g_stage_x2;
    buf->stage_x4 = g_stage_x4;
    buf->loop = g_loop;
    buf->game_completed = g_game_completed;
    buf->true_last_boss = g_true_last_boss;
    buf->rank = g_rank;
    buf->rank_15_16 = g_rank_15_16;
    buf->rank_14_16 = g_rank_14_16;
    buf->rank_13_16 = g_rank_13_16;
    buf->rank_12_16 = g_rank_12_16;
    buf->rank_11_16 = g_rank_11_16;
    buf->rank_10_16 = g_rank_10_16;
    buf->rank_9_16 = g_rank_9_16;
    buf->rank_8_16 = g_rank_8_16;
    buf->rank_7_16 = g_rank_7_16;
    buf->rank_6_16 = g_rank_6_16;
    buf->rank_5_16 = g_rank_5_16;
    buf->rank_4_16 = g_rank_4_16;
    buf->rank_3_16 = g_rank_3_16;
    buf->rank_2_16 = g_rank_2_16;
    buf->rank_1_16 = g_rank_1_16;
    buf->p1_lives = g_p1_lives;
    buf->p2_lives = g_p2_lives;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) buf->single_loop = (u8)g_black_label_single_loop;
#endif
    buf->play_time = g_play_time;
    buf->damage_blink_counter = g_damage_blink_counter;
    buf->name_entry_player = g_name_entry_player;
    buf->name_entry_player_pad = g_name_entry_player_pad;
    buf->enemy_signal_0 = g_enemy_signal_0;
    buf->enemy_signal_1 = g_enemy_signal_1;
    buf->enemy_signal_2 = g_enemy_signal_2;
    buf->enemy_signal_3 = g_enemy_signal_3;
    buf->enemy_signal_4 = g_enemy_signal_4;
    buf->enemy_signal_5 = g_enemy_signal_5;
    buf->enemy_signal_6 = g_enemy_signal_6;
    buf->enemy_signal_7 = g_enemy_signal_7;
    buf->enemy_signal_8 = g_enemy_signal_8;
    buf->enemy_signal_9 = g_enemy_signal_9;
    buf->enemy_signal_a = g_enemy_signal_a;
    buf->enemy_signal_b = g_enemy_signal_b;
    buf->enemy_signal_c = g_enemy_signal_c;
    buf->enemy_signal_d = g_enemy_signal_d;
    buf->enemy_signal_e = g_enemy_signal_e;
    buf->enemy_signal_f = g_enemy_signal_f;
    buf->boss_present = (*(u16 *)&g_boss_present);
    buf->p1_score = (s32)g_p1_score;
    buf->p2_score = (s32)g_p2_score;
    buf->high_score = g_high_score;
    buf->p1_score_billions = g_p1_score_billions;
    buf->p2_score_billions = g_p2_score_billions;
    buf->high_score_billions = g_high_score_billions;
    buf->p1_score_digits = g_p1_score_digits;
    buf->high_score_digits = g_high_score_digits;
    buf->p2_score_digits = g_p2_score_digits;
    buf->p1_score_saved = (s32)g_p1_score_saved;
    buf->p2_score_saved = (s32)g_p2_score_saved;
    buf->p1_score_billions_saved = g_p1_score_billions_saved;
    buf->p2_score_billions_saved = g_p2_score_billions_saved;
    buf->p1_extend_score = g_p1_extend_score;
    buf->p2_extend_score = g_p2_extend_score;
    buf->p1_extend_setting = g_p1_extend_setting;
    buf->p2_extend_setting = g_p2_extend_setting;
    buf->p1_score_pending = g_p1_score_pending;
    buf->p2_score_pending = g_p2_score_pending;
    for (i = 0; i < 90; i++) {
        buf->score_rows[0].bytes[i] = g_score_display.rows.bytes.p1[i];
    }
    for (i = 0; i < 90; i++) {
        buf->score_rows[1].bytes[i] = g_score_display.rows.bytes.p2[i];
    }
    for (i = 0; i < 10; i++) {
        buf->extra_score.bytes[0][i] = g_extra_score_cells.pair.bytes.p1[i];
    }
    for (i = 0; i < 10; i++) {
        buf->extra_score.bytes[1][i] = g_extra_score_cells.pair.bytes.p2[i];
    }
    buf->score_check_scratch = g_score_check_scratch;
    buf->score_check_billions = g_score_check_billions;
    buf->p1_score_panel_flags = g_p1_score_panel_flags;
    buf->p2_score_panel_flags = g_p2_score_panel_flags;
    buf->hyper_text_anim_delay = g_hyper_text_anim_delay;
    buf->hyper_text_anim_frame = g_hyper_text_anim_frame;
    buf->hyper_text_anim_sprite = g_hyper_text_anim_sprite;
    buf->maximum_text_anim_delay = g_maximum_text_anim_delay;
    buf->maximum_text_anim_frame = g_maximum_text_anim_frame;
    buf->maximum_text_anim_sprite = g_maximum_text_anim_sprite;
    buf->max_level_display_timer = g_max_level_display_timer;
    buf->score_scratch = g_score_scratch;
    buf->p1_combo_at_bomb = g_p1_combo_at_bomb;
    buf->p2_combo_at_bomb = g_p2_combo_at_bomb;
    buf->max_combo_time = g_max_combo_time;
    buf->boss_hit_carry = g_boss_hit_carry;
    buf->score_player_flag = g_score_player_flag;
    buf->p1_chain_first_score = g_p1_chain_first_score;
    buf->p1_chain_first_score_shown = g_p1_chain_first_score_shown;
    buf->p1_combo_timer = g_p1_combo_timer;
    buf->p1_chain_points_display_timer = (*(u16 *)&g_p1_chain_points_display_timer);
    buf->p1_hit_display_timer = g_p1_hit_display_timer;
    buf->p1_combo_break_color_timer = g_p1_combo_break_color_timer;
    buf->p1_hit10_display_timer = (*(u16 *)&g_p1_hit10_display_timer);
    buf->p1_hit10_color_timer = g_p1_hit10_color_timer;
    buf->p1_hit10_anim_count = g_p1_hit10_anim_count;
    buf->p1_chain_points = g_p1_chain_points;
    buf->p1_chain_points_shown = g_p1_chain_points_shown;
    buf->p1_chain_points_shown2 = g_p1_chain_points_shown2;
    buf->p1_hits = g_p1_hits;
    buf->p1_hits_shown = g_p1_hits_shown;
    buf->p1_laser_hit_timer = g_p1_laser_hit_timer;
    buf->p1_laser_hit_step = g_p1_laser_hit_step;
    buf->p2_chain_first_score = g_p2_chain_first_score;
    buf->p2_chain_first_score_shown = g_p2_chain_first_score_shown;
    buf->p2_combo_timer = g_p2_combo_timer;
    buf->p2_chain_points_display_timer = (*(u16 *)&g_p2_chain_points_display_timer);
    buf->p2_hit_display_timer = g_p2_hit_display_timer;
    buf->p2_combo_break_color_timer = g_p2_combo_break_color_timer;
    buf->p2_hit10_display_timer = (*(u16 *)&g_p2_hit10_display_timer);
    buf->p2_hit10_color_timer = g_p2_hit10_color_timer;
    buf->p2_hit10_anim_count = g_p2_hit10_anim_count;
    buf->p2_chain_points = g_p2_chain_points;
    buf->p2_chain_points_shown = g_p2_chain_points_shown;
    buf->p2_chain_points_shown2 = g_p2_chain_points_shown2;
    buf->p2_hits = g_p2_hits;
    buf->p2_hits_shown = g_p2_hits_shown;
    buf->p2_laser_hit_timer = g_p2_laser_hit_timer;
    buf->p2_laser_hit_step = g_p2_laser_hit_step;
    buf->boss_hit_decay_timer = g_boss_hit_decay_timer;
    buf->boss_hit_anim_count = g_boss_hit_anim_count;
    buf->boss_hits = g_boss_hits;
    buf->boss_hit_palette = (*(u16 *)&g_boss_hit_palette);
    buf->boss_hit_bonus_timer = g_boss_hit_bonus_timer;
    buf->boss_hit_bonus = g_boss_hit_bonus;
    buf->boss_score = g_boss_score;
    buf->boss_hp_bar_flags = (*(u16 *)&g_boss_hp_bar_flags);
    buf->p1_max_hits = g_p1_max_hits;
    buf->p2_max_hits = g_p2_max_hits;
    buf->p1_laser_hyper_timer = g_p1_laser_hyper_timer;
    buf->p2_laser_hyper_timer = g_p2_laser_hyper_timer;
    buf->p1_shot_hyper_timer = g_p1_shot_hyper_timer;
    buf->p2_shot_hyper_timer = g_p2_shot_hyper_timer;
    buf->p1_hyper_active = g_p1_hyper_active;
    buf->p2_hyper_active = g_p2_hyper_active;
    buf->p1_hyper_time = g_p1_hyper_time;
    buf->p2_hyper_time = g_p2_hyper_time;
    buf->p1_hyper_total = g_p1_hyper_total;
    buf->p2_hyper_total = g_p2_hyper_total;
    buf->p1_hyper_gauge = g_p1_hyper_gauge;
    buf->p2_hyper_gauge = g_p2_hyper_gauge;
    buf->p1_hyper_combo_decay = g_p1_hyper_combo_decay;
    buf->p2_hyper_combo_decay = g_p2_hyper_combo_decay;
    buf->hyper_text_slide = g_hyper_text_slide;
    buf->p1_hyper_level = g_p1_hyper_level;
    buf->p2_hyper_level = g_p2_hyper_level;
    buf->p1_hyper_in_effect = g_p1_hyper_in_effect;
    buf->p2_hyper_in_effect = g_p2_hyper_in_effect;
    buf->p1_hyper_items = g_p1_hyper_items;
    buf->p2_hyper_items = g_p2_hyper_items;
    buf->p1_hyper_items_pending = g_p1_hyper_items_pending;
    buf->p2_hyper_items_pending = g_p2_hyper_items_pending;
    buf->boss_hyper_wait = g_boss_hyper_wait;
    buf->hyper_hit_scratch = g_hyper_hit_scratch;
    buf->hyper_level_hit_scratch = g_hyper_level_hit_scratch;
    buf->boss_double_speed = g_boss_double_speed;
    buf->hyper_debug_check = g_hyper_debug_check;
    buf->score_panel_intro = g_score_panel_intro;
    buf->score_task_active = g_score_task_active;
    buf->p1_hyper_effect_sprite = g_p1_hyper_effect_sprite;
    buf->p2_hyper_effect_sprite = g_p2_hyper_effect_sprite;
    buf->p1_hyper_effect_frame = g_p1_hyper_effect_frame;
    buf->p2_hyper_effect_frame = g_p2_hyper_effect_frame;
    buf->p1_hyper_effect_flag = g_p1_hyper_effect_flag;
    buf->p2_hyper_effect_flag = g_p2_hyper_effect_flag;
    buf->p1_hyper_effect_delay = g_p1_hyper_effect_delay;
    buf->p2_hyper_effect_delay = g_p2_hyper_effect_delay;
}

extern s32 g_replay_pointer_not_found;

#ifdef DDPDOJ_PC
static u16 replay_halfword(const u8 *entry)
{
    return entry[0] | ((u16)entry[1] << 8);
}

static u32 replay_address(const u8 *entry)
{
    return ((u32)replay_halfword(entry) << 16) | replay_halfword(entry + 2);
}

static void replay_write_address(u8 *entry, u32 address, bool swapped)
{
    unsigned upper = swapped ? 2 : 0;
    unsigned lower = swapped ? 0 : 2;
    entry[upper] = (u8)(address >> 16);
    entry[upper + 1] = (u8)(address >> 24);
    entry[lower] = (u8)address;
    entry[lower + 1] = (u8)(address >> 8);
}

static void replay_write_offset(u8 *entry, u16 offset, u8 tag)
{
    entry[0] = (u8)offset;
    entry[1] = (u8)(offset >> 8);
    entry[2] = 0x99;
    entry[3] = tag;
}

static uintptr_t replay_table_address(const void *table, unsigned index)
{
    /* The tables contain native-width data or function pointers. */
    uintptr_t address;
    memcpy(&address, (const u8 *)table + index * sizeof(address), sizeof(address));
    return address;
}

static s32 pointer_to_table_index(u8 *entry, const void *table, s32 count)
{
    u32 slot = replay_address(entry);
    if (!slot) return -1;

    for (s32 index = 0; index < count; ++index) {
        if (slot == ARCADE_ADDRESS_ENCODE(replay_table_address(table, index))) {
            replay_write_offset(entry, index * 4, 0x80);
            return 1;
        }
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

static s32 pointer_to_block_offset(u8 *entry, const void *table, const s32 *sizes, s32 count)
{
    u32 slot = replay_address(entry);
    if (!slot) return -1;

    for (s32 index = 0; index < count; ++index) {
        u32 offset = slot - ARCADE_ADDRESS_ENCODE(replay_table_address(table, index));
        if ((offset & 1) == 0 && offset < (u32)sizes[index]) {
            /* The low byte is the offset in the block, the high byte the PS2 table index. */
            replay_write_offset(entry, (index * 4 << 8) | offset, 0x81);
            return 1;
        }
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

static s32 pointer_to_array_offset(u8 *entry, u8 *code, u32 count, u32 stride)
{
    (void)code;
    u32 address = replay_address(entry);
    if (!address) return -1;

    u32 offset = address - REPLAY_TEXT_PS2_BASE;
    if (offset < count * stride && offset % stride == 0) {
        replay_write_offset(entry, offset, 0x82);
        return 1;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

static s32 pointer_to_array_offset_swapped(u8 *entry, u8 *code, u32 count, u32 stride)
{
    u32 slot = ((u32)replay_halfword(entry + 2) << 16) | replay_halfword(entry);
    if (!slot) return -1;

    u32 offset = slot - ARCADE_ADDRESS_ENCODE(code);
    if (offset < count * stride && offset % stride == 0) {
        replay_write_offset(entry, offset, 0x83);
        return 1;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

extern void (*entity_draw_layer_routines[8])(void);
#else
s32 pointer_to_table_index(Reg32 *entry, Reg32 *table, s32 count) {
    Reg32 key;
    Reg32 cur;
    s32 offset;
    u8 *mark = &entry->b[2];

    key.h[1] = entry->h[0];
    key.h[0] = entry->h[1];
    if (key.w == 0) {
        return -1;
    }
    for (offset = 0; offset < count * 4; offset += 4) {
        cur.h[1] = table->h[1];
        cur.h[0] = table->h[0];
        if (cur.w == key.w) {
            entry->h[0] = offset;
            entry->b[3] = 0x80;
            *mark = 0x99;
            return 1;
        }
        table++;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

typedef union {
    u16 h[2];
    u32 w;
} HalfPair;


s32 pointer_to_block_offset(u16 *addr, u16 *starts, s32 *sizes, s32 count) {
    HalfPair target;
    HalfPair start;
    s32 i;
    s32 size;
    s32 j;
    u32 pos;

    u8 *hi = (u8 *)(addr + 1);

    target.h[1] = addr[0];
    target.h[0] = addr[1];
    if (target.w == 0) {
        return -1;
    }
    for (i = 0; i < count * 4; i += 4) {
        start.h[1] = starts[1];
        start.h[0] = starts[0];
        pos = start.w;
        size = *(s32 *)((u8 *)sizes + i);
        if (pos <= target.w && target.w < pos + size) {
            for (j = 0; j < size; j += 2) {
                if (pos == target.w) {
                    ((u8 *)addr)[1] = i;
                    ((u8 *)addr)[0] = j;
                    ((u8 *)addr)[3] = 0x81;
                    *hi = 0x99;
                    return 1;
                }
                pos += 2;
            }
        }
        starts += 2;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

s32 pointer_to_array_offset(Reg32 *entry, u8 *code, u32 count, u32 stride) {
    Reg32 key;
    u32 offset;
    u8 *mark = &entry->b[2];

    key.h[1] = entry->h[0];
    key.h[0] = entry->h[1];
    if (key.w == 0) {
        return -1;
    }
    for (offset = 0; offset < count * stride; offset += stride) {
        if ((u32)code == key.w) {
            entry->h[0] = offset;
            entry->b[3] = 0x82;
            *mark = 0x99;
            return 1;
        }
        code += stride;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

s32 pointer_to_array_offset_swapped(Reg32 *entry, u8 *code, u32 count, u32 stride) {
    Reg32 key;
    u32 offset;
    u8 *mark = &entry->b[2];

    key.h[0] = entry->h[0];
    key.h[1] = entry->h[1];
    if (key.w == 0) {
        return -1;
    }
    for (offset = 0; offset < count * stride; offset += stride) {
        if ((u32)code == key.w) {
            entry->h[0] = offset;
            entry->b[3] = 0x83;
            *mark = 0x99;
            return 1;
        }
        code += stride;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

extern u16 entity_draw_layer_routines[];
#endif
extern void *replay_targets_players[2];
extern void *replay_targets_lives[2];

void replay_snapshot_pointers_encode(u8 *base) {
    s32 off;
    u8 *p;
    u8 *q;
    s32 j;
    u8 *r;
    s32 k;
    u8 *t;
    s32 m;
    s32 n;

    for (off = 0; off < 0xC08; off += 0x2C) {
        p = base + off;
        pointer_to_table_index((void *)(p + 0x24), (void *)replay_targets_players, 2);
        pointer_to_table_index((void *)(p + 0x28), (void *)entity_draw_layer_routines, 6);
    }
    pointer_to_table_index((void *)(base + 0xCF0), (void *)replay_targets_option_style_a, 3);
    pointer_to_table_index((void *)(base + 0xD0A), (void *)replay_targets_option_style_a, 3);
    pointer_to_table_index((void *)(base + 0xD20), (void *)replay_targets_option_style_b, 3);
    pointer_to_table_index((void *)(base + 0xD32), (void *)replay_targets_option_style_c, 3);
    pointer_to_table_index((void *)(base + 0xD54), (void *)replay_targets_option_style_a, 3);
    pointer_to_table_index((void *)(base + 0xD6E), (void *)replay_targets_option_style_a, 3);
    pointer_to_table_index((void *)(base + 0xD84), (void *)replay_targets_option_style_b, 3);
    pointer_to_table_index((void *)(base + 0xD96), (void *)replay_targets_option_style_c, 3);
    for (off = 0; off < 0xD80; off += 0x30) {
        pointer_to_table_index((void *)(base + off + 0xDC0), (void *)replay_targets_shot_lists, 0x150);
    }
    for (j = 0; j < 0x510; j += 0x30) {
        q = base + j;
        pointer_to_table_index((void *)(q + 0x1B40), (void *)replay_targets_option_sprites, 0x2C);
        pointer_to_table_index((void *)(q + 0x1B4A), (void *)replay_targets_option_params_a, 5);
        pointer_to_block_offset((void *)(q + 0x1B4E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
        pointer_to_table_index((void *)(q + 0x2140), (void *)replay_targets_option_sprites, 0x2C);
        pointer_to_table_index((void *)(q + 0x214A), (void *)replay_targets_option_params_a, 5);
        pointer_to_block_offset((void *)(q + 0x214E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    }
    q = base + j;
    pointer_to_table_index((void *)(q + 0x1B40), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(q + 0x1B4A), (void *)replay_targets_option_params_a, 5);
    pointer_to_block_offset((void *)(q + 0x1B4E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    pointer_to_table_index((void *)(q + 0x2140), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(q + 0x214A), (void *)replay_targets_option_params_a, 5);
    pointer_to_block_offset((void *)(q + 0x214E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    for (k = 0x540; k < 0x5A0; k += 0x30) {
        r = base + k;
        pointer_to_block_offset((void *)(r + 0x1B40), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
        pointer_to_table_index((void *)(r + 0x1B4A), (void *)replay_targets_option_params_a, 5);
        pointer_to_block_offset((void *)(r + 0x1B4E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
        pointer_to_block_offset((void *)(r + 0x2140), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
        pointer_to_table_index((void *)(r + 0x214A), (void *)replay_targets_option_params_a, 5);
        pointer_to_block_offset((void *)(r + 0x214E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    }
    r = base + k;
    pointer_to_table_index((void *)(r + 0x1B40), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(r + 0x1B4A), (void *)replay_targets_option_params_a, 5);
    pointer_to_block_offset((void *)(r + 0x1B4E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    pointer_to_table_index((void *)(r + 0x2140), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(r + 0x214A), (void *)replay_targets_option_params_a, 5);
    pointer_to_block_offset((void *)(r + 0x214E), (void *)replay_blocks_option_params, (void *)replay_block_sizes_option_params, 0x18);
    r = base + (k + 0x30);
    pointer_to_table_index((void *)(r + 0x1B40), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(r + 0x1B4C), (void *)replay_targets_option_params_b, 0x14);
    pointer_to_table_index((void *)(r + 0x2140), (void *)replay_targets_option_sprites, 0x2C);
    pointer_to_table_index((void *)(r + 0x214C), (void *)replay_targets_option_params_b, 0x14);
    for (m = 0; m < 0x7E0; m += 0x30) {
        t = base + m + 0x27C0;
        if (pointer_to_table_index((void *)(t), (void *)replay_targets_bomb, 0x36) == 0 && pointer_to_block_offset((void *)(t), (void *)replay_blocks_bomb, (void *)replay_block_sizes_bomb, 6) != 0) {
            g_replay_pointer_not_found = 0;
        }
    }
    for (off = 0x7E0; off < 0x870; off += 0x30) {
        pointer_to_table_index((void *)(base + off + 0x27C0), (void *)replay_targets_bomb, 0x36);
    }
    pointer_to_block_offset((void *)&((ReplaySnapshot *)base)->weapon_levels[0].shot, (void *)replay_blocks_weapon_levels, (void *)replay_block_sizes_weapon_levels, 0xC);
    pointer_to_block_offset((void *)&((ReplaySnapshot *)base)->weapon_levels[0].option, (void *)replay_blocks_weapon_levels, (void *)replay_block_sizes_weapon_levels, 0xC);
    pointer_to_block_offset((void *)&((ReplaySnapshot *)base)->weapon_levels[1].shot, (void *)replay_blocks_weapon_levels, (void *)replay_block_sizes_weapon_levels, 0xC);
    pointer_to_block_offset((void *)&((ReplaySnapshot *)base)->weapon_levels[1].option, (void *)replay_blocks_weapon_levels, (void *)replay_block_sizes_weapon_levels, 0xC);
    pointer_to_array_offset_swapped((void *)(base + 0x318C), (void *)g_enemy_entities_second, 0x32, 0x20);
    pointer_to_table_index((void *)(base + 0x3226), (void *)replay_targets_lives, 2);
    pointer_to_table_index((void *)(base + 0x324A), (void *)replay_targets_lives, 2);
    for (n = 0; n < (s32)sizeof(ScoreDigitRow); n += (s32)sizeof(ScoreCell)) {
        pointer_to_array_offset((void *)SCORE_DIGIT_DESTINATION(((ReplaySnapshot *)base)->score_rows[0], n), (void *)((u16 *)g_text_layer.bytes), 0x800, 4);
        pointer_to_array_offset((void *)SCORE_DIGIT_DESTINATION(((ReplaySnapshot *)base)->score_rows[1], n), (void *)((u16 *)g_text_layer.bytes), 0x800, 4);
    }
}

#pragma push
#pragma opt_common_subs off


void replay_text_pointers_encode(ReplayStageStart *start)
{
    s32 offset = 0;

    do {
        pointer_to_array_offset((void *)SCORE_DIGIT_DESTINATION(start->score_rows[0], offset), g_text_layer.bytes, 0x800, 4);
        pointer_to_array_offset((void *)SCORE_DIGIT_DESTINATION(start->score_rows[1], offset), g_text_layer.bytes, 0x800, 4);
        offset += sizeof(ScoreCell);
    } while (offset < (s32)sizeof(ScoreDigitRow));
}
#pragma pop


void replay_file_pointers_encode(void *data) {
    ReplayPayload *recording = (ReplayPayload *)data;
#ifdef DDPDOJ_BONUS_FEATURES
    unsigned i;
#endif
    g_replay_pointer_not_found = 0;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        for (i = 0; i < BEE_PICKUP_COUNT; ++i) {
            u8 *slot = (u8 *)data + REPLAY_BEE_PICKUPS_OFFSET + i * PICKUP_SIZE;
            pointer_to_table_index((void *)(slot + 0x24), (void *)replay_targets_players, 2);
            pointer_to_table_index((void *)(slot + 0x28), (void *)entity_draw_layer_routines, 6);
        }
    }
#endif
    replay_snapshot_pointers_encode((u8 *)&recording->snapshot);
    replay_text_pointers_encode(&recording->stage_start);
    recording->checksum = replay_snapshot_checksum((u8 *)&recording->snapshot);
}

#ifdef DDPDOJ_PC
static s32 replay_decode_table(u8 *entry, const void *table, unsigned count,
                               const s32 *sizes, u8 op)
{
    if (entry[2] != 0x99) return -1;
    if (entry[3] != op) return 0;

    unsigned index_bytes = op == 0x81 ? entry[1] : replay_halfword(entry);
    unsigned index = index_bytes / 4;
    unsigned offset = op == 0x81 ? entry[0] : 0;
    /* Retail Super Replays 02, 06 and 07 use this PS2 alias for the hyper parameters. */
    if (table == replay_blocks_option_params && index_bytes == 20 * 4 && offset == 0x30) {
        index = 23;
        offset = 0;
    }
    if ((index_bytes & 3) != 0 || index >= count ||
        (sizes && ((offset & 1) != 0 || offset >= (unsigned)sizes[index]))) {
        g_replay_pointer_not_found = 1;
        return 0;
    }
    u32 slot = ARCADE_ADDRESS_ENCODE(replay_table_address(table, index) + offset);
    replay_write_address(entry, slot, false);
    return 1;
}

static s32 pointer_decode(u8 *entry, u16 *mem, s32 op)
{
    if (entry[2] != 0x99) return -1;
    if (entry[3] != op) return 0;

    u16 offset = replay_halfword(entry);
    if (op == 0x82 && offset < 0x2000 && (offset & 3) == 0) {
        replay_write_address(entry, REPLAY_TEXT_PS2_BASE + offset, false);
        return 1;
    }
    if (op == 0x83 && offset < 50 * sizeof(Entity) && offset % sizeof(Entity) == 0) {
        replay_write_address(entry, ARCADE_ADDRESS_ENCODE((u8 *)mem + offset), true);
        return 1;
    }
    g_replay_pointer_not_found = 1;
    return 0;
}

#define REPLAY_TABLE_DECODE(entry, table, count) replay_decode_table(entry, table, count, NULL, 0x80)
#define REPLAY_BLOCK_DECODE(entry, table, sizes, count) replay_decode_table(entry, table, count, sizes, 0x81)
#else
typedef union {
    u32 w;
    u16 h[2];
} Pair;

static inline void pointer_decode_read(u16 *dst, u16 *mem, s32 addr) {
    u16 value;

    if (addr != 0) {
        value = *(u16 *)((u8 *)mem + ((s16)addr & ~1));
    } else {
        value = *mem;
    }
    *dst = value;
}

s32 pointer_decode(u8 *entry, u16 *mem, s32 op) {
    Pair r;
    u8 *tag;
    u16 addr;
    u8 lo;
    s32 base;

    tag = entry + 2;
    if (*tag != 0x99) {
        return -1;
    }
    if (entry[3] != op) {
        return 0;
    }
    switch (op) {
    case 0x80:
        addr = *(u16 *)entry;
        pointer_decode_read(&r.h[0], mem, addr);
        pointer_decode_read(&r.h[1], mem, addr + 2);
        *(u16 *)entry = r.h[1];
        *(u16 *)tag = r.h[0];
        break;
    case 0x81:
        lo = entry[1];
        base = entry[0];
        pointer_decode_read(&r.h[0], mem, lo);
        pointer_decode_read(&r.h[1], mem, lo + 2);
        r.w += base;
        *(u16 *)entry = r.h[1];
        *(u16 *)tag = r.h[0];
        break;
    case 0x82:
        r.w = (u32)mem + *(u16 *)entry;
        *(u16 *)entry = r.h[1];
        *(u16 *)tag = r.h[0];
        break;
    case 0x83:
        r.w = (u32)mem + *(u16 *)entry;
        *(u16 *)entry = r.h[0];
        *(u16 *)tag = r.h[1];
        break;
    default:
        return 0;
    }
    return 1;
}


#define REPLAY_TABLE_DECODE(entry, table, count) pointer_decode(entry, (u16 *)(table), 0x80)
#define REPLAY_BLOCK_DECODE(entry, table, sizes, count) pointer_decode(entry, (u16 *)(table), 0x81)
#endif

void replay_snapshot_pointers_decode(u8 *base) {
    s32 off;
    u8 *p;
    u8 *q;
    s32 j;
    u8 *r;
    s32 k;
    u8 *t;
    s32 m;
    s32 n;

    for (off = 0; off < 0xC08; off += 0x2C) {
        p = base + off;
        REPLAY_TABLE_DECODE(p + 0x24, replay_targets_players, 0x2);
        REPLAY_TABLE_DECODE(p + 0x28, entity_draw_layer_routines, 0x6);
    }
    REPLAY_TABLE_DECODE(base + 0xCF0, replay_targets_option_style_a, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD0A, replay_targets_option_style_a, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD20, replay_targets_option_style_b, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD32, replay_targets_option_style_c, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD54, replay_targets_option_style_a, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD6E, replay_targets_option_style_a, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD84, replay_targets_option_style_b, 0x3);
    REPLAY_TABLE_DECODE(base + 0xD96, replay_targets_option_style_c, 0x3);
    for (off = 0; off < 0xD80; off += 0x30) {
        REPLAY_TABLE_DECODE(base + off + 0xDC0, replay_targets_shot_lists, 0x150);
    }
    for (j = 0; j < 0x510; j += 0x30) {
        q = base + j;
        REPLAY_TABLE_DECODE(q + 0x1B40, replay_targets_option_sprites, 0x2c);
        REPLAY_TABLE_DECODE(q + 0x1B4A, replay_targets_option_params_a, 0x5);
        REPLAY_BLOCK_DECODE(q + 0x1B4E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
        REPLAY_TABLE_DECODE(q + 0x2140, replay_targets_option_sprites, 0x2c);
        REPLAY_TABLE_DECODE(q + 0x214A, replay_targets_option_params_a, 0x5);
        REPLAY_BLOCK_DECODE(q + 0x214E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    }
    q = base + j;
    REPLAY_TABLE_DECODE(q + 0x1B40, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(q + 0x1B4A, replay_targets_option_params_a, 0x5);
    REPLAY_BLOCK_DECODE(q + 0x1B4E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    REPLAY_TABLE_DECODE(q + 0x2140, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(q + 0x214A, replay_targets_option_params_a, 0x5);
    REPLAY_BLOCK_DECODE(q + 0x214E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    for (k = 0x540; k < 0x5A0; k += 0x30) {
        r = base + k;
        REPLAY_BLOCK_DECODE(r + 0x1B40, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
        REPLAY_TABLE_DECODE(r + 0x1B4A, replay_targets_option_params_a, 0x5);
        REPLAY_BLOCK_DECODE(r + 0x1B4E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
        REPLAY_BLOCK_DECODE(r + 0x2140, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
        REPLAY_TABLE_DECODE(r + 0x214A, replay_targets_option_params_a, 0x5);
        REPLAY_BLOCK_DECODE(r + 0x214E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    }
    r = base + k;
    REPLAY_TABLE_DECODE(r + 0x1B40, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(r + 0x1B4A, replay_targets_option_params_a, 0x5);
    REPLAY_BLOCK_DECODE(r + 0x1B4E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    REPLAY_TABLE_DECODE(r + 0x2140, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(r + 0x214A, replay_targets_option_params_a, 0x5);
    REPLAY_BLOCK_DECODE(r + 0x214E, replay_blocks_option_params, replay_block_sizes_option_params, 0x18);
    r = base + (k + 0x30);
    REPLAY_TABLE_DECODE(r + 0x1B40, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(r + 0x1B4C, replay_targets_option_params_b, 0x14);
    REPLAY_TABLE_DECODE(r + 0x2140, replay_targets_option_sprites, 0x2c);
    REPLAY_TABLE_DECODE(r + 0x214C, replay_targets_option_params_b, 0x14);
    for (m = 0; m < 0x7E0; m += 0x30) {
        t = base + m + 0x27C0;
        REPLAY_TABLE_DECODE(t, replay_targets_bomb, 0x36);
        REPLAY_BLOCK_DECODE(t, replay_blocks_bomb, replay_block_sizes_bomb, 0x6);
    }
    for (off = 0x7E0; off < 0x870; off += 0x30) {
        REPLAY_TABLE_DECODE(base + off + 0x27C0, replay_targets_bomb, 0x36);
    }
    REPLAY_BLOCK_DECODE((u8 *)&((ReplaySnapshot *)base)->weapon_levels[0].shot, replay_blocks_weapon_levels, replay_block_sizes_weapon_levels, 0xc);
    REPLAY_BLOCK_DECODE((u8 *)&((ReplaySnapshot *)base)->weapon_levels[0].option, replay_blocks_weapon_levels, replay_block_sizes_weapon_levels, 0xc);
    REPLAY_BLOCK_DECODE((u8 *)&((ReplaySnapshot *)base)->weapon_levels[1].shot, replay_blocks_weapon_levels, replay_block_sizes_weapon_levels, 0xc);
    REPLAY_BLOCK_DECODE((u8 *)&((ReplaySnapshot *)base)->weapon_levels[1].option, replay_blocks_weapon_levels, replay_block_sizes_weapon_levels, 0xc);
    pointer_decode(base + 0x318C, ((u16 *)g_enemy_entities_second), 0x83);
    REPLAY_TABLE_DECODE(base + 0x3226, replay_targets_lives, 0x2);
    REPLAY_TABLE_DECODE(base + 0x324A, replay_targets_lives, 0x2);
    for (n = 0; n < (s32)sizeof(ScoreDigitRow); n += (s32)sizeof(ScoreCell)) {
        pointer_decode((u8 *)SCORE_DIGIT_DESTINATION(((ReplaySnapshot *)base)->score_rows[0], n), ((u16 *)g_text_layer.bytes), 0x82);
        pointer_decode((u8 *)SCORE_DIGIT_DESTINATION(((ReplaySnapshot *)base)->score_rows[1], n), ((u16 *)g_text_layer.bytes), 0x82);
    }
}


void replay_text_pointers_decode(ReplayStageStart *start)
{
    s32 offset = 0;

    do {
        pointer_decode(SCORE_DIGIT_DESTINATION(start->score_rows[0], offset), (void *)g_text_layer.bytes, 0x82);
        pointer_decode(SCORE_DIGIT_DESTINATION(start->score_rows[1], offset), (void *)g_text_layer.bytes, 0x82);
        offset += sizeof(ScoreCell);
    } while (offset < (s32)sizeof(ScoreDigitRow));
}

extern s32 g_replay_checksum;

#ifdef DDPDOJ_BONUS_FEATURES
static void replay_bee_pickups_decode(u8 *file) {
    unsigned i;
    if (!g_black_label_active) return;
    for (i = 0; i < BEE_PICKUP_COUNT; ++i) {
        u8 *slot = file + REPLAY_BEE_PICKUPS_OFFSET + i * PICKUP_SIZE;
        REPLAY_TABLE_DECODE(slot + 0x24, replay_targets_players, 2);
        REPLAY_TABLE_DECODE(slot + 0x28, entity_draw_layer_routines, 6);
    }
}
#endif

void replay_file_pointers_decode(void *data) {
    ReplayPayload *recording = (ReplayPayload *)data;
#ifdef DDPDOJ_BONUS_FEATURES
    replay_bee_pickups_decode((u8 *)recording);
#endif
    g_replay_checksum = replay_snapshot_checksum((u8 *)&recording->snapshot);
    replay_snapshot_pointers_decode((u8 *)&recording->snapshot);
    replay_text_pointers_decode(&recording->stage_start);
}


/* What the pointers of a saved state may aim at; they are stored as an index into these. */
void *replay_targets_players[2] = {
    g_player1.bytes,
    g_player2.bytes,
};

void *replay_targets_lives[2] = {
    &g_p1_lives,
    &g_p2_lives,
};

#ifndef DEATH_LABEL
/* Four empty tables that end the small data; nothing uses them. */
u16 replay_state_unused_a[4] = { 0, 0, 0, 0 };
u16 replay_state_unused_b[4] = { 0, 0, 0, 0 };
u16 replay_state_unused_c[4] = { 0, 0, 0, 0 };
u16 replay_state_unused_d[4] = { 0, 0, 0, 0 };
#endif

/* .sbss (the compiler lays these out in reverse) */
s32 g_replay_pointer_not_found;
