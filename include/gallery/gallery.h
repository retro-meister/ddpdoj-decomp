#ifndef DDPDOJ_GALLERY_H
#define DDPDOJ_GALLERY_H

#include "common.h"
#include "sdk/ps2sdk.h"
#include "gfx_types.h"

/* Gallery can draw UI elements at negative screen coordinates. */
#define GALLERY_COORD_SHIFT(value, bits) ((s32)((u32)(value) << (bits)))

typedef enum {
    GALLERY_MODE_LOADING = 0,
    GALLERY_MODE_FADE_IN = 1,
    GALLERY_MODE_GRID    = 2,
    GALLERY_MODE_VIEWER  = 3,
    GALLERY_MODE_EXIT    = 4
} GalleryMode;

typedef struct {
    s16 u;
    s16 v;
    s16 w;
    s16 h;
    u64 tex0;
} SpriteInfo;

typedef struct {
    s16 u;
    s16 v;
    s16 w;
    s16 h;
} Rect16;

typedef struct {
    u8 pad00[8];
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s32 alpha;
} GalleryBox;

typedef struct {
    s8 flags[6];
    s8 pad06;
    s8 zoomed;
    GalleryBox titleBox;
    GalleryBox menuBox;
    SpriteInfo *tex;
    const char *title;
    s32 state;
    s32 timer;
    u32 dispX;
    u32 dispY;
    u32 dispW;
    u32 dispH;
    s32 panX;
    s32 panY;
    s32 minX;
    s32 minY;
    s32 maxX;
    s32 maxY;
    s32 baseScale;
} GalleryView;

typedef struct {
    s32 selection;
    s32 selectionCount;
    s32 movementSteps[5];
    s32 actionEnabled[5];
    s32 heldFrames;
} GalleryMenuState;

typedef struct {
    u8 readBuf[0x101000];
    u8 decodeBuf[0x101000];
    u8 flagBuf[0x101000];
    u8 bmpScratchBuf[0x101000];
    u8 textureBuffer[0x101000];
    GalleryMenuState menu;
    GalleryView sprites[2];
    GalleryView *curSprite;
    GalleryView *prevSprite;
    s32 exitRequested;
    s32 mode;
    s32 state;
    s32 subState;
    s32 stepState;
    s32 timer;
    s32 countdown;
    s32 exitMode;
    s16 overlayEnabled;
    s16 overlayAdjustment;
    s32 showHelp;
    s16 fadeState;
    s8 dialogState;
    s8 drawEnabled;
    SpriteInfo pageSprites[6];
    SpriteInfo allSprites[37];
    SpriteInfo viewerTextures[2];
    SpriteInfo bgSprite;
    SpriteInfo uiSprites[9];
    SpriteInfo uiAtlasSprite;
    GalleryBox gridBox;
    GalleryBox cursorBox;
    s32 idleTimer;
    u8 pad_505534[4];
    s16 scrollX;
    s16 scrollDirection;
    s32 slotIndex;
    s32 itemCount;
    s32 pageOffset;
    s32 currentThumbId;
    s8 activeBuffer;
    s8 bufferPending;
    s8 isInitialized;
    s8 dialogChoice;
    s16 uiX0[8];
    s16 uiY0[8];
    s16 uiX1[8];
    s16 uiY1[8];
    s8 uiMode[8];
    s32 flagBytePos;
    s32 flagBitPos;
    s32 flagSize;
    s32 dstSize;
    s32 srcSize;
    s32 chunkLimit;
    s32 dstPos;
    s32 srcPos;
    u8 itemStatus[0x100];
    u8 itemThumbIds[0x100];
    s8 slotFlags[6];
#ifdef DDPDOJ_PC
    s32 assetError;
#endif
} GalleryContext;

typedef struct {
    u8 raw[0x20];
    u32 buttons;
    u32 trigger;
    u32 prevButtons;
    u32 rawButtons;
    u16 extraButtons;
    s8 analogX;
    s8 analogY;
    u8 state;
    u8 padId;
    u8 prevPadId;
    u8 padTypeFlag;
} PadInfo;

typedef struct {
    s32 size;
    u32 lba;
} CdFileEntry;

/* Shared gallery globals */
extern u16 g_arcade_coin_port;
extern s8 g_arcade_input_port[];
extern u8 g_p1_btn_map_a;
extern u8 g_p1_btn_map_b;
extern u8 g_p1_btn_map_c;
extern u8 g_p2_btn_map_a;
extern u8 g_p2_btn_map_b;
extern u8 g_p2_btn_map_c;
extern u8 g_pad_input_locked;
extern u8 g_pad_tate_rotate;
extern u16 g_pad_vib_power_p2;
extern u16 g_pad_vib_power_p1;
extern u16 g_pad_vib_timer_p2;
extern u16 g_pad_vib_timer_p1;
extern u8 g_pad_vib_state_p2;
extern u8 g_pad_vib_state_p1;
extern u16 g_system_mute;
extern u8 *g_pad_port_dst;
extern u32 g_pad_port_bits;
extern s8 g_cd_async_state;
extern s8 g_cd_async_busy;
extern u32 g_cd_total_bytes_read;
extern s8 g_cd_retry_timer;
extern void *g_vram_load_buf;
extern u32 g_cd_last_read_size;
extern s32 g_sprite_queue_count;
extern s8 *g_font_glyph_buf;
extern void *g_dma_gif;
extern void *g_pad_dma_buf;
extern u8 g_pad_act_direct[6];
extern GalleryContext *g_gallery;
extern s8 g_image_unlock_flags[0x100];

