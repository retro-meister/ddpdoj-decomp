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

extern TextLayer g_text_layer;

#endif
