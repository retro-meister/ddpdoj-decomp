/* Tables of the staff credits. */
#include "common.h"
#include "credits_roll.h"

#ifdef DEATH_LABEL
char credits_text_01[16] = "PRODUCER";

char credits_text_02[16] = "Kenichi Takano";

char credits_text_03[16] = "DIRECTOR";

char credits_text_04[16] = "Tsuneki Ikeda";

char credits_text_05[24] = "CHIEF PROGRAMMER";

char credits_text_07[14] = "PROGRAMMER";

char credits_text_08[32] = "Takashi Ichimura";

char credits_text_25[16] = "Satoshi Kouyama";

char credits_text_09[16] = "CHIEF DESIGNER";

char credits_text_10[32] = "Akira Wakabayashi";

char credits_text_11[24] = "CHARACTER DESIGNER";

char credits_text_12[14] = "Shohei Satoh";

char credits_text_13[24] = "MECHANIC DESIGNER";

char credits_text_15[14] = "Kengo Arai";

u8 credits_text_16[15] = "Hiroyuki Tanaka";

char credits_text_17[32] = "BACKGROUND DESIGNER";

char credits_text_20[16] = "MUSIC PRODUCER";

char credits_text_22[16] = "MUSIC COMPOSER";

char credits_text_23[16] = "Manabu Namiki";

char credits_text_26[16] = "SUPER ADVISER";

char credits_text_27[16] = "Junya Inoue";

char credits_text_28[16] = "SPECIAL ASSIST";

char credits_text_29[24] = "Toshiaki Tomizawa";

char credits_publishing[14] = " PUBLISHING";

char credits_and[14] = "     AND";

char credits_distribution[14] = "DISTRIBUTION";

char credits_publisher_by[14] = "     BY";

char credits_arika[16] = "ARIKA CO.,LTD.";

char credits_development_year[16] = "2002 DEVELOPER";

char credits_developer_by[16] = "      BY      ";

char credits_cave[16] = "     CAVE     ";

char credits_text_24[24] = "KING OF DEBUGGER";

char credits_text_30[14] = "Yasushi Imai";

CreditRollScript g_credits_script = {
    {
        {0x0010, 0x0E00, 0, {0x0003, 0x0004}},
        {0x0080, 0x0C00, 1, {0x0008, 0x0009}},
        {0x0030, 0x0E00, 1, {0x000D, 0x000E}},
        {0x0080, 0x0C00, 1, {0x0012, 0x0013}},
        {0x0030, 0x0E00, 1, {0x0017, 0x0018}},
        {0x0080, 0x0C00, 1, {0x001C, 0x001D}},
        {0x0030, 0x0E00, 1, {0x0021, 0x0022}},
        {0x0080, 0x0C00, 1, {0x0026, 0x0027}},
        {0x0030, 0x0E00, 1, {0x002B, 0x002C}},
        {0x0080, 0x0C00, 1, {0x0030, 0x0031}},
        {0x0030, 0x0E00, 1, {0x0035, 0x0036}},
        {0x0080, 0x0C00, 1, {0x003A, 0x003B}},
        {0x0030, 0x0E00, 1, {0x003F, 0x0040}},
        {0x0080, 0x0C00, 1, {0x0044, 0x0045}},
        {0x0030, 0x0E00, 1, {0x0049, 0x004A}},
        {0x0020, 0x0E00, 1, {0x004E, 0x004F}},
        {0x0020, 0x0E00, 1, {0x0053, 0x0054}},
        {0x0080, 0x0C00, 1, {0x0058, 0x0059}},
        {0x0030, 0x0E00, 1, {0x005D, 0x005E}},
        {0x0020, 0x0E00, 1, {0x0062, 0x0063}},
        {0x0080, 0x0C00, 1, {0x0067, 0x0068}},
        {0x0030, 0x0E00, 1, {0x006C, 0x006D}},
        {0x0080, 0x0C00, 1, {0x0071, 0x0072}},
        {0x0030, 0x0E00, 1, {0x0076, 0x0077}},
        {0x0080, 0x0C00, 1, {0x007B, 0x007C}},
        {0x0030, 0x0E00, 1, {0x0080, 0x0081}},
        {0x0080, 0x0C00, 1, {0x0085, 0x0086}},
        {0x0030, 0x0E00, 1, {0x008A, 0x008B}},
        {0x0080, 0x0C00, 1, {0x008F, 0x0090}},
        {0x0030, 0x0E00, 1, {0x0094, 0x0095}},
        {0x0020, 0x0E00, 1, {0x0099, 0x009A}},
        {0x0180, 0x0400, 0, {0x009E, 0x009F}},
        {0x0030, 0x0200, 0, {0x009E, 0x009F}},
        {0x0030, 0x0400, 0, {0x009E, 0x009F}},
        {0x0030, 0x0400, 0, {0x009E, 0x009F}},
        {0x0030, 0x0000, 0, {0x009E, 0x009F}},
        {0x01C0, 0x0000, 0, {0x00A3, 0x00A4}},
        {0x0030, 0x0000, 0, {0x00A8, 0x00A9}},
        {0x0030, 0x0000, 0, {0x00AD, 0x00AE}},
        {0x0200, 0x0000, 0, {0xFFFF, 0xFFFF}},
    },
    0xFFFF,
};