/* The host reports malformed disc assets to the caller of gallery_run_frame. */
#ifdef DDPDOJ_PC
extern s32 g_cd_io_error;
#define gallery_read_failed() (g_cd_io_error != 0)
#define gallery_decode_failed() (g_gallery->assetError != 0)

static inline s32 gallery_asset_invalid(s32 invalid)
{
    if (invalid) g_gallery->assetError = 1;
    return invalid;
}
#else
#define gallery_read_failed() 0
#define gallery_decode_failed() 0
#define gallery_asset_invalid(condition) 0
#endif
extern CdFileEntry g_data_files[20];
extern sceCdlFILE g_cd_file;
extern u8 g_gif_buf[2][0x10000];
extern sceGsLoadImage g_gs_load_image;
extern sceGsDBuffDc g_gs_dbuff;
extern u8 g_pad_dma_area[0x100];
extern PadInfo g_pads[3];
extern GlyphCacheEntry g_glyph_cache_storage[0x403];
#define g_glyph_cache (&g_glyph_cache_storage[2])
extern const char g_gallery_archive_path[];
extern const char *g_viewer_help_lines[8];
extern const u16 g_menu_dir_buttons[8];
extern const u16 g_menu_action_buttons[8];

/* sys.c */
void gallery_reset_slot_states(void);
void gallery_exit_to_elf(s32 destination);

/* sound.c */
void sound_update_bgm_fade(void);
void sound_update(void);
void sound_init(void);
void sound_play_cursor_se(void);
void sound_play_page_se(void);
void sound_play_confirm_se(void);
void sound_play_se(s32 selection);
void sound_init_file_tables(void);
void sound_init_iop_rpc(void);

/* cd.c */
void cd_search_file(const char *path);
void cd_read_sync(void *destination, u32 byteCount, u32 startSector);
void cd_read_async(void *destination, s32 byteCount, u32 startSector);
void cd_load_file(void *destination, const char *path);

/* sprite.c */
void sprite_build_quad_packet(Qword *pkt, s32 startIndex, s32 count);
void sprite_flush_quads(void);
void sprite_queue_glyph(s32 x, s32 y, u16 textureId, s32 attributes, u16 scale);
void sprite_build_rect_packet(Qword *packet, s32 firstEntry, s32 entryCount);
void sprite_flush_rects(void);
void sprite_queue_sjis_text(s32 x, s16 y, const char *text, u16 texturePage, u16 glyphWidth, u16 glyphHeight, u16 alpha, u16 depth);
void sprite_clear_queue(void);

/* font.c */
void font_build_gs_setup_packet(void *packet);
u64 sjis_to_jis(u64 shiftJis);
void font_init_clut_table(void);
void font_upload_clut(s32 paletteIndex);
void font_upload_alt_clut(s32 paletteIndex);
void font_init(void);
void font_upload_default_cluts(void);

/* tex_upload.c */
void tex_upload_step(void);
void tex_upload_reset(void);
void tex_upload_init_vram(void);
void tex_upload_clut_slot(u8 *destination, s32 mode, s32 blockCount);
void tex_upload_bitmap(s32 index);
void pad_update_vibration(void);
void vram_clear_all(void);

/* pad.c */
void pad_poll_hardware(void);
void pad_init_system(void);
void pad_update(void);
void pad_open_ports(void);

/* iop.c */
void iop_reboot_and_load_modules(void);

/* glyph_cache.c */
void glyph_cache_init(void);
s32 glyph_cache_lookup(u16 key);

/* mc.c */
void mc_load_icons(void);

/* main.c */
#ifdef DDPDOJ_PC
/* The host mounts the disc and binds video and audio before starting Gallery. */
s32 gallery_boot(void);
/* Returns 1 while running, 0 on exit, or -1 after an asset error. */
s32 gallery_run_frame(void);
void gallery_end_frames(void);
#else
void gallery_main(void);
void gallery_run_loop(void);
#endif
void gallery_init_frame_gs(void);
void gallery_tick_and_render(void);
s32 gallery_state_exit(void);
s32 gallery_state_viewer(void);
s32 gallery_state_grid(void);
s32 gallery_state_fade_in(void);
s32 gallery_state_loading(void);
s32 gallery_load_ui_assets(void);
void gallery_draw_background(u8 alpha);
void gallery_draw_grid_and_ui(void);

/* bmp.c */
s32 bmp_upload_texture(SpriteInfo *tex, s16 tbp, s16 cbp, u8 *bmp, s32 x, s32 y);
void bmp_upload_clut(s16 destinationBase, const u8 *palette, s32 colorCount);
void bmp_draw_ascii_char(sceGifPacket *packet, s32 x, s32 y, u8 glyphIndex);

/* viewer.c */
void viewer_draw_yes_no_dialog(s32 selection, s32 centerX, s32 y, s32 spacing);
s32 viewer_update_and_draw(GalleryView *view, s32 mode);
void viewer_init_image(GalleryView *viewer, SpriteInfo *image, const char *title);
s32 viewer_update_grid_cursor(GalleryMenuState *menu, PadInfo *input);

/* lzss.c */
s32 lzss_decompress_step(u8 *dst, u8 *src);
void lzss_draw_frame_overlay(GalleryBox *frame);
void gallery_draw_solid_rect(s32 xStart, s32 yStart, s32 xEnd, s32 yEnd, s32 red, s32 green, s32 blue, s32 alpha, s32 layer);

#endif
