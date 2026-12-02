#ifndef DDPDOJ_RANKING_BOARD_H
#define DDPDOJ_RANKING_BOARD_H

#include "game_address.h"

enum { RANKING_PLACES = 5 };

typedef struct {
    u16 places[RANKING_PLACES];
    /* 0x0A */ u16 unused_0A[3];
} RankingColumn;

typedef union {
    s32 letters[RANKING_PLACES][3];
    s32 words[3 * RANKING_PLACES];
} RankingInitials;

typedef struct {
    u16 places[RANKING_PLACES];
    /* 0x0A */ u16 unused_0A[7];
} RankingLoopColumn;

typedef struct {
    RankingInitials names;
    /* 0x3C */ u32 unused_3C;
} RankingNameColumn;

typedef struct {
    s32 places[RANKING_PLACES];
    /* 0x14 */ u32 unused_14;
} RankingScoreColumn;

typedef struct {
    s32 places[RANKING_PLACES];
    /* 0x14 */ u32 unused_14[3];
} ActiveRankingScores;

typedef struct {
    u8 places[RANKING_PLACES][30];
    /* 0x96 */ u8 unused_96[2];
} RankingMessages;

typedef struct {
    u8 places[RANKING_PLACES][30];
    /* 0x96 */ u8 unused_96[10];
} StoredRankingMessages;

typedef struct {
    u16 loop, stage, ship_type, power_style, hits, continues;
    PackedGameAddress name;
} RankingCandidate;

extern StoredRankingMessages g_stored_ranking_messages;
extern RankingMessages g_death_label_ranking_messages;
extern RankingColumn g_stored_ranking_billions;
extern RankingColumn g_stored_ranking_continues;
extern RankingColumn g_stored_ranking_hits;
extern RankingColumn g_stored_ranking_power_styles;
extern RankingColumn g_stored_ranking_ship_types;
extern RankingColumn g_stored_ranking_stages;
extern RankingLoopColumn g_stored_ranking_loops;
extern RankingNameColumn g_stored_ranking_names;
extern RankingScoreColumn g_stored_ranking_scores;
extern RankingColumn g_death_label_ranking_billions;
extern RankingColumn g_death_label_ranking_continues;
extern RankingColumn g_death_label_ranking_hits;
extern RankingColumn g_death_label_ranking_power_styles;
extern RankingColumn g_death_label_ranking_ship_types;
extern RankingColumn g_death_label_ranking_stages;
extern RankingLoopColumn g_death_label_ranking_loops;
extern RankingNameColumn g_death_label_ranking_names;
extern RankingScoreColumn g_death_label_ranking_scores;
extern RankingColumn g_ranking_billions;
extern RankingColumn g_ranking_continues;
extern RankingColumn g_ranking_hits;
extern RankingColumn g_ranking_power_styles;
extern RankingColumn g_ranking_ship_types;
extern RankingColumn g_ranking_stages;
extern RankingLoopColumn g_ranking_loops;
extern RankingNameColumn g_ranking_names;
extern ActiveRankingScores g_ranking_scores;
extern RankingCandidate g_p1_rank_candidate, g_p2_rank_candidate;

typedef struct {
    union {
        u32 word;
        struct {
            /* 0x00 */ u16 unread_00;
            /* 0x02 */ u16 unused_02;
        } halves;
    } entry;
    u32 fade_handle;
    u16 display_frames;
    /* 0x0A */ u16 unused_0A;
    u16 phase;
    /* 0x0E */ u16 unused_0E;
} RankingScreen;

#ifdef DDPDOJ_PC
#define RANKING_SCREEN_SECTION
_Static_assert(sizeof(RankingScreen) == 16, "ranking screen state size");
#else
#define RANKING_SCREEN_SECTION __attribute__((section(".sbss"), aligned(4)))
#endif
extern RankingScreen g_ranking_screen RANKING_SCREEN_SECTION;

#endif
