#ifndef DDPDOJ_SCORE_CELL_H
#define DDPDOJ_SCORE_CELL_H

#include "types.h"

/* The HUD writes tile to destination + 2 and attributes to destination. */
typedef struct {
    u16 dirty;
    u16 destination[2];
    u16 tile;
    u16 attributes;
} ScoreCell;

typedef u8 ScoreDestinationSpan[9 * sizeof(ScoreCell) - sizeof(u16)];

typedef union {
    ScoreCell digits[9];
    u8 bytes[9 * sizeof(ScoreCell)];
    struct {
        u16 first_dirty;
        ScoreDestinationSpan from_first_destination;
    } scan;
} ScoreDigitRow;

/* Replay relocation visits the destination words at ten-byte intervals. */
#define SCORE_DIGIT_DESTINATION(row, byte_offset) \
    (&(*(ScoreDestinationSpan *)(row).digits[0].destination)[byte_offset])

typedef struct {
    union {
        ScoreDigitRow players[2];
        struct {
            u8 p1[sizeof(ScoreDigitRow)];
            u8 p2[sizeof(ScoreDigitRow)];
        } bytes;
    } rows;
    /* 0xB4 */ u8 unused_B4[12];
} ScoreDisplay;

extern ScoreDisplay g_score_display;

void p1_score_cells_mark(void);
void p2_score_cells_mark(void);

typedef struct {
    union {
        ScoreCell players[2];
        struct {
            u8 p1[sizeof(ScoreCell)];
            u8 p2[sizeof(ScoreCell)];
        } bytes;
    } pair;
    /* 0x14 */ u8 unused_14[12];
} ExtraScoreCells;

extern ExtraScoreCells g_extra_score_cells;

#endif
