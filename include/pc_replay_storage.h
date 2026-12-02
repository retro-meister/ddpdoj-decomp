#ifndef DDPDOJ_PC_REPLAY_STORAGE_H
#define DDPDOJ_PC_REPLAY_STORAGE_H

#include "replay_recording.h"
#include "types.h"

/* Score cells embed text addresses from the corresponding PS2 executable. */
#ifdef DEATH_LABEL
#define REPLAY_TEXT_PS2_BASE 0x2faed0u
#else
#define REPLAY_TEXT_PS2_BASE 0x2b4d50u
#endif

enum {
    PC_REPLAY_FILE_SIZE = 0x202E8,
    PC_REPLAY_CARD_SIZE = 0x206EC,
    PC_REPLAY_STORAGE_SIZE = 0x202F0,
    PC_REPLAY_BODY_OFFSET = 0x400,
};

extern u8 g_replay_file_loaded[PC_REPLAY_CARD_SIZE];

#define D_006A4C00 (g_replay_file_loaded + PC_REPLAY_BODY_OFFSET)

#endif
