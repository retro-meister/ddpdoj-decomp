#include "common.h"
#include "ending_data.h"

#pragma divbyzerocheck on

typedef struct {
    s8 *page;
    s8 *cursor;
    s32 column;
    s32 row;
    s32 picture;
    s32 wait;
    s32 interval;
    s32 fadeTimer;
    s32 fadeLength;
    s32 alpha;
    s32 flashMode;
    s32 flashTimer;
    s32 flashLength;
    u32 frame;
    s32 texturePage;
    s32 glyphWidth;
    s32 glyphHeight;
} TextScript;

typedef struct {
    s16 x0;
    s16 x1;
    s16 pad04[2];
    s16 y0;
    s16 y1;
    s16 pad0C[2];
    s16 u0;
    s16 u1;
    s16 pad14[2];
    s16 v0;
    s16 v1;
    s16 pad1C[2];
    s16 z;
    s16 pad22;
    s32 tex;
    s32 clut;
    s16 flags;
    s16 attr;
    u16 alpha;
    s16 pad32;
} GlyphQuad;

void FlushCache(s32 mode);
void *memset(void *dst, s32 value, u32 size);
s32 sceGsExecLoadImage();
s32 sceGsSetDefLoadImage();
s32 sceGsSyncPath(s32 mode, u32 timeout);
s32 rand(void);
s32 text_layer_clear();
s32 sprite_lists_build();
s32 sprite_draw_keep();
s32 sprite_palette_load();
s32 text_queue_clear();
void text_queue_sjis_vertical(s16 x, s16 y, const char *text, u16 texturePage, u16 glyphWidth, u16 glyphHeight, u16 alpha, u16 depth);
s32 text_flush();
void gfx_draw_color_box(s32 x, s32 y, s32 w, s32 h, s32 depth, s32 alpha, s32 r, s32 g, s32 b);
void quad_flush(void);
s32 arcade_sprite_draw();
void intro_picture_draw(TextScript *script);
extern s8 intro_text_update_table[];
extern u32 intro_picture_update_table[];
extern u16 ending_fade_in_05[];
extern u16 ending_fade_in_09[];
extern s32 g_tex_upload_tbp;
extern s32 g_quad_count;
extern TextScript intro_text_update_state;
extern u8 g_arcade_sprites[12000];
extern u8 g_splash_file_buf[];
extern u8 g_noise_file_buf[];
extern u8 g_gs_load_image_as_u8_a[];
extern GlyphQuad g_quad_queue_as_GlyphQuad_a[];

s32 four_digits_parse(u8 *digits) {
    return (digits[0] - '0') * 1000 + (digits[1] - '0') * 100 + (digits[2] - '0') * 10 + (digits[3] - '0');
}

s32 two_digits_parse(u8 *digits) {
    return (digits[0] - '0') * 10 + (digits[1] - '0');
}

