/* Global variables of the scoring unit. They lie in a block apart from the unit's own, and one object file can
   place only one block of a section in our link, so they are defined here. */
#include "common.h"
#include "score_cell.h"
#include "ranking_board.h"

/* .sbss (the compiler lays these out in reverse) */
u32 g_p1_score;
u32 g_p2_score;
s32 g_high_score;
u16 g_p1_score_billions __attribute__((aligned(4)));
u16 g_p2_score_billions __attribute__((aligned(4)));
u16 g_high_score_billions __attribute__((aligned(4)));
u16 g_p1_score_digits __attribute__((aligned(4)));
u16 g_high_score_digits __attribute__((aligned(4)));
u16 g_p2_score_digits;
u32 g_p1_score_saved;
u32 g_p2_score_saved;
u16 g_p1_score_billions_saved __attribute__((aligned(4)));
u16 g_p2_score_billions_saved;
s32 g_p1_extend_score;
s32 g_p2_extend_score;
u16 g_p1_extend_setting __attribute__((aligned(4)));
u16 g_p2_extend_setting;
s32 g_p1_extend_table;
s32 g_p2_extend_table;
s32 g_p1_score_pending;
s32 g_p2_score_pending;
s32 g_score_check_scratch;
u16 g_score_check_billions __attribute__((aligned(4)));
u8 g_p1_score_panel_flags __attribute__((aligned(4)));
u8 g_p2_score_panel_flags __attribute__((aligned(4)));
u16 g_hyper_text_anim_delay __attribute__((aligned(4)));
u16 g_hyper_text_anim_frame;
s32 g_hyper_text_anim_sprite;
u16 g_maximum_text_anim_delay __attribute__((aligned(4)));
u16 g_maximum_text_anim_frame;
s32 g_maximum_text_anim_sprite;
u16 g_max_level_display_timer;
s32 g_score_scratch;
u16 g_p1_combo_at_bomb __attribute__((aligned(4)));
u16 g_p2_combo_at_bomb __attribute__((aligned(4)));
u16 g_max_combo_time __attribute__((aligned(4)));
u16 g_boss_hit_carry __attribute__((aligned(4)));
u16 g_score_player_flag;
s32 g_p1_chain_first_score;
s32 g_p1_chain_first_score_shown;
u16 g_p1_combo_timer __attribute__((aligned(4)));
s16 g_p1_chain_points_display_timer __attribute__((aligned(4)));
u16 g_p1_hit_display_timer __attribute__((aligned(4)));
u16 g_p1_combo_break_color_timer __attribute__((aligned(4)));
s16 g_p1_hit10_display_timer __attribute__((aligned(4)));
u16 g_p1_hit10_color_timer __attribute__((aligned(4)));
u16 g_p1_hit10_anim_count;
s32 g_p1_chain_points;
s32 g_p1_chain_points_shown;
s32 g_p1_chain_points_shown2;
u16 g_p1_hits __attribute__((aligned(4)));
u16 g_p1_hits_shown __attribute__((aligned(4)));
u16 g_p1_laser_hit_timer __attribute__((aligned(4)));
u16 g_p1_laser_hit_step;
s32 g_p2_chain_first_score;
s32 g_p2_chain_first_score_shown;
u16 g_p2_combo_timer __attribute__((aligned(4)));
s16 g_p2_chain_points_display_timer __attribute__((aligned(4)));
u16 g_p2_hit_display_timer __attribute__((aligned(4)));
u16 g_p2_combo_break_color_timer __attribute__((aligned(4)));
s16 g_p2_hit10_display_timer __attribute__((aligned(4)));
u16 g_p2_hit10_color_timer __attribute__((aligned(4)));
u16 g_p2_hit10_anim_count;
s32 g_p2_chain_points;
s32 g_p2_chain_points_shown;
s32 g_p2_chain_points_shown2;
u16 g_p2_hits __attribute__((aligned(4)));
u16 g_p2_hits_shown __attribute__((aligned(4)));
u16 g_p2_laser_hit_timer __attribute__((aligned(4)));
u16 g_p2_laser_hit_step __attribute__((aligned(4)));
u16 g_boss_hit_decay_timer __attribute__((aligned(4)));
u16 g_boss_hit_anim_count __attribute__((aligned(4)));
u16 g_boss_hits __attribute__((aligned(4)));
s16 g_boss_hit_palette __attribute__((aligned(4)));
u16 g_boss_hit_bonus_timer;
s32 g_boss_hit_bonus;
s32 g_boss_score;
#ifdef DDPDOJ_PC
u16 pc_boss_bar_flags;
#else
u8 g_boss_bar_flags;
s8 g_boss_hp_bar_flags __attribute__((aligned(4)));
#endif
u16 g_boss_hp_bar_move_count __attribute__((aligned(4)));
u16 g_lives_display_move_y __attribute__((aligned(4)));
u16 g_lives_display_move_x;
s32 g_boss_hp_unit;
u8 *g_boss_hp;
u16 g_boss_near_death __attribute__((aligned(4)));
u16 g_boss_explosion_flash __attribute__((aligned(4)));
u16 g_p1_max_hits __attribute__((aligned(4)));
u16 g_p2_max_hits __attribute__((aligned(4)));
u16 g_p1_laser_hyper_timer __attribute__((aligned(4)));
u16 g_p2_laser_hyper_timer __attribute__((aligned(4)));
u16 g_p1_shot_hyper_timer __attribute__((aligned(4)));
u16 g_p2_shot_hyper_timer __attribute__((aligned(4)));
u16 g_p1_hyper_active __attribute__((aligned(4)));
u16 g_p2_hyper_active __attribute__((aligned(4)));
u16 g_p1_hyper_time __attribute__((aligned(4)));
u16 g_p2_hyper_time __attribute__((aligned(4)));
u16 g_p1_hyper_total __attribute__((aligned(4)));
u16 g_p2_hyper_total __attribute__((aligned(4)));
u16 g_p1_hyper_gauge __attribute__((aligned(4)));
u16 g_p2_hyper_gauge __attribute__((aligned(4)));
u16 g_p1_hyper_combo_decay __attribute__((aligned(4)));
u16 g_p2_hyper_combo_decay __attribute__((aligned(4)));
u16 g_hyper_text_slide __attribute__((aligned(4)));
u16 g_p1_hyper_level __attribute__((aligned(4)));
u16 g_p2_hyper_level __attribute__((aligned(4)));
u16 g_p1_hyper_in_effect __attribute__((aligned(4)));
u16 g_p2_hyper_in_effect __attribute__((aligned(4)));
u16 g_p1_hyper_items __attribute__((aligned(4)));
u16 g_p2_hyper_items __attribute__((aligned(4)));
u16 g_p1_hyper_items_pending __attribute__((aligned(4)));
u16 g_p2_hyper_items_pending __attribute__((aligned(4)));
u16 g_boss_hyper_wait __attribute__((aligned(4)));
u16 g_hyper_hit_scratch __attribute__((aligned(4)));
u16 g_hyper_level_hit_scratch __attribute__((aligned(4)));
u16 g_boss_double_speed __attribute__((aligned(4)));
u16 g_hyper_debug_check __attribute__((aligned(4)));
u16 g_score_panel_intro __attribute__((aligned(4)));
u16 g_score_task_active;
s32 g_p1_hyper_effect_sprite;
s32 g_p2_hyper_effect_sprite;
u16 g_p1_hyper_effect_frame __attribute__((aligned(4)));
u16 g_p2_hyper_effect_frame __attribute__((aligned(4)));
u16 g_p1_hyper_effect_flag __attribute__((aligned(4)));
u16 g_p2_hyper_effect_flag __attribute__((aligned(4)));
u16 g_p1_hyper_effect_delay __attribute__((aligned(4)));
u16 g_p2_hyper_effect_delay __attribute__((aligned(4)));

