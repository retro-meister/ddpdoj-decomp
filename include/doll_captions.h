#ifndef DDPDOJ_DOLL_CAPTIONS_H
#define DDPDOJ_DOLL_CAPTIONS_H

#include "game_address.h"

typedef struct {
    u16 draw;
    u16 sprite;
} DollCaptionFrame;

typedef struct {
    u16 y;
    u16 x;
    u16 look;
    union {
        DollCaptionFrame still;
        PackedGameAddress sequence;
    } art;
    /* 0x0A */ u16 unused_0A[3];
} DollCaption;

typedef struct {
    PackedGameAddress entries[3];
    /* 0x0C */ u16 unused_0C[2];
} DollCaptionChoices;

typedef struct {
    DollCaptionChoices pages;
    DollCaptionChoices dolls[3];
} DollCaptionPages;

extern DollCaptionPages doll_caption_pages[2];
extern DollCaption doll_captions[2][3][3];
extern DollCaptionFrame doll_caption_frames[3][8];

#endif
