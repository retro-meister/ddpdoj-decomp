#ifndef DDPDOJ_PLAYER_PALETTE_H
#define DDPDOJ_PLAYER_PALETTE_H

#include "game_address.h"

typedef struct {
    u16 slot;
    u16 unused_02; /* 0x02 */
    PackedGameAddress colors;
} StagePaletteEntry;

typedef struct {
    u16 initial_offsets[2];
    u32 retail_text_address;
    u16 offsets[20];
    StagePaletteEntry stage_colors[6];
} OptionOffsetsRecord;

extern OptionOffsetsRecord option_offsets;

typedef struct {
    StagePaletteEntry **stage_lists[5];
    u16 unused_14[6]; /* 0x14 on PS2 */
    u16 ship_slots[2][4];
    void *ship_palettes[4][4];
} PlayerPaletteTable;

extern StagePaletteEntry *stage_palette_lists[2];
extern PlayerPaletteTable player_palette_table;
extern s32 g_p1_ship_palette_override;
extern s32 g_p2_ship_palette_override;

#endif
