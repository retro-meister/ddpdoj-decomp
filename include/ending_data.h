#ifndef DDPDOJ_ENDING_DATA_H
#define DDPDOJ_ENDING_DATA_H

#include "common.h"
#include "game_address.h"
#include "fade.h"

#define ENDING_PAGE_END ((u8 *)-1)

/* The task stores its page cursor in units of four bytes, on both platforms. */
#define ENDING_POINTER_OFFSET(bytes) ((bytes) * (sizeof(void *) / 4))

#ifdef DDPDOJ_PC
static inline u32 ending_page_word(u8 **slot)
{
    return *slot == ENDING_PAGE_END ? (u32)-1 : ARCADE_ADDRESS_ENCODE(*slot);
}
#define ENDING_PAGE_WORD(slot) ending_page_word((u8 **)(slot))
#else
#define ENDING_PAGE_WORD(slot) (*(u32 *)(slot))
#endif

typedef union {
    u16 pair;
    struct { u8 interval, remaining; } frames;
} EndingDelay;

typedef struct {
    /* 0x00 */ u16 unused_00[3];
    u16 phase;
    u16 mode;
    /* 0x0A */ u16 unused_0A;
    u16 page_offset;
    u16 doll;
    u16 player_count;
    u16 player_index;
    PackedGameAddress choice_fade;
    PackedGameAddress read_pressed;
    u16 text_offset;
    EndingDelay glyph_delay;
    u16 pause_frames;
    /* 0x22 */ u16 unused_22;
    u32 text_fade;
    Reg32 glyph_position;
    u16 picture;
    u16 picture_phase;
    u16 requested_picture;
    u16 palette_group;
    u32 picture_fade;
    u16 loop_choice;
    u16 choice_frames;
    u16 finish_phase;
    EndingDelay picture_delay;
    u16 picture_frame;
    /* 0x42 */ u16 unused_42;
} EndingSequence;

typedef struct {
    EndingSequence sequence;
    /* 0x44 */ u8 unused_44[12];
} EndingStorage;

extern EndingStorage g_ending;

typedef struct {
    u16 count;
    FadeToBlackRun run;
    /* 0x0A */ u16 unused_0A[3];
} EndingTextBlackFade;

typedef struct {
    TwoPaletteFade *groups[6];
    EndingTextBlackFade text_fades[5];
    /* PS2 0x68 */ u16 unused_68[4];
} EndingPictureFades;

typedef struct {
    EndingTextBlackFade *fades[8];
    u8 text[0x270];
    u8 *doll_a_pages[8];
    u8 *doll_b_pages[8];
    u8 *doll_c_pages[6];
    u8 **dolls[6];
} EndingCommonData;

/* Each of these page lists precedes the text for the next ending. */
typedef struct {
    u8 *pages[12];
    u8 text[832];
} EndingDollBData;

typedef struct {
    u8 *pages[8];
    u8 text[592];
} EndingDollCData;

extern u16 ending_glyph_grayscale[32];
extern ThreePaletteFade ending_initial_palette_fade;
extern TwoPaletteFade ending_picture_palette_fades[5];
extern EndingPictureBlackFade ending_choice_exit_fade;

extern EndingPictureFades ending_picture_fades;
extern EndingCommonData ending_common;
extern EndingDollBData ending_doll_b;
extern EndingDollCData ending_doll_c;

#endif
