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

typedef struct {
    u16 y;
    u16 x;
    u16 look;
    PackedGameAddress frames;
} DollPreviewPiece;

typedef struct {
    DollPreviewPiece piece;
    u16 end_position[2];
    /* 0x0E */ u16 unused_0E;
} DollSinglePreview;

typedef struct {
    DollPreviewPiece pieces[2];
    u16 end_position[2];
} DollPairPreview;

typedef struct {
    DollSinglePreview p1_single[2];
    DollPairPreview p1_pair;
    DollSinglePreview p2_single[2];
    /* 0x58 */ u16 unused_58[4];
    DollPairPreview p2_pair;
    /* 0x78 */ u16 unused_78[4];
} DollAttackPreviews;

extern DollCaptionChoices doll_preview_choices[2];
extern DollAttackPreviews doll_attack_previews;
extern DollCaptionFrame doll_attack_frames[4][8];

#endif