s8 intro_text_update_table[416] = {
    103, 48, 55, 112, 49, 54, 48, 49, 99, 48, 48, 98, 50, 54, 49, 52,
    105, 48, 48, 48, 56, -126, -78, -117, -22, -104, 74, -126, -66, -126, -63, -126,
    -67, -127, 69, -127, 69, -127, 69, 119, 48, 49, 48, 48, -126, -58, 10, 105,
    48, 48, 48, 56, -116, -66, -126, -94, -126, -67, -126, -94, -126, -58, -126, -79,
    -126, -21, -126, -66, -126, -86, -127, 65, 10, -116, 78, -109, -103, -126, -55, -126,
    -51, -113, -63, -126, -90, -126, -60, -126, -32, -126, -25, -126, -92, -127, 66, 10,
    119, 48, 49, 57, 50, 102, 48, 48, 48, 49, 12, 112, 49, 54, 48, 49,
    105, 48, 48, 49, 50, -117, 77, -105, 108, -109, -103, -126, -51, -110, 109, -126,
    -25, -126, -15, -126, -66, -126, -21, -126, -92, -126, -86, 10, -119, -28, -126, -86,
    -126, 80, -126, 79, -126, 79, -126, 79, -108, 78, -126, -52, -109, -84, -111, -120,
    -126, -51, 10, -126, -79, -126, -79, -126, -59, -113, -97, -105, -104, -126, -58, -116,
    -66, -126, -92, -113, 73, -32, -127, -126, -16, -116, 125, -126, -90, -126, -23, -127,
    66, 10, 119, 48, 49, 50, 48, 102, 48, 48, 48, 49, 12, 112, 49, 54,
    48, 49, -126, -79, -126, -22, -126, -87, -126, -25, -117, 77, -105, 108, -109, -103,
    -126, -51, 10, -126, -56, -126, -15, -126, -52, -114, -24, -113, -107, -126, -81, -126,
    -32, -114, -13, -126, -81, -126, -72, -127, 65, 10, 119, 48, 49, 50, 48, 102,
    48, 48, 48, 49, 12, 112, 49, 54, 48, 49, -126, -67, -126, -66, -126, -48,
    -126, -67, -126, -73, -126, -25, -127, 65, -114, -128, -126, -54, -126, -66, -126, -81,
    -126, -66, -127, 66, 10, 119, 48, 49, 50, 48, 102, 48, 48, 48, 49, 12,
    112, 49, 54, 48, 49, -126, -57, -126, -79, -126, -36, -126, -59, -127, 64, -126,
    -32, -126, -86, -126, -85, -117, -22, -126, -75, -126, -34, -126, -87, 10, -116, -87,
    -126, -71, -126, -60, -126, -32, -126, -25, -126, -88, -126, -92, -127, 66, 10, 119,
    48, 49, 53, 48, 102, 48, 48, 48, 51, 12, 112, 50, 56, 48, 57, 105,
    48, 48, 50, 52, 99, 48, 49, 99, 48, 49, -114, -128, 99, 48, 48, -126,
    -54, -126, -86, -126, -26, -126, -94, -127, 66, 119, 48, 49, 57, 50, 102, 48,
    48, 48, 53, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 intro_picture_update_table[8] = {
    0x00000000, 0x00001564, 0x00001565, 0x00001562, 0x00001563, 0x00001560, 0x00001561, 0x00000000,
};

char credits_text_00[8] = "<STAFF>";
#else
char credits_text_01[16] = "PRODUCER";

char credits_text_02[16] = "Kenichi Takano";

char credits_text_03[16] = "DIRECTOR";

char credits_text_04[16] = "Tsuneki Ikeda";

char credits_text_05[24] = "CHIEF PROGRAMMER";

char credits_text_07[14] = "PROGRAMMER";

char credits_text_08[32] = "Takashi Ichimura";

char credits_text_25[16] = "Satoshi Kouyama";

char credits_text_09[16] = "CHIEF DESIGNER";

char credits_text_10[32] = "Akira Wakabayashi";

char credits_text_11[24] = "CHARACTER DESIGNER";

char credits_text_12[14] = "Shohei Satoh";

char credits_text_13[24] = "MECHANIC DESIGNER";

char credits_text_15[14] = "Kengo Arai";

u8 credits_text_16[15] = "Hiroyuki Tanaka";

char credits_text_17[32] = "BACKGROUND DESIGNER";

char credits_text_20[16] = "MUSIC PRODUCER";

char credits_text_22[16] = "MUSIC COMPOSER";

char credits_text_23[16] = "Manabu Namiki";

char credits_text_26[16] = "SUPER ADVISER";

char credits_text_27[16] = "Junya Inoue";

char credits_text_28[16] = "SPECIAL ASSIST";

char credits_text_29[32] = "Toshiaki Tomizawa";

char credits_text_31[16] = "2002 DEVELOPER";

u16 credits_text_32[8] = {
    0x2020, 0x2020, 0x2020, 0x5942, 0x2020, 0x2020, 0x2020, 0x0000,
};

char credits_text_33[16] = "     CAVE     ";

char credits_text_24[24] = "KING OF DEBUGGER";

char credits_text_30[14] = "Yasushi Imai";

CreditRollScript g_credits_script = {
    {
        {0x0010, 0x0E00, 0, {0x0003, 0x0004}},
        {0x0080, 0x0C00, 1, {0x0008, 0x0009}},
        {0x0030, 0x0E00, 1, {0x000D, 0x000E}},
        {0x0080, 0x0C00, 1, {0x0012, 0x0013}},
        {0x0030, 0x0E00, 1, {0x0017, 0x0018}},
        {0x0080, 0x0C00, 1, {0x001C, 0x001D}},
        {0x0030, 0x0E00, 1, {0x0021, 0x0022}},
        {0x0080, 0x0C00, 1, {0x0026, 0x0027}},
        {0x0030, 0x0E00, 1, {0x002B, 0x002C}},
        {0x0080, 0x0C00, 1, {0x0030, 0x0031}},
        {0x0030, 0x0E00, 1, {0x0035, 0x0036}},
        {0x0080, 0x0C00, 1, {0x003A, 0x003B}},
        {0x0030, 0x0E00, 1, {0x003F, 0x0040}},
        {0x0080, 0x0C00, 1, {0x0044, 0x0045}},
        {0x0030, 0x0E00, 1, {0x0049, 0x004A}},
        {0x0020, 0x0E00, 1, {0x004E, 0x004F}},
        {0x0020, 0x0E00, 1, {0x0053, 0x0054}},
        {0x0080, 0x0C00, 1, {0x0058, 0x0059}},
        {0x0030, 0x0E00, 1, {0x005D, 0x005E}},
        {0x0020, 0x0E00, 1, {0x0062, 0x0063}},
        {0x0080, 0x0C00, 1, {0x0067, 0x0068}},
        {0x0030, 0x0E00, 1, {0x006C, 0x006D}},
        {0x0080, 0x0C00, 1, {0x0071, 0x0072}},
        {0x0030, 0x0E00, 1, {0x0076, 0x0077}},
        {0x0080, 0x0C00, 1, {0x007B, 0x007C}},
        {0x0030, 0x0E00, 1, {0x0080, 0x0081}},
        {0x0080, 0x0C00, 1, {0x0085, 0x0086}},
        {0x0030, 0x0E00, 1, {0x008A, 0x008B}},
        {0x0080, 0x0C00, 1, {0x008F, 0x0090}},
        {0x0030, 0x0E00, 1, {0x0094, 0x0095}},
        {0x0020, 0x0E00, 1, {0x0099, 0x009A}},
        {0x01C0, 0x0000, 0, {0x00A3, 0x00A4}},
        {0x0030, 0x0000, 0, {0x00A8, 0x00A9}},
        {0x0030, 0x0000, 0, {0x00AD, 0x00AE}},
        {0x0200, 0x0000, 0, {0xFFFF, 0xFFFF}},
    },
    0xFFFF,
};

u32 g_credits_large_font[96] = {
    0x00E0, 0x00E1, 0x00E2, 0x00E3, 0x00E4, 0x00E5, 0x00E6, 0x00E7,
    0x00E8, 0x00E9, 0x00EA, 0x00EB, 0x00EC, 0x00ED, 0x00EE, 0x00EF,
    0x00F0, 0x00F1, 0x00F2, 0x00F3, 0x00F4, 0x00F5, 0x00F6, 0x00F7,
    0x00F8, 0x00F9, 0x00FA, 0x00FB, 0x00FC, 0x00FD, 0x00FE, 0x00FF,
    0x0100, 0x0101, 0x0102, 0x0103, 0x0104, 0x0105, 0x0106, 0x0107,
    0x0108, 0x0109, 0x010A, 0x010B, 0x010C, 0x010D, 0x010E, 0x010F,
    0x0110, 0x0111, 0x0112, 0x0113, 0x0114, 0x0115, 0x0116, 0x0117,
    0x0118, 0x0119, 0x011A, 0x011B, 0x011C, 0x011D, 0x011E, 0x011F,
    0x0120, 0x0121, 0x0122, 0x0123, 0x0124, 0x0125, 0x0126, 0x0127,
    0x0128, 0x0129, 0x012A, 0x012B, 0x012C, 0x012D, 0x012E, 0x012F,
    0x0130, 0x0131, 0x0132, 0x0133, 0x0134, 0x0135, 0x0136, 0x0137,
    0x0138, 0x0139, 0x013A, 0x013B, 0x013C, 0x013D, 0x013E, 0x013F,
};

u32 g_credits_small_font[96] = {
    0x0080, 0x0081, 0x0082, 0x0083, 0x0084, 0x0085, 0x0086, 0x0087,
    0x0088, 0x0089, 0x008A, 0x008B, 0x008C, 0x008D, 0x008E, 0x008F,
    0x0090, 0x0091, 0x0092, 0x0093, 0x0094, 0x0095, 0x0096, 0x0097,
    0x0098, 0x0099, 0x009A, 0x009B, 0x009C, 0x009D, 0x009E, 0x009F,
    0x00A0, 0x00A1, 0x00A2, 0x00A3, 0x00A4, 0x00A5, 0x00A6, 0x00A7,
    0x00A8, 0x00A9, 0x00AA, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x00AF,
    0x00B0, 0x00B1, 0x00B2, 0x00B3, 0x00B4, 0x00B5, 0x00B6, 0x00B7,
    0x00B8, 0x00B9, 0x00BA, 0x00BB, 0x00BC, 0x00BD, 0x00BE, 0x00BF,
    0x00C0, 0x00C1, 0x00C2, 0x00C3, 0x00C4, 0x00C5, 0x00C6, 0x00C7,
    0x00C8, 0x00C9, 0x00CA, 0x00CB, 0x00CC, 0x00CD, 0x00CE, 0x00CF,
    0x00D0, 0x00D1, 0x00D2, 0x00D3, 0x00D4, 0x00D5, 0x00D6, 0x00D7,
    0x00D8, 0x00D9, 0x00DA, 0x00DB, 0x00DC, 0x00DD, 0x00DE, 0x00DF,
};

char credits_text_00[8] = "<STAFF>";
#endif

#ifdef DDPDOJ_PC
_Static_assert(sizeof(CreditScriptLine) == 10, "credit line script stride");
#ifdef DEATH_LABEL
_Static_assert(sizeof(CreditRollScript) == 416, "Death Label credit script size");
#else
_Static_assert(sizeof(CreditRollScript) == 352, "credit script size");
#endif
#endif
