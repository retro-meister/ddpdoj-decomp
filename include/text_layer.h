#ifndef DDPDOJ_TEXT_LAYER_H
#define DDPDOJ_TEXT_LAYER_H

#include "types.h"

typedef struct {
    u16 attributes;
    u16 tile;
} TextLayerCell;

typedef union {
    TextLayerCell rows[32][64];
    u32 words[32 * 64];
    u8 bytes[32 * 64 * sizeof(TextLayerCell)];
} TextLayer;

typedef union {
    u32 rows[64][64];
    u8 bytes[64 * 64 * sizeof(u32)];
} BackgroundTileMap;

extern BackgroundTileMap g_bg_layer;
extern TextLayer g_text_layer;

#endif