/* .bss (the compiler lays these out in reverse) */
RankingCandidate g_p1_rank_candidate;
RankingCandidate g_p2_rank_candidate;
ActiveRankingScores g_ranking_scores __attribute__((aligned(4)));
RankingNameColumn g_ranking_names __attribute__((aligned(4)));
RankingLoopColumn g_ranking_loops __attribute__((aligned(4)));
RankingColumn g_ranking_stages __attribute__((aligned(4)));
RankingColumn g_ranking_ship_types __attribute__((aligned(4)));
RankingColumn g_ranking_power_styles __attribute__((aligned(4)));
RankingColumn g_ranking_hits __attribute__((aligned(4)));
RankingColumn g_ranking_continues __attribute__((aligned(4)));
RankingColumn g_ranking_billions __attribute__((aligned(4)));
RankingScoreColumn g_death_label_ranking_scores __attribute__((aligned(4)));
RankingNameColumn g_death_label_ranking_names __attribute__((aligned(4)));
RankingLoopColumn g_death_label_ranking_loops __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_stages __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_ship_types __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_power_styles __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_hits __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_continues __attribute__((aligned(4)));
RankingColumn g_death_label_ranking_billions __attribute__((aligned(4)));
RankingScoreColumn g_stored_ranking_scores __attribute__((aligned(4)));
RankingNameColumn g_stored_ranking_names __attribute__((aligned(4)));
RankingLoopColumn g_stored_ranking_loops __attribute__((aligned(4)));
RankingColumn g_stored_ranking_stages __attribute__((aligned(4)));
RankingColumn g_stored_ranking_ship_types __attribute__((aligned(4)));
RankingColumn g_stored_ranking_power_styles __attribute__((aligned(4)));
RankingColumn g_stored_ranking_hits __attribute__((aligned(4)));
RankingColumn g_stored_ranking_continues __attribute__((aligned(4)));
RankingColumn g_stored_ranking_billions __attribute__((aligned(4)));
RankingMessages g_death_label_ranking_messages __attribute__((aligned(4)));
StoredRankingMessages g_stored_ranking_messages __attribute__((aligned(16)));
u8 scores_reset_buffer[80];
ScoreDisplay g_score_display;
ExtraScoreCells g_extra_score_cells;
s32 g_p1_position_trail[16];
s32 g_p2_position_trail[16];

