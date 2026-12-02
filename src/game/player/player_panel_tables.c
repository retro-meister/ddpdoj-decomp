/* Tables of the player panel. */
#include "player_palette.h"

extern u16 ship_body_palettes[4][32];
extern u16 ship_shot_palettes[2][32];
extern u16 ship_shared_slot_palettes[2][32];
extern u16 player_panel_palettes[4][16];

PlayerPaletteTable player_palette_table = {
    { stage_palette_lists, stage_palette_lists, stage_palette_lists, stage_palette_lists, stage_palette_lists },
    { 0 },
    { { 0, 2, 4, 9 }, { 1, 3, 4, 10 } },
    {
        { ship_body_palettes[0], ship_shot_palettes[0], ship_shared_slot_palettes[0], player_panel_palettes[0] },
        { ship_body_palettes[1], ship_shot_palettes[1], ship_shared_slot_palettes[1], player_panel_palettes[2] },
        { ship_body_palettes[2], ship_shot_palettes[0], ship_shared_slot_palettes[0], player_panel_palettes[1] },
        { ship_body_palettes[3], ship_shot_palettes[1], ship_shared_slot_palettes[1], player_panel_palettes[3] },
    },
};
