#ifndef DDPDOJ_CREDITS_ROLL_H
#define DDPDOJ_CREDITS_ROLL_H

#include "types.h"

/* State of the scrolling staff credits. */
typedef struct {
    /* 0x00 */ u16 script_offset; /* byte offset of the next line in the script */
    /* 0x02 */ u16 wait;          /* frames counted towards that line's delay */
    /* 0x04 */ u16 scroll_speed;  /* 1/64 pixel per frame; 0 once the last line has stopped the roll */
} CreditsRoll;

/* One entry of the script, 10 bytes. */
typedef struct {
    /* 0x00 */ u16 delay;         /* frames to wait before this line enters; 0xFFFF ends the script */
    /* 0x02 */ u16 x;
    /* 0x04 */ u16 small_font;
    /* 0x06 */ u16 text[2];
} CreditScriptLine;

typedef struct {
#ifdef DEATH_LABEL
    CreditScriptLine lines[40];
    u16 end;
    /* 0x192 */ u16 unused_192[7];
#else
    CreditScriptLine lines[35];
    u16 end;
#endif
} CreditRollScript;

extern CreditRollScript g_credits_script;
extern CreditsRoll g_credits_roll;
extern s16 g_ending_started;

void credits_roll_begin(void);
void credits_roll_update(void);

#endif