#ifdef DDPDOJ_PC
#include "pc_data_alias.h"

PC_DATA_ALIAS(g_boss_hp_bar_flags, pc_boss_bar_flags, 0);
PC_DATA_ALIAS(g_boss_bar_flags, pc_boss_bar_flags, 1);

PC_DATA_ALIAS(g_p1_score_pending_as_u8, g_p1_score_pending, 0x0);
PC_DATA_ALIAS(g_p2_score_pending_as_u8, g_p2_score_pending, 0x0);

PC_DATA_ALIAS(D_0028E579, g_p2_hyper_effect_delay, 1);
PC_DATA_ALIAS(D_0028E57D, g_p1_hyper_effect_delay, 1);
PC_DATA_ALIAS(D_0028E5D9, g_p2_hyper_combo_decay, 1);
PC_DATA_ALIAS(D_0028E5DD, g_p1_hyper_combo_decay, 1);
PC_DATA_ALIAS(D_0028E61D, g_boss_near_death, 1);
PC_DATA_ALIAS(D_0028E705, g_hyper_text_anim_delay, 1);
#endif

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

_Static_assert(sizeof(ScoreDigitRow) == 90, "score digit row size");
_Static_assert(sizeof(ScoreDisplay) == 192, "score display storage size");

_Static_assert(sizeof(ScoreCell) == 10, "score cell size");
_Static_assert(offsetof(ScoreCell, tile) == 6, "score cell tile offset");
_Static_assert(offsetof(ScoreCell, attributes) == 8, "score cell attributes offset");
_Static_assert(offsetof(ExtraScoreCells, unused_14) == 20, "extra score cell pair size");
_Static_assert(sizeof(ExtraScoreCells) == 32, "extra score cell storage size");

_Static_assert(sizeof(RankingCandidate) == 16, "ranking candidate size");
_Static_assert(sizeof(RankingScoreColumn) == 24, "ranking score span");
_Static_assert(sizeof(RankingNameColumn) == 64, "ranking name span");
_Static_assert(sizeof(RankingColumn) == 16 && sizeof(RankingLoopColumn) == 24, "ranking detail spans");
_Static_assert(sizeof(ActiveRankingScores) == 32, "active ranking score span");
_Static_assert(sizeof(RankingMessages) == 152 && sizeof(StoredRankingMessages) == 160, "ranking message spans");

const PcFrameRegion pc_score_cells_regions[] = {
    PC_FRAME_REGION(g_score_display),
#ifdef DEATH_LABEL
    PC_FRAME_REGION(g_extra_score_cells.pair.players),
#else
    PC_FRAME_REGION(g_extra_score_cells),
#endif
    PC_FRAME_REGION(g_p1_rank_candidate),
    PC_FRAME_REGION(g_p2_rank_candidate),
    /* Save slots keep the original score, name and detail spans in this order. */
    PC_FRAME_REGION(g_ranking_scores),
    PC_FRAME_REGION(g_ranking_names),
    PC_FRAME_REGION(g_stored_ranking_scores),
    PC_FRAME_REGION(g_death_label_ranking_billions),
    PC_FRAME_REGION(g_death_label_ranking_continues),
    PC_FRAME_REGION(g_death_label_ranking_hits),
    PC_FRAME_REGION(g_death_label_ranking_power_styles),
    PC_FRAME_REGION(g_death_label_ranking_ship_types),
    PC_FRAME_REGION(g_death_label_ranking_stages),
    PC_FRAME_REGION(g_death_label_ranking_loops),
    PC_FRAME_REGION(g_stored_ranking_names),
    PC_FRAME_REGION(g_death_label_ranking_scores),
    PC_FRAME_REGION(g_ranking_billions),
    PC_FRAME_REGION(g_ranking_continues),
    PC_FRAME_REGION(g_ranking_hits),
    PC_FRAME_REGION(g_ranking_power_styles),
    PC_FRAME_REGION(g_ranking_ship_types),
    PC_FRAME_REGION(g_ranking_stages),
    PC_FRAME_REGION(g_ranking_loops),
    PC_FRAME_REGION(g_death_label_ranking_names),
    PC_FRAME_REGION(g_stored_ranking_messages),
    PC_FRAME_REGION(g_death_label_ranking_messages),
    PC_FRAME_REGION(g_stored_ranking_billions),
    PC_FRAME_REGION(g_stored_ranking_continues),
    PC_FRAME_REGION(g_stored_ranking_hits),
    PC_FRAME_REGION(g_stored_ranking_power_styles),
    PC_FRAME_REGION(g_stored_ranking_ship_types),
    PC_FRAME_REGION(g_stored_ranking_stages),
    PC_FRAME_REGION(g_stored_ranking_loops),
    PC_FRAME_REGION(scores_reset_buffer),
    { NULL, 0 },
};
#endif
