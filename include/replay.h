#ifndef DDPDOJ_REPLAY_H
#define DDPDOJ_REPLAY_H

#include "types.h"

typedef struct {
    u8 month, day, hour, minute, second;
    u8 stage_reached;
    /* 0x06 */ u8 other_06[2];
} ReplaySession;

extern ReplaySession g_session_date;
typedef union {
    ReplaySession session;
    u8 bytes[sizeof(ReplaySession)];
} ReplaySessionId;

extern ReplaySessionId g_loaded_replay_id;

/* What a replay starts from: ships, difficulty and the state of the run at the recorded stage. 0x42 bytes. */
typedef struct {
    /* 0x00 */ u16 status;
    /* 0x02 */ u16 p1_type;
    /* 0x04 */ u16 p1_doll;
    /* 0x06 */ u16 p2_type;
    /* 0x08 */ u16 p2_doll;
    /* 0x0A */ u16 difficulty;
    /* 0x0C */ u16 round;
    /* 0x0E */ u16 stage;
    /* 0x10 */ u16 laser_level;
    /* 0x12 */ u16 shot_level;
    /* 0x14 */ u16 max_bomb;
    /* 0x16 */ u16 stock_bomb;
    /* 0x18 */ u16 start;
    /* 0x1A */ u16 death;
    /* 0x1C */ u16 hyper_stock;
    /* 0x1E */ u16 hyper_gauge;
    /* 0x20 */ u16 rank;
    /* 0x22 */ u16 custom_rank;
    /* 0x24 */ u16 bullet;
    /* 0x26 */ u16 ship_stock;
    /* 0x28 */ u16 extend;
    /* 0x2A */ u16 hyper_active;
    /* 0x2C */ u16 hyper_time_percent;
    /* 0x2E */ u16 maximum_level;
    /* 0x30 */ u16 maximum_multiplier;
    /* 0x32 */ u16 hyper_uses;
    /* 0x34 */ u16 dropped_powerups;
    /* 0x36 */ u16 format_version;
    /* 0x38 */ ReplaySession session;
    /* 0x40 */ u16 other_40;
} ReplayHeader;

enum { REPLAY_SESSION_OFFSET = 0x38 };

typedef char ReplayHeaderSizeCheck[sizeof(ReplayHeader) == 0x42 ? 1 : -1];

extern ReplayHeader g_replay_header;       /* of the replay being recorded or played */
extern ReplayHeader g_replay_header_saved; /* copy taken when recording starts */

extern ReplayHeader g_replay_file_headers[];

typedef struct {
    ReplayHeader header;
    /* 0x42 */ u8 other_42[0x400 - sizeof(ReplayHeader)];
} ReplayCardSlot;

extern ReplayCardSlot g_card_replay_slots[];
extern s32 g_card_file_read_ok[];

void replay_header_print(ReplayHeader *header);
void replay_header_clear(void);
void replay_header_save(void);
void replay_header_apply(void);

#endif