void intro_picture_upload(u8 *image) {
    g_tex_upload_tbp = 0x2240;
    sceGsSetDefLoadImage(g_gs_load_image_as_u8_a, 0x2240, 8, 0x13, 0, 0, 0x200, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(g_gs_load_image_as_u8_a, image + 0x200);
    sceGsSyncPath(0, 0);
}

void intro_picture_draw(TextScript *script) {
    s32 u;
    s32 shade;
    s32 v;
    u8 alpha;
    u8 color;

    if (script->picture > 6) {
        intro_picture_upload(g_splash_file_buf);
        g_quad_count = 0;
        shade = 0x60;
        if (script->frame & 1) {
            shade = 0x80;
        }
        g_quad_queue_as_GlyphQuad_a[0].attr = shade;
        g_quad_queue_as_GlyphQuad_a[0].z = 1;
        g_quad_queue_as_GlyphQuad_a[0].tex = 0x2240;
        g_quad_queue_as_GlyphQuad_a[0].clut = 0x3836;
        g_quad_queue_as_GlyphQuad_a[0].alpha = 0x80;
        g_quad_queue_as_GlyphQuad_a[0].flags = 1;
        g_quad_queue_as_GlyphQuad_a[0].x0 = 0xB0;
        g_quad_queue_as_GlyphQuad_a[0].x1 = 0x1C0;
        g_quad_queue_as_GlyphQuad_a[0].y0 = 0;
        g_quad_queue_as_GlyphQuad_a[0].y1 = 0xE0;
        g_quad_queue_as_GlyphQuad_a[0].u0 = 0x110;
        g_quad_queue_as_GlyphQuad_a[0].v0 = 0;
        g_quad_queue_as_GlyphQuad_a[0].u1 = 0x200;
        g_quad_queue_as_GlyphQuad_a[0].v1 = 0xE0;
        g_quad_count = 1;
        quad_flush();
        intro_picture_upload(g_noise_file_buf);
        g_quad_count = 0;
        shade = (rand() & 0x1F) + 0x40;
        if (script->frame & 1) {
            shade = 0;
        }
        u = rand() % 0x110;
        v = rand() % 0x20;
        g_quad_queue_as_GlyphQuad_a[0].attr = shade;
        g_quad_queue_as_GlyphQuad_a[0].z = 1;
        g_quad_queue_as_GlyphQuad_a[0].tex = 0x2240;
        g_quad_queue_as_GlyphQuad_a[0].clut = 0x383C;
        g_quad_queue_as_GlyphQuad_a[0].alpha = 0x80;
        g_quad_queue_as_GlyphQuad_a[0].flags = 1;
        g_quad_queue_as_GlyphQuad_a[0].x0 = 0xB0;
        g_quad_queue_as_GlyphQuad_a[0].x1 = 0x1C0;
        g_quad_queue_as_GlyphQuad_a[0].y0 = 0;
        g_quad_queue_as_GlyphQuad_a[0].y1 = 0xE0;
        g_quad_queue_as_GlyphQuad_a[0].u0 = u;
        g_quad_queue_as_GlyphQuad_a[0].v0 = v;
        g_quad_queue_as_GlyphQuad_a[0].u1 = u + 0xF0;
        g_quad_queue_as_GlyphQuad_a[0].v1 = v + 0xE0;
        g_quad_count = 1;
        quad_flush();
    }
    alpha = (script->flashTimer << 7) / script->flashLength;
    if (script->flashMode & 1) {
        alpha = 0x80 - (s8) alpha;
    }
    color = 1;
    if (script->flashMode & 2) {
        color = 0xFF;
    }
    gfx_draw_color_box(0, 0, 0x1C0, 0xE0, 0, alpha, color, color, color);
}


typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
} ListHead;

void intro_picture_update(TextScript *script) {
    ListHead *head;

    if (script->picture != 0) {
        if (script->picture < 7) {
            reg_d1.w = 0x38000000;
            reg_d2.w = intro_picture_update_table[script->picture];
            reg_d3.h[0] = 0x1CE0;
            reg_d4.h[0] = 1;
            reg_d4.h[0] += g_ending.sequence.picture_frame;
            sprite_draw_keep();
            reg_a0 = ((script->frame >> 1) & 1) ? (u8 *) ending_fade_in_05 : (u8 *) ending_fade_in_09;
            reg_d0.h[0] = 1;
            sprite_palette_load();
            sprite_lists_build();
            arcade_sprite_draw();
            head = (ListHead *) ((u16 *)g_arcade_sprites);
            head->e = 0;
            head->d = 0;
            head->c = 0;
            head->b = 0;
            head->a = 0;
        }
        intro_picture_draw(script);
    }
}

s32 intro_text_step(TextScript *script) {
    s8 *text;
    s32 x;
    s32 y;
    s32 flags;
    char glyph[3];

    glyph[2] = 0;
    text = script->page;
    x = script->column << 3;
    y = script->row << 3;
    text_queue_clear();
    while (text != script->cursor) {
        s8 ch = *text; u8 c = ch;
        if (((c >= 0x81) && (c <= 0x9F)) || ((c >= 0xE0) && (c <= 0xEF))) {
            glyph[0] = text[0];
            glyph[1] = text[1];
            text += 2;
            text_queue_sjis_vertical(x, y, glyph, script->texturePage, script->glyphWidth, script->glyphHeight, script->alpha, 0);
            y += script->glyphHeight;
        } else {
            if (ch == 0xA) {
                x -= 0x20;
                y = script->row << 3;
            } else if (ch == 'c') {
                script->texturePage = two_digits_parse((u8 *) text + 1);
                text += 2;
            } else if (ch == 'b') {
                script->glyphWidth = two_digits_parse((u8 *) text + 1);
                script->glyphHeight = two_digits_parse((u8 *) text + 3);
                text += 4;
            }
            text++;
        }
    }
    text_flush();
    if (script->flashTimer != 0) {
        script->flashTimer--;
    }
    if (script->fadeTimer != 0) {
        script->fadeTimer--;
        script->alpha = (script->fadeTimer << 7) / script->fadeLength;
    }
    if ((script->fadeTimer != 0) || (script->flashTimer != 0)) {
        return 0;
    }
    if (script->wait != 0) {
        script->wait--;
        return 0;
    }
    switch (*script->cursor) {
    case 'g':
        script->picture = two_digits_parse((u8 *) script->cursor + 1);
        script->flashMode = 0;
        script->flashTimer = 0x20;
        script->flashLength = script->flashTimer;
        script->cursor += 3;
        break;
    case 'i':
        script->interval = four_digits_parse((u8 *) script->cursor + 1);
        script->cursor += 5;
        break;
    case 'f':
        flags = four_digits_parse((u8 *) script->cursor + 1);
        if (flags & 1) {
            script->fadeTimer = 0x10;
            script->fadeLength = script->fadeTimer;
        }
        if (flags & 2) {
            script->flashMode = 1;
            script->flashTimer = 0x30;
            script->flashLength = script->flashTimer;
        }
        if (flags & 4) {
            script->fadeTimer = 0x80;
            script->fadeLength = script->fadeTimer;
        }
        script->cursor += 5;
        break;
    case 'w':
        script->wait = four_digits_parse((u8 *) script->cursor + 1);
        script->cursor += 5;
        break;
    case 'p':
        script->column = two_digits_parse((u8 *) script->cursor + 1);
        script->row = two_digits_parse((u8 *) script->cursor + 3);
        script->cursor += 5;
        break;
    case 'c':
        script->cursor += 3;
        break;
    case 'b':
        script->cursor += 5;
        break;
    case 0xA:
        script->cursor += 1;
        break;
    case 0xC:
        script->cursor += 1;
        script->page = script->cursor;
        script->alpha = 0x80;
        break;
    case 0:
        return 1;
    default:
        script->cursor += 2;
        script->wait = script->interval;
        break;
    }
    return 0;
}

void intro_text_update(void) {
    switch (((EndingSequence *)reg_a6)->phase) {
    case 0:
        ((EndingSequence *)reg_a6)->phase = 1;
        text_layer_clear();
        ((EndingSequence *)reg_a6)->page_offset = 0;
        memset(&intro_text_update_state, 0, sizeof(TextScript));
        intro_text_update_state.cursor = intro_text_update_table;
        intro_text_update_state.alpha = 0x80;
        intro_text_update_state.page = intro_text_update_state.cursor;
    case 1:
        intro_picture_update(&intro_text_update_state);
        if (intro_text_step(&intro_text_update_state) != 0) {
            reg_a5[3] = 2;
        }
        intro_text_update_state.frame++;
        break;
    }
}

/* .bss */
TextScript intro_text_update_state;
