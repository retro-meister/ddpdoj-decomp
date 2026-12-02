#include "menu_wallpaper.h"
#include "replay_recording.h"
#include "common.h"
#include "sdk/libmc.h"

#include "black_label.h"
s32 sceMcGetInfo(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4);
s32 sprintf(char *buf, const char *format, ...);
#ifdef DDPDOJ_PC
#include "pc_replay_storage.h"
#endif
#include "sdk/ps2sdk.h"
#include "pad.h"
#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(ReplayCardSlot) == 0x400, "memory card replay slot size");
#endif

extern CardDirectoryEntry g_card_directory[];

/*
 * The unit's tables, in the order of the source: the order in which the text they mention lies in
 * `.rodata`.  Tables of up to eight bytes are in `.sdata`, the others in `.data`.  In the messages
 * "／" ends a line and "￥" the message.
 */
char g_mc_icon_cd_path_a[20] = "\\DATA\\DDON3_1.ICO;1";

char g_mc_icon_cd_path_b[20] = "\\DATA\\DDON3_2.ICO;1";

s32 g_mc_needed_kilobytes[22] = {
    0x28, 0x28, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
    0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
    0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
};

char *g_mc_msg_busy_game[5] = {
    SJIS("ゲームデータを／セーブしています＠"),
    SJIS("ゲームデータを／ロードしています＠"),
    SJIS("ゲームデータを／ロードしています＠"),
    SJIS("フォーマットをしていま／す＠"),
    SJIS("アンフォーマットしてい／ます＠"),
};

char *g_mc_msg_busy_replay[5] = {
    SJIS("リプレイデータを／セーブしています＠"),
    SJIS("リプレイデータを／ロードしています＠"),
    SJIS("リプレイデータを／ロードしています＠"),
    SJIS("フォーマットをしていま／す＠"),
    SJIS("アンフォーマットしてい／ます＠"),
};

char *g_mc_msg_do_not_remove = SJIS("メモリーカード（PS2）を／抜いたり、／電源を切ったり、／リセットしないで下さい。￥");

char *g_mc_msg_slot_name[2] = {
    SJIS("　MEMORY CARD差込口1　￥"),
    SJIS("　MEMORY CARD差込口2　￥"),
};

char *g_mc_msg_no_card[2] = {
    SJIS("メモリーカード（PS2）が／MEMORY CARD差込口1に／差されていません。￥"),
    SJIS("メモリーカード（PS2）が／MEMORY CARD差込口2に／差されていません。￥"),
};

char *g_mc_msg_checking = SJIS("メモリーカード（PS2）を／チェックしています。￥");

char *g_mc_msg_damaged[11] = {
    SJIS("現在保存されている／「ゲームデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
    SJIS("現在保存されている／「リプレイデータ」は／破損しています。／“PlayStation 2”本体／ブラウザ画面にて／削除して下さい。￥"),
};

char *g_mc_msg_delete_to_save = SJIS("削除しないと／セーブできません。￥");

char *g_mc_msg_confirm_button = SJIS("　　　　　　　　確認○￥");

char *g_mc_msg_title[8] = {
    SJIS("　　　　セーブ　　　　￥"),
    SJIS("　　　　ロード　　　　￥"),
    SJIS(" 　アンフォーマット　 ￥"),
    SJIS("￥"),
    SJIS(" 　　オートロード　　 ￥"),
    SJIS("￥"),
    SJIS("￥"),
    SJIS("￥"),
};

char *g_mc_msg_title_auto[9] = {
    SJIS(" 　　オートセーブ　　 ￥"),
    SJIS("　　　　ロード　　　　￥"),
    SJIS("￥"),
    SJIS("￥"),
    SJIS(" 　　オートロード　　 ￥"),
    SJIS("￥"),
    SJIS("￥"),
    SJIS("￥"),
    SJIS("￥"),
};

char *g_mc_msg_on_card[2] = {
    SJIS("MEMORY CARD差込口1の／メモリーカード（PS2）に￥"),
    SJIS("MEMORY CARD差込口2の／メモリーカード（PS2）に￥"),
};

char *g_mc_msg_no_data[12] = {
    SJIS("ゲームデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("リプレイデータが／存在しません。￥"),
    SJIS("ゲームデータが／存在しません。￥"),
};

char *g_mc_msg_unformat_ask = SJIS("アンフォーマットします／か？￥");

char *g_mc_msg_unformat_done = SJIS("アンフォーマットに成功／しました。￥");

char *g_mc_msg_unformat_failed = SJIS("アンフォーマットに失敗／しました。￥");

char *g_mc_msg_format_ask[2] = {
    SJIS("MEMORY CARD差込口1の／メモリーカード（PS2）は／フォーマットされており／ません。フォーマットを／行ないますか？￥"),
    SJIS("MEMORY CARD差込口2の／メモリーカード（PS2）は／フォーマットされており／ません。フォーマットを／行ないますか？￥"),
};

char *g_mc_msg_format_done = SJIS("フォーマットが／完了しました。￥");

char *g_mc_msg_format_failed = SJIS("フォーマットに／失敗しました。￥");

char *g_mc_msg_start_no_card = SJIS("MEMORY CARD差込口1に／メモリーカード（PS2）が／差されていません。／このゲームのデータを／セーブするには空き容量／ 40KB以上必要です。／このまま開始しますか？￥");

char *g_mc_msg_start_no_space = SJIS("メモリーカード（PS2）の／空き容量が／不足しています。／・ゲームデータ／(空き容量:40KB以上）￥");

char *g_mc_msg_start_without_save = SJIS("このままゲームを／開始すると、／ゲームデータを／セーブできません。／よろしいですか？￥");

char *g_mc_msg_no_card_no_system_data = SJIS("MEMORY CARD差込口1に／メモリーカード（PS2）が／差されていません。／このままでは／システムデータを／作成出来ません。￥");

char *g_mc_msg_save_ask[11] = {
    SJIS("ゲームデータの／セーブには40KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
    SJIS("リプレイデータの／セーブには170KB以上の／空き容量が必要です。／セーブしますか？￥"),
};

char *g_mc_msg_save_continue = SJIS("セーブを続けますか？￥");

char *g_mc_msg_save_done = SJIS("セーブが完了しました。￥");

char *g_mc_msg_save_failed = SJIS("セーブに失敗しました。￥");

char *g_mc_msg_overwrite_ask[11] = {
    SJIS("ゲームデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
    SJIS("リプレイデータが／存在します。／上書きセーブしますか？￥"),
};

char *g_mc_msg_save_to_card_ask[11] = {
    SJIS("ゲームデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
    SJIS("リプレイデータを、／メモリーカード（PS2）に／セーブしますか？￥"),
};

char *g_mc_msg_no_space = SJIS("メモリーカード（PS2）の／空き容量が／不足しています。￥");

char *g_mc_msg_to_save[11] = {
    SJIS("ゲームデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
    SJIS("リプレイデータをセーブ／するには￥"),
};

char *g_mc_msg_needed_space[2] = {
    SJIS("MEMORY CARD差込口1の／メモリーカード（PS2）に／空き容量   KB以上が／必要です。￥"),
    SJIS("MEMORY CARD差込口2の／メモリーカード（PS2）に／空き容量   KB以上が／必要です。￥"),
};

char *g_mc_msg_load_ask[12] = {
    SJIS("ゲームデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS("リプレイデータを／メモリーカード（PS2）／からロードしますか？￥"),
    SJIS(" 　ゲームデータを／ メモリーカード（PS2）／ からロードしますか？￥"),
};

char *g_mc_msg_load_continue = SJIS("ロードを続けますか？￥");

char *g_mc_msg_load_done = SJIS("ロードが完了しました。￥");

char *g_mc_msg_load_failed = SJIS("ロードに失敗しました。￥");

char *g_mc_msg_not_formatted = SJIS("MEMORY CARD差込口1の／メモリーカード（PS2）は／フォーマットされて／いません。￥");

char *g_mc_msg_option_unlocked[4] = {
    SJIS("エクストラオプションに／START ROUND／が追加されました。￥"),
    SJIS("エクストラオプションに／HIT DISP／が追加されました。￥"),
    SJIS("エクストラオプションに／ROUND SET／が追加されました。￥"),
    SJIS("エクストラオプションに／BULLET／が追加されました。￥"),
};

char *g_mc_dir_names[11] = {
    "/BISLPS-25233",
    "/BISLPS-25233REPLAY1",
    "/BISLPS-25233REPLAY2",
    "/BISLPS-25233REPLAY3",
    "/BISLPS-25233REPLAY4",
    "/BISLPS-25233REPLAY5",
    "/BISLPS-25233REPLAY6",
    "/BISLPS-25233REPLAY7",
    "/BISLPS-25233REPLAY8",
    "/BISLPS-25233REPLAY9",
    "/BISLPS-25233REPLAY10",
};

char *g_mc_dir_patterns[11] = {
    "/BISLPS-25233/*",
    "/BISLPS-25233REPLAY1/*",
    "/BISLPS-25233REPLAY2/*",
    "/BISLPS-25233REPLAY3/*",
    "/BISLPS-25233REPLAY4/*",
    "/BISLPS-25233REPLAY5/*",
    "/BISLPS-25233REPLAY6/*",
    "/BISLPS-25233REPLAY7/*",
    "/BISLPS-25233REPLAY8/*",
    "/BISLPS-25233REPLAY9/*",
    "/BISLPS-25233REPLAY10/*",
};

char *g_mc_file_paths[11] = {
    "/BISLPS-25233/BISLPS-25233",
    "/BISLPS-25233REPLAY1/BISLPS-25233REPLAY1",
    "/BISLPS-25233REPLAY2/BISLPS-25233REPLAY2",
    "/BISLPS-25233REPLAY3/BISLPS-25233REPLAY3",
    "/BISLPS-25233REPLAY4/BISLPS-25233REPLAY4",
    "/BISLPS-25233REPLAY5/BISLPS-25233REPLAY5",
    "/BISLPS-25233REPLAY6/BISLPS-25233REPLAY6",
    "/BISLPS-25233REPLAY7/BISLPS-25233REPLAY7",
    "/BISLPS-25233REPLAY8/BISLPS-25233REPLAY8",
    "/BISLPS-25233REPLAY9/BISLPS-25233REPLAY9",
    "/BISLPS-25233REPLAY10/BISLPS-25233REPLAY10",
};

#ifdef DDPDOJ_BONUS_FEATURES
void black_label_card_init(void) {
    static char directories[11][32];
    static char patterns[11][34];
    static char paths[11][64];
    s32 i;
    for (i = 0; i < 11; i++) {
        const char *name = g_mc_dir_names[i] + 1;
        sprintf(directories[i], "/%sBL", name);
        sprintf(patterns[i], "%s/*", directories[i]);
        sprintf(paths[i], "%s/%s", directories[i], name);
        g_mc_dir_names[i] = directories[i];
        g_mc_dir_patterns[i] = patterns[i];
        g_mc_file_paths[i] = paths[i];
    }
}
#endif

#define CARD_ICON_PATH(directory, file) GAME_RULE(directory "/" file, directory "BL/" file)

s32 g_mc_icon_bg_color[16] = {
    0x80, 0, 0, 0, 0, 0x80, 0, 0,
    0, 0, 0x80, 0, 0x80, 0x80, 0x80, 0,
};

float g_mc_icon_light_dir[12] = {
    0.0f, 1.0f, 1.0f, 0.0f,
    0.0f, 1.0f, 1.0f, 0.0f,
    0.0f, 1.0f, 1.0f, 0.0f,
};

float g_mc_icon_light_color[12] = {
    0.5f, 0.5f, 0.5f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
};

float g_mc_icon_ambient[4] = {
    0.2f, 0.2f, 0.2f, 0.0f,
};

void mc_operation_update(void);
void mc_operation_begin();
void mc_buffer_checksum_put(void);
void mc_operation_end();
void mc_task_update_entry();
void mc_task_update(void);
void mc_state_reset(void);
void mc_task_finish(void);
void mc_task_save_ask(void);
void mc_task_save_check_card(void);
void mc_task_make_directory(void);
void mc_task_save_confirm(void);
void mc_task_overwrite_ask(void);
void mc_task_write(void);
void mc_task_write_game(void);
void mc_task_write_replay(void);
void mc_task_save_continue_ask(void);
void mc_task_load_ask(void);
void mc_task_load_check_card(void);
void mc_task_read(void);
void mc_task_read_checked(void);
void mc_read_step(void);
void mc_task_replay_list(void);
s32 replay_slot_infos_next(void);
void mc_replay_headers_read(void);
void mc_task_load_continue_ask(void);
void mc_task_format_ask(void);
void mc_task_format(void);
void mc_task_unformat_ask(void);
void mc_task_unformat(void);
void mc_task_startup_check(void);
void mc_task_no_system_data(void);
void mc_confirm_button_draw(void);
void mc_choice_draw(void);
void mc_busy_message_draw(s32 arg0);
void mc_no_card_message_draw(void);
void mc_checking_message_draw(void);
void mc_damaged_message_draw(s32 arg0, s32 arg1);
void mc_save_failed_message_draw(void);
void mc_no_data_message_draw(s32 arg0);
void mc_load_ask_message_draw(s32 index);
void mc_load_done_message_draw(void);
void mc_load_failed_message_draw(void);
void mc_not_formatted_message_draw(void);
void mc_overwrite_ask_message_draw(s32 index);
void mc_save_to_card_ask_message_draw(s32 index);
void mc_no_space_message_draw(s32 arg0);
s32 mc_save_ask_message_draw(s32 index);
void save_block_from_settings(void);
void display_settings_apply(void);
void mc_task_option_unlocked(void);
void replay_slot_infos_clear(void);

s32 overlay_flush();                            /* extern */
s32 frame_image_draw(s32);                         /* extern */
extern u8 g_mc_frame_visible;
extern s32 g_mc_message_alpha;

void mc_frame_draw(void) {
    if ((g_mc_frame_visible != 0) && (g_mc_message_alpha != 0)) {
        frame_image_draw(g_mc_message_alpha & 0xFFFF);
        overlay_flush();
    }
}

extern void menu_text_queue_plain(s32 x, s32 y, s32 value);

void mc_message_draw(s32 x, char *text, s32 unusedA2, s32 unusedA3,
                     s32 unusedT0, s32 value, s32 unusedT2)
{
    u8 *saved_state_address = reg_a0;

    reg_a0 = (u8 *)text;
    menu_text_queue_plain(0x1C0 - (s16)x, 0x18, value & 0xFFFF);
    reg_a0 = (u8 *)saved_state_address;
}

s32 cd_load_file(s32 *, s32 *);        /* extern */
extern u32 g_cd_last_read_size;
extern s8 g_mc_replay_autosave;
extern s32 g_mc_replay_list_loaded;
extern s32 g_memcard_watch_step;
extern s32 g_mc_operation_done;
extern s32 g_mc_task_step;
extern s32 g_mc_operation_phase;
extern s32 g_mc_replay_icon_size;
extern s32 g_mc_game_icon_size;
extern u8 g_mc_replay_icon_file[];
extern u8 g_mc_game_icon_file[];

void mc_init(void) {
    cd_load_file(((s32 *)g_mc_game_icon_file), (s32 *)g_mc_icon_cd_path_a);
    g_mc_game_icon_size = (s32)g_cd_last_read_size;
    cd_load_file(((s32 *)g_mc_replay_icon_file), (s32 *)g_mc_icon_cd_path_b);
    g_mc_replay_icon_size = (s32)g_cd_last_read_size;
    mc_state_reset();
    g_mc_operation_done = 0;
    g_mc_operation_phase = 0;
    g_mc_task_step = 0;
    g_mc_message_alpha = 0;
    g_memcard_watch_step = 0;
    g_mc_replay_list_loaded = 0;
    g_mc_replay_autosave = 0;
}

extern s32 g_mc_file;
extern s32 g_mc_operation;
extern s8 g_mc_auto;


void mc_save_update(s32 value) {
    g_mc_file = value;
    g_mc_operation = 0;
    g_mc_auto = 0;
    mc_operation_update();
}

extern s8 g_mc_auto;

void mc_autosave_update(s32 arg0) {
    g_mc_file = arg0;
    g_mc_auto = 1;
    g_mc_operation = 0;
    mc_operation_update();
}

void mc_load_update(s32 value) {
    g_mc_file = value;
    g_mc_operation = 1;
    g_mc_auto = 0;
    mc_operation_update();
}

void mc_autoload_update(void) {
    g_mc_operation = 4;
    g_mc_auto = 1;
    mc_operation_update();
}


void mc_startup_load_begin(void) {
    g_mc_file = 0;
    g_mc_operation = 3;
    g_mc_auto = 0;
    mc_operation_update();
}

void mc_watch_check_begin(void) {
    g_mc_operation = 6;
    g_mc_auto = 1;
    g_mc_file = 0;
    mc_operation_update();
}

void mc_replay_save_begin(s32 arg0) {
    g_mc_file = arg0;
    g_mc_operation = 0;
    g_mc_auto = 0;
    mc_operation_update();
}

void mc_replay_load_begin(s32 arg0) {
    g_mc_file = arg0;
    g_mc_operation = 1;
    g_mc_auto = 1;
    mc_operation_update();
}

void mc_replay_autosave_begin(void) {
    if (g_mc_replay_list_loaded == 0) {
        g_mc_file = 0;
        g_mc_replay_autosave = 1;
        g_mc_operation = 7;
        g_mc_auto = 1;
    }
    mc_operation_update();
}

s32 text_queue_clear_all();                            /* extern */
extern s32 g_mc_message_fade_out;

void mc_operation_update(void) {
    text_queue_clear_all();
    switch (g_mc_operation_phase) {                           /* irregular */
    case 0:
        mc_operation_begin(g_mc_operation_phase);
        break;
    case 1:
        mc_task_update_entry(g_mc_operation_phase);
        break;
    case 2:
        mc_operation_end(g_mc_operation_phase);
        break;
    }
    if (g_mc_message_fade_out == 0) {
        if (g_mc_message_alpha < 0x80) {
            g_mc_message_alpha += 8;
            return;
        }
        g_mc_message_alpha = 0x80;
        return;
    }
    if (g_mc_message_alpha > 0) {
        g_mc_message_alpha -= 8;
        return;
    }
    g_mc_message_alpha = 0;
}

extern s32 g_mc_save_succeeded;
extern s32 g_mc_load_succeeded;
extern s32 g_mc_poll_step;
extern u8 g_mc_overwrite_confirmed;
extern u8 g_mc_step;
extern u8 g_mc_task;

void mc_operation_begin() {
    g_mc_frame_visible = 1;
    g_mc_message_alpha = 0;
    g_mc_message_fade_out = 0;
    g_card_file_read_ok[0] = 0;
    g_card_file_read_ok[1] = 0;
    g_card_file_read_ok[2] = 0;
    g_card_file_read_ok[3] = 0;
    g_mc_operation_done = 0;
    g_mc_load_succeeded = 0;
    g_mc_save_succeeded = 0;
    g_mc_overwrite_confirmed = 0;
    g_mc_step = 0;
    g_mc_poll_step = 0;
    g_mc_replay_list_loaded = 0;
    g_mc_operation_phase += 1;
    switch ((u32)g_mc_operation) {
    case 0:
        g_mc_task = 0xA;
        save_block_from_settings();
        mc_buffer_checksum_put();
        break;
    case 1:
    case 4:
    case 6:
    case 7:
        g_mc_task = 0x14;
        break;
    case 2:
        g_mc_task = 0x28;
        break;
    case 3:
        g_mc_task = 0;
        break;
    case 5:
        g_mc_task = 0x46;
        break;
    case 8:
        g_mc_task = 0x50;
        break;
    }
}

typedef struct {
    u16 ship_types[5];
    u16 power_styles[5];
    u16 loops[5];
    u16 stages[5];
    u16 hits[5];
    /* 0x32 */ u8 unused_32[2];
    s32 names[15];
    s32 scores[5];
    u16 score_tops[5];
    u16 continues[5];
} SavedRanking;

typedef struct {
    SavedRanking main_ranking;
    SavedRanking death_label_ranking;
    u8 death_label_ranking_texts[5][30];
    u8 main_ranking_texts[5][30];
    u8 coin_mode;
    u8 continue_enabled;
    u8 demo_sound;
    u8 chute_type;
    u8 screen_mode;
    u8 difficulty;
    u8 extend;
    u8 ship_stock;
    u8 rapid_fire;
    u8 slowdown_setting;
    u8 pad_vib_state_p1;
    u8 pad_vib_state_p2;
    u16 wallpaper;
    u8 pad_vib_enabled;
    u8 autosave;
    u8 button_map[2][4];
    s8 display_offset_x;
    s8 display_offset_y;
    s8 stage_select_unlocked;
    /* 0x277 */ u8 unused_277;
    s16 unlocked_options;
    /* 0x27A */ u8 unused_27A[2];
    s32 stage_ranking_scores[10][4][5];
    s8 bgm_alternate_set;
    s8 screen_wide;
    s8 replay_save;
    s8 screen_variant;
    s8 stage_map_enabled;
    /* 0x5A1 */ u8 unused_5A1[3];
} SavedSettings;

typedef struct {
    SavedSettings settings;
    s32 checksum;
    /* 0x5A8 */ u8 other_5A8[0x400];
} SettingsCardFile;

typedef struct {
    SettingsCardFile file;
    /* 0x9A8 */ u8 unused_9A8[8];
} SettingsCardBuffer;

extern SettingsCardBuffer g_mc_save_buf;
extern SettingsCardBuffer g_save_snapshot;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(SavedRanking) == 0x98, "saved ranking size");
_Static_assert(offsetof(SavedSettings, button_map) == 0x26C, "saved button mapping offset");
_Static_assert(offsetof(SavedSettings, stage_ranking_scores) == 0x27C, "saved stage rankings offset");
_Static_assert(offsetof(SettingsCardFile, checksum) == 0x5A4, "settings checksum offset");
_Static_assert(sizeof(SettingsCardFile) == 0x9A8, "settings card transfer size");
_Static_assert(sizeof(SettingsCardBuffer) == 0x9B0, "settings card buffer size");
#endif


void mc_buffer_checksum_put(void) {
    s32 size;
    s32 i;
    s8 *data;
    s32 sum;

    switch ((u32)g_mc_file) {
    case 0:
        data = ((s8 *)&g_mc_save_buf.file.settings);
        size = sizeof(SavedSettings);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        size = sizeof(ReplayPayload);
        data = ((s8 *)&g_replay_file_loaded);
        break;
    }
    sum = 0;
    for (i = 0; i < size; i++) {
        sum ^= *data++;
    }
    printf("put flg[%d]size[%d]sum[%x]\n", (u32)g_mc_file, size, sum);
    switch ((u32)g_mc_file) {
    case 0:
        g_mc_save_buf.file.checksum = sum;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        g_replay_file_loaded.checksum = sum;
        break;
    }
}


s32 mc_buffer_checksum_check(void) {
    s32 size;
    s32 i;
    s8 *data;
    s32 sum;
    s32 result;

    switch ((u32)g_mc_file) {
    case 0:
        data = ((s8 *)&g_mc_save_buf.file.settings);
        size = sizeof(SavedSettings);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        size = sizeof(ReplayPayload);
        data = ((s8 *)&g_replay_file_loaded);
        break;
    }
    sum = 0;
    for (i = 0; i < size; i++) {
        sum ^= *data++;
    }
    printf("flg[%d]size[%d]sum[%x]\n", (u32)g_mc_file, size, sum);
    result = 0;
    switch ((u32)g_mc_file) {
    case 0:
        if (g_mc_save_buf.file.checksum != sum) {
            result = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (g_replay_file_loaded.checksum != sum) {
            result = 1;
        }
        break;
    }
    return result;
}


void mc_operation_end() {
    mc_state_reset();
    g_mc_frame_visible = 0;
    g_mc_operation_done = 1;
    g_mc_operation_phase = 0;
    g_mc_task_step = 0;
    g_mc_replay_list_loaded = 0;
    g_mc_replay_autosave = 0;
}


void mc_task_update_entry() {
    mc_task_update();
}

extern s32 g_mc_port;
extern s32 g_mc_slot;
extern s32 g_mc_info_call_result;
extern s32 g_mc_card_formatted;
extern s32 g_mc_card_free_kilobytes;
extern s32 g_mc_card_type;

s32 mc_card_info_wait(s32 arg0) {
    s32 sceMcSync(s32, s32, s32 *);
#ifndef DDPDOJ_PC
    s32 sceMcGetInfo(s32, s32, s32 *, u8 *, s32 *);
#endif
    s32 result;
    s32 ret;
    s32 tries;

    tries = 0;
retry:
#ifdef DDPDOJ_PC
    g_mc_info_call_result = sceMcGetInfo(g_mc_port, g_mc_slot, &g_mc_card_type, &g_mc_card_free_kilobytes, &g_mc_card_formatted);
#else
    g_mc_info_call_result = sceMcGetInfo(g_mc_port, g_mc_slot, &g_mc_card_type, &(*(u8 *)&g_mc_card_free_kilobytes), &g_mc_card_formatted);
#endif
    if (g_mc_info_call_result != 0) {
        sceGsSyncV(0);
        sceMcSync(0, 0, &result);
        goto retry;
    }
    sceMcSync(0, 0, &result);
    ret = 0;
    switch (result) {
    case 0:
        if (g_mc_card_formatted == 0) {
            ret = 1;
        }
        if (g_mc_card_type != 2) {
            ret = 2;
        }
        break;
    case -1:
    case -2:
        ret = 4;
        break;
    default:
        ret = 3;
        break;
    }
    if (ret != 0 && (arg0 != 1 || ret != 4)) {
        sceGsSyncV(0);
        tries++;
        if (tries < 6) {
            goto retry;
        }
    }
    return ret;
}

extern s32 g_mc_card_free_kilobytes;
extern s32 g_mc_poll_error;
extern s32 g_mc_poll_retries;

void mc_card_present_poll(s32 arg0) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 result;
    s32 error;

    switch (g_mc_poll_step) {
    case 0:
        if (sceMcSync(1, 0, &result) != 0) {
            g_mc_poll_error = 0;
            g_mc_poll_retries = 6;
            g_mc_poll_step += 1;
        }
        break;
    case 1:
        g_mc_info_call_result = sceMcGetInfo(g_mc_port, g_mc_slot, &g_mc_card_type, &g_mc_card_free_kilobytes, &g_mc_card_formatted);
        if (g_mc_info_call_result == 0) {
            g_mc_poll_step += 1;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &result) != 0) {
            error = 0;
            switch (result) {
            case 0:
                if (g_mc_card_formatted == 0) {
                    error = 1;
                }
                if (g_mc_card_type != 2) {
                    error = 2;
                }
                break;
            case -1:
            case -2:
                error = 4;
                break;
            default:
                error = 3;
                break;
            }
            g_mc_poll_error = error;
            if ((error == 0) || ((arg0 == 1) && (error == 4))) {
                g_mc_poll_step = 0;
                g_mc_poll_retries = 0;
            } else {
                g_mc_poll_step = 1;
                g_mc_poll_retries -= 1;
                if (g_mc_poll_retries <= 0) {
                    g_mc_poll_step = 0;
                    g_mc_poll_retries = 0;
                }
            }
        }
        break;
    }
}

extern u8 g_mc_message_variant;

void mc_title_draw(void) {
    void mc_message_draw(s32 x, char *text, s32 a, s32 b, s32 c, s32 d, s32 e);
    if (g_mc_auto != 0) {
        mc_message_draw(0x64, g_mc_msg_title_auto[g_mc_operation], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
    } else {
        mc_message_draw(0x64, g_mc_msg_title[g_mc_operation], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
    }
    mc_message_draw(0x78, g_mc_msg_slot_name[g_mc_message_variant], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}

extern u8 g_mc_task;

void mc_task_update(void) {
    switch (g_mc_task) {
    case 0x0:
        mc_state_reset();
        g_mc_task = 0x32;
        break;
    case 0x1:
        break;
    case 0x2:
        mc_task_finish();
        break;
    case 0xA:
        mc_task_save_ask();
        break;
    case 0xB:
        mc_task_save_check_card();
        break;
    case 0xC:
        mc_task_make_directory();
        break;
    case 0xD:
        mc_task_overwrite_ask();
        break;
    case 0x10:
        mc_task_write();
        break;
    case 0x11:
        mc_task_save_continue_ask();
        break;
    case 0x12:
        mc_task_save_confirm();
        break;
    case 0x14:
        mc_task_load_ask();
        break;
    case 0x15:
        mc_task_load_check_card();
        break;
    case 0x16:
        mc_task_read();
        break;
    case 0x17:
        mc_task_read_checked();
        break;
    case 0x19:
        mc_task_load_continue_ask();
        break;
    case 0x1B:
        mc_task_replay_list();
        break;
    case 0x1E:
        mc_task_format_ask();
        break;
    case 0x1F:
        mc_task_format();
        break;
    case 0x28:
        mc_task_unformat_ask();
        break;
    case 0x29:
        mc_task_unformat();
        break;
    case 0x32:
        mc_task_startup_check();
        break;
    case 0x46:
        mc_task_no_system_data();
        break;
    case 0x50:
        mc_task_option_unlocked();
        break;
    }
}

void sfx_explosion_air_small(void);
void sfx_extend(void);
void sfx_countdown(void);
void sfx_confirm(void);

void menu_sfx_play(s32 arg0) {
    if (arg0 == 2) {
        sfx_confirm();
        return;
    }
    if (arg0 == 1) {
        sfx_countdown();
    } else if (arg0 == 10) {
        sfx_extend();
    } else if (arg0 == 11) {
        sfx_explosion_air_small();
    }
}

extern u8 g_memcard_watch_delay;
extern u8 g_mc_wait_timer;
extern u8 g_mc_choice;
extern u8 g_mc_wait;
extern s8 mc_state_reset_state;

void mc_state_reset(void) {
    mc_state_reset_state = 0;
    g_mc_message_variant = 0;
    g_mc_choice = 1;
    g_mc_step = 0;
    g_memcard_watch_delay = 0;
    g_mc_wait_timer = 0;
    g_mc_wait = 0;
    g_mc_overwrite_confirmed = 0;
    g_mc_poll_retries = 0;
    g_mc_poll_step = 0;
    g_mc_poll_error = 0;
}

void mc_task_finish(void) {
    mc_title_draw();
    g_mc_message_variant = 0;
    g_mc_port = 0;
    g_mc_slot = 0;
    g_mc_step = 0;
    if (g_mc_operation == 0) {
        g_mc_task = 0xB;
    } else {
        if ((g_mc_operation == 1) || (g_mc_operation == 4) || (g_mc_operation == 6) || (g_mc_operation == 7)) {
            g_mc_task = 0x15;
        } else {
            g_mc_task = 0x29;
        }
    }
}

extern u16 g_mc_cursor_target_x;
extern u16 g_mc_choice_y;
extern u16 g_mc_cursor_x;
extern u8 g_mc_choice_cursor;
extern u8 g_mc_choice;
extern u8 g_mc_step;
void mc_task_save_ask(void) {
    s32 temp_v0;
    s32 var_v1;

    if (g_mc_auto != 0) {
        g_mc_step = 0;
        g_mc_task = 2;
        return;
    }
    mc_title_draw();
    mc_save_to_card_ask_message_draw(g_mc_file);
    switch (g_mc_step) {                           /* irregular */
    case 0:
        g_mc_choice = 1;
        g_mc_step += 1;
        g_mc_choice_y = 0xCE;
        g_mc_cursor_x = 0x144;
        /* fallthrough */
    case 1:
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 3;
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 0xEA;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 0x144;
            }
        }
        break;
    case 2:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 1;
        } else {
            temp_v0 = g_mc_cursor_target_x - g_mc_cursor_x;
            var_v1 = temp_v0 >> 1;
            if (temp_v0 < 0) {
                var_v1 = (s32) (temp_v0 + 1) >> 1;
            }
            if (var_v1 == 0) {
                var_v1 = 1;
                if (g_mc_choice == 0) {
                    var_v1 = -1;
                }
            }
            g_mc_cursor_x += var_v1 & 0xFFFF;
        }
        break;
    case 3:
        g_mc_step = 0;
        if (g_mc_choice == 1) {
            g_mc_step = 4;
        } else {
            g_mc_task = 2;
        }
        break;
    case 4:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
    mc_choice_draw();
}
extern u8 g_mc_wait;

void mc_task_save_check_card(void) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 sceMcGetDir(s32 arg0, s32 arg1, char * arg2, s32 arg3, s32 arg4, void *arg5);
    s32 strcmp(const char *a, const char *b);
    s32 result;
    s32 missing;
    s32 i;
    s32 offset;
    s32 offset2;
    s32 j;
    CardDirectoryEntry *entry;

    mc_title_draw();
    if ((g_mc_step != 0) && ((g_mc_step < 10) || (g_mc_step > 60))) {
        mc_checking_message_draw();
    }
    switch (g_mc_step) {
    case 0:
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 3:
            case 4:
                g_mc_step = 20;
                break;
            default:
                g_mc_step += 1;
                g_mc_wait = 60;
                break;
            }
        }
        break;
    case 1:
        if (g_mc_wait != 0) {
            g_mc_wait -= 1;
        } else {
            g_mc_step += 1;
        }
        break;
    case 2:
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 0:
                g_mc_step += 1;
                g_mc_wait = 10;
                break;
            case 1:
                g_mc_step = 0;
                g_mc_task = 30;
                break;
            case 2:
                g_mc_step = 30;
                break;
            case 3:
            case 4:
                g_mc_step = 20;
                break;
            }
        }
        break;
    case 3:
        if (sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_patterns[g_mc_file], 0, 5, g_card_directory) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 10;
        }
        break;
    case 4:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                if (g_mc_card_free_kilobytes < g_mc_needed_kilobytes[g_mc_file * 2]) {
                    g_mc_step = 50;
                } else {
                    g_mc_step = 0;
                    g_mc_task = 18;
                }
                break;
            }
            g_mc_step += 1;
            g_mc_wait = 10;
        }
        break;
    case 5:
        missing = 1;
        for (i = 0, offset = 0; i < 5; i++, offset += sizeof(CardDirectoryEntry)) {
            if (g_mc_file == 0) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233") == 0) && (entry->size == 0x9A8)) {
                    missing = 0;
                }
            }
            if (g_mc_file == 1) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY1") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 2) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY2") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 3) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY3") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 4) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY4") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 5) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY5") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 6) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY6") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 7) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY7") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 8) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY8") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 9) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY9") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
            if (g_mc_file == 10) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset);
                if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY10") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                    missing = 0;
                }
            }
        }
        for (j = 0, offset2 = 0; j < 5; j++, offset2 += sizeof(CardDirectoryEntry)) {
            if (g_mc_file == 0) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233") == 0) {
                    printf("--net file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 1) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY1") == 0) {
                    printf("--replay1 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 2) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY2") == 0) {
                    printf("--replay2 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 3) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY3") == 0) {
                    printf("--replay3 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 4) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY4") == 0) {
                    printf("--replay4 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 5) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY5") == 0) {
                    printf("--replay5 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 6) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY6") == 0) {
                    printf("--replay6 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 7) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY7") == 0) {
                    printf("--replay7 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 8) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY8") == 0) {
                    printf("--replay8 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 9) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY9") == 0) {
                    printf("--replay9 file size[%d]--\n", entry->size);
                }
            }
            if (g_mc_file == 10) {
                entry = (CardDirectoryEntry *)((u8 *)g_card_directory + offset2);
                if (strcmp(entry->name, (char *)"BISLPS-25233REPLAY10") == 0) {
                    printf("--replay10 file size[%d]--\n", entry->size);
                }
            }
        }
        if (missing != 0) {
            g_mc_step = 35;
        } else {
            g_mc_step = 0;
            g_mc_task = 13;
        }
        break;
    case 40:
        g_mc_step = 0;
        g_mc_task = 17;
        break;
    case 10:
        mc_save_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 40;
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 40;
        }
        break;
    case 30:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 40;
        }
        break;
    case 35:
        if (g_mc_file == 0) {
            mc_damaged_message_draw(1, 0);
        } else {
            mc_damaged_message_draw(1, g_mc_file);
        }
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 40;
        }
        break;
    case 50:
        mc_no_space_message_draw(g_mc_file);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 40;
        }
        break;
    }
}

s32 sceMcMkdir(s32 arg0, s32 arg1, char * arg2);
extern u8 g_mc_overwrite_confirmed;

void mc_task_make_directory(void) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 result;

    mc_title_draw();
    if (g_mc_step == 1) {
        mc_busy_message_draw(0);
    }
    switch (g_mc_step) {
    case 0:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if (g_mc_poll_error != 0) {
                g_mc_step = 20;
                break;
            }
            g_mc_save_succeeded = 0;
            if (sceMcMkdir(g_mc_port, g_mc_slot, g_mc_dir_names[g_mc_file]) == 0) {
                g_mc_step += 1;
                break;
            }
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 30;
            }
        }
        break;
    case 1:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                g_mc_overwrite_confirmed = 0;
                g_mc_task = 16;
                g_mc_step = 0;
            } else {
                g_mc_step = 30;
            }
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 17;
        }
        break;
    case 30:
        mc_save_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 17;
        }
        break;
    }
}

extern u16 g_mc_choice_y;
extern u8 g_mc_choice_cursor;
extern u8 g_memcard_watch_delay;
extern u8 g_mc_wait_timer;

void mc_task_save_confirm(void) {
    s32 diff;
    s32 step;

    mc_title_draw();
    if ((g_mc_step != 20) && (g_mc_step != 0)) {
        mc_save_ask_message_draw(g_mc_file);
        mc_choice_draw();
    }
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 1;
        g_mc_wait_timer = 3;
        g_mc_choice_y = 206;
        g_mc_cursor_x = 324;
        g_mc_step += 1;
        g_memcard_watch_delay = 0;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        if (g_memcard_watch_delay > 60) {
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                g_memcard_watch_delay = 0;
                if (g_mc_poll_error != 0) {
                    g_mc_step = 20;
                    break;
                }
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 4;
            if (g_mc_poll_retries == 0) {
                g_mc_poll_step = 0;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 3:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 2;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 4:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if (g_mc_poll_error != 0) {
                g_mc_step = 20;
                break;
            }
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_task = 17;
            } else {
                g_mc_task = 12;
            }
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 17;
        }
        break;
    }
}


void mc_task_overwrite_ask(void) {
    s32 diff;
    s32 step;

    mc_title_draw();
    if ((g_mc_step != 20) && (g_mc_step != 0)) {
        mc_overwrite_ask_message_draw(g_mc_file);
        mc_choice_draw();
    }
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 1;
        g_mc_wait_timer = 3;
        g_mc_choice_y = 206;
        g_mc_cursor_x = 324;
        g_mc_step += 1;
        g_memcard_watch_delay = 0;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        if (g_memcard_watch_delay > 60) {
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                g_memcard_watch_delay = 0;
                if (g_mc_poll_error != 0) {
                    g_mc_step = 20;
                    break;
                }
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 4;
            if (g_mc_poll_retries == 0) {
                g_mc_poll_step = 0;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 3:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 2;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 4:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if (g_mc_poll_error != 0) {
                g_mc_step = 20;
                break;
            }
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_task = 17;
            } else {
                g_mc_overwrite_confirmed = 1;
                g_mc_task = 16;
            }
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 17;
        }
        break;
    }
}


void mc_task_write(void) {
    switch ((u32)g_mc_file) {
    case 0:
        mc_task_write_game();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        mc_task_write_replay();
        break;
    }
}

typedef struct {
    char *name[3];
} NameSet;

s32 sceMcWrite(s32 arg0, void *arg1, s32 arg2);
#ifndef DDPDOJ_PC
char *strcpy(char *dst, const char *src);
#endif
extern s32 g_mc_fd;
typedef struct {
    /* 0x000 */ char magic[4];
    /* 0x004 */ u16 reserved_04;
    /* 0x006 */ u16 title_line_break;
    /* 0x008 */ u32 reserved_08;
    /* 0x00C */ u32 transparency;
    /* 0x010 */ s32 background[4][4];
    /* 0x050 */ f32 light_directions[3][4];
    /* 0x080 */ f32 light_colors[3][4];
    /* 0x0B0 */ f32 ambient[4];
    /* 0x0C0 */ char title[68];
    /* 0x104 */ char view[64];
    /* 0x144 */ char copy[64];
    /* 0x184 */ char remove[64];
    /* 0x1C4 */ u8 reserved_1C4[512];
} CardIcon;

extern CardIcon g_mc_icon;
extern u8 g_mc_game_icon_file[];
void mc_task_write_game(void) {
    s32 sceMcOpen(s32 arg0, s32 arg1, char *arg2, s32 arg3);
    s32 sceMcClose(s32 arg0);
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 result;
    NameSet names = { "icon1.ico", "icon1.ico", "icon1.ico" };

    mc_title_draw();
    switch (g_mc_step) {   
    case 0x0:
        g_mc_save_succeeded = 0;
        g_mc_step += 1;
        g_mc_wait_timer = 0x3C;
        break;
    case 0x1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_wait = 0xA;
            if (g_mc_overwrite_confirmed == 0) {
                g_mc_step += 1;
            } else {
                g_mc_step = 0x24;
            }
        }
        break;
    case 0x2:
        if (sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233", "icon.sys"), 0x203) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x3:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
            }
        }
        break;
    case 0x4:
        memset(&g_mc_icon, 0, sizeof(g_mc_icon));
        strcpy((char *)&g_mc_icon, (char *)"PS2D");
        strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生ゲームデータ"));
        g_mc_icon.title_line_break = 0xE;
        g_mc_icon.transparency = 0x60;
        memcpy(g_mc_icon.background, g_mc_icon_bg_color, 0x40);
        memcpy(g_mc_icon.light_directions, g_mc_icon_light_dir, 0x30);
        memcpy(g_mc_icon.light_colors, g_mc_icon_light_color, 0x30);
        memcpy(g_mc_icon.ambient, g_mc_icon_ambient, 0x10);
        strcpy(g_mc_icon.view, names.name[0]);
        strcpy(g_mc_icon.copy, names.name[1]);
        strcpy(g_mc_icon.remove, names.name[2]);
        g_mc_step += 1;
        g_mc_wait = 0xA;
        break;
    case 0x5:
        if (sceMcWrite(g_mc_fd, &g_mc_icon, sizeof(g_mc_icon)) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x6:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x7:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x8:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step += 1;
            }
        }
        break;
    case 0x9:
        printf("icon1 start[%d]\n", g_mc_game_icon_size);
        g_mc_step += 1;
        g_mc_wait = 0xA;
        break;
    case 0xA:
        if (sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233", "icon1.ico"), 0x203) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xB:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0xC:
        if (sceMcWrite(g_mc_fd, g_mc_game_icon_file, g_mc_game_icon_size) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xD:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0xE:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xF:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step = 0x24;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x24:
        if (sceMcOpen(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 0x203) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x25:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x26:
        if (sceMcWrite(g_mc_fd, &g_mc_save_buf.file, sizeof(SettingsCardFile)) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x27:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x28:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x29:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step = 0x32;
                menu_sfx_play(0xA);
                g_mc_wait = 0x3C;
            }
        }
        break;
    case 0x32:
        mc_message_draw(0xC8, g_mc_msg_save_done, 0, 0x14, 0xE, g_mc_message_alpha, 0x64);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step += 1;
        }
        break;
    case 0x33:
        g_mc_save_succeeded = 1;
        g_mc_step += 1;
        break;
    case 0x34:
        g_mc_message_fade_out = 1;
        if ((s32) g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 0x2D:
        menu_sfx_play(0xB);
        g_mc_step += 1;
    case 0x2E:
        mc_save_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 0x11;
        }
        break;
    case 0x30:
        menu_sfx_play(0xB);
        g_mc_step += 1;
    case 0x31:
        mc_no_space_message_draw(0);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 0x11;
        }
        break;
    }
    if ((g_mc_task == 0x10) && ((s32) g_mc_step < 0x2A)) {
        mc_busy_message_draw(0);
    }
}

extern u8 g_mc_replay_icon_file[];
void mc_task_write_replay(void) {
    s32 sceMcOpen(s32 arg0, s32 arg1, char *arg2, s32 arg3);
    s32 sceMcClose(s32 arg0);
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 ret;
    s32 result;
    NameSet names = { "icon1.ico", "icon1.ico", "icon1.ico" };

    mc_title_draw();
    switch (g_mc_step) {   
    case 0x0:
        g_mc_save_succeeded = 0;
        g_mc_step += 1;
        g_mc_wait_timer = 0x3C;
        break;
    case 0x1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_wait = 0xA;
            if (g_mc_overwrite_confirmed == 0) {
                g_mc_step += 1;
            } else {
                g_mc_step = 0x24;
            }
        }
        break;
    case 0x2:
        if (g_mc_file == 1) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY1", "icon.sys"), 0x203);
        }
        if (g_mc_file == 2) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY2", "icon.sys"), 0x203);
        }
        if (g_mc_file == 3) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY3", "icon.sys"), 0x203);
        }
        if (g_mc_file == 4) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY4", "icon.sys"), 0x203);
        }
        if (g_mc_file == 5) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY5", "icon.sys"), 0x203);
        }
        if (g_mc_file == 6) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY6", "icon.sys"), 0x203);
        }
        if (g_mc_file == 7) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY7", "icon.sys"), 0x203);
        }
        if (g_mc_file == 8) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY8", "icon.sys"), 0x203);
        }
        if (g_mc_file == 9) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY9", "icon.sys"), 0x203);
        }
        if (g_mc_file == 10) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY10", "icon.sys"), 0x203);
        }
        if (ret == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x3:
        ret = sceMcSync(1, 0, &result);
        if (ret != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
            }
        }
        break;
    case 0x4:
        memset(&g_mc_icon, 0, sizeof(g_mc_icon));
        strcpy((char *)&g_mc_icon, (char *)"PS2D");
        if (g_mc_file == 1) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ１"));
        }
        if (g_mc_file == 2) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ２"));
        }
        if (g_mc_file == 3) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ３"));
        }
        if (g_mc_file == 4) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ４"));
        }
        if (g_mc_file == 5) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ５"));
        }
        if (g_mc_file == 6) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ６"));
        }
        if (g_mc_file == 7) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ７"));
        }
        if (g_mc_file == 8) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ８"));
        }
        if (g_mc_file == 9) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ９"));
        }
        if (g_mc_file == 10) {
            strcpy(g_mc_icon.title, (char *)SJIS("怒首領蜂大往生リプレイデータ１０"));
        }
        g_mc_icon.title_line_break = 0xE;
        g_mc_icon.transparency = 0x60;
        memcpy(g_mc_icon.background, g_mc_icon_bg_color, 0x40);
        memcpy(g_mc_icon.light_directions, g_mc_icon_light_dir, 0x30);
        memcpy(g_mc_icon.light_colors, g_mc_icon_light_color, 0x30);
        memcpy(g_mc_icon.ambient, g_mc_icon_ambient, 0x10);
        strcpy(g_mc_icon.view, names.name[0]);
        strcpy(g_mc_icon.copy, names.name[1]);
        strcpy(g_mc_icon.remove, names.name[2]);
        g_mc_step += 1;
        g_mc_wait = 0xA;
        break;
    case 0x5:
        if (sceMcWrite(g_mc_fd, &g_mc_icon, sizeof(g_mc_icon)) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x6:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x7:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x8:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step += 1;
            }
        }
        break;
    case 0x9:
        printf("icon1 start[%d]\n", g_mc_replay_icon_size);
        g_mc_step += 1;
        g_mc_wait = 0xA;
        break;
    case 0xA:
        if (g_mc_file == 1) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY1", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 2) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY2", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 3) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY3", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 4) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY4", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 5) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY5", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 6) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY6", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 7) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY7", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 8) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY8", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 9) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY9", "icon1.ico"), 0x203);
        }
        if (g_mc_file == 10) {
            ret = sceMcOpen(g_mc_port, g_mc_slot, CARD_ICON_PATH("/BISLPS-25233REPLAY10", "icon1.ico"), 0x203);
        }
        if (ret == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xB:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0xC:
        if (sceMcWrite(g_mc_fd, g_mc_replay_icon_file, g_mc_replay_icon_size) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xD:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0xE:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0xF:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step = 0x24;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x24:
        if (sceMcOpen(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 0x203) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x25:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_fd = result;
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x26:
        if (sceMcWrite(g_mc_fd, &g_replay_file_loaded, sizeof(ReplayCardFile)) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x27:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (result == -3) {
                    g_mc_step = 0x30;
                } else {
                    g_mc_step = 0x2D;
                }
            } else {
                g_mc_step += 1;
                g_mc_wait = 0xA;
            }
        }
        break;
    case 0x28:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 0x2D;
            }
        }
        break;
    case 0x29:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 0x2D;
            } else {
                g_mc_step = 0x32;
                menu_sfx_play(0xA);
                g_mc_wait = 0x3C;
            }
        }
        break;
    case 0x32:
        mc_message_draw(0xC8, g_mc_msg_save_done, 0, 0x14, 0xE, g_mc_message_alpha, 0x64);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step += 1;
        }
        break;
    case 0x33:
        g_mc_save_succeeded = 1;
        g_mc_step += 1;
        break;
    case 0x34:
        g_mc_message_fade_out = 1;
        if ((s32) g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 0x2D:
        menu_sfx_play(0xB);
        g_mc_step += 1;
    case 0x2E:
        mc_save_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 0x11;
        }
        break;
    case 0x30:
        menu_sfx_play(0xB);
        g_mc_step += 1;
    case 0x31:
        mc_no_space_message_draw(g_mc_file);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 0x11;
        }
        break;
    }
    if ((g_mc_task == 0x10) && ((s32) g_mc_step < 0x2A)) {
        mc_busy_message_draw(0);
    }
}


void mc_task_save_continue_ask(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 diff;
    s32 step;

    mc_title_draw();
    mc_message_draw(200, g_mc_msg_save_continue, 0, 20, 14, g_mc_message_alpha, 100);
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 0;
        g_mc_step += 1;
        g_mc_choice_y = 180;
        g_mc_cursor_x = 214;
    case 1:
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 3;
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 214;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 304;
            }
        }
        break;
    case 2:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 1;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 3:
        g_mc_step = 0;
        if (g_mc_choice == 1) {
            g_mc_step = 4;
        } else {
            g_mc_task = 2;
        }
        break;
    case 4:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
    mc_choice_draw();
}


void mc_task_load_ask(void) {
    s32 diff;
    s32 step;

    if (g_mc_operation == 4) {
        if (g_mc_auto != 0) {
            g_mc_step = 0;
            g_mc_task = 2;
            return;
        }
        mc_title_draw();
        mc_load_ask_message_draw(11);
    } else {
        if (g_mc_auto != 0) {
            g_mc_step = 0;
            g_mc_task = 2;
            return;
        }
        mc_title_draw();
        mc_load_ask_message_draw(g_mc_file);
    }
    switch (g_mc_step) {
    case 0:
        if (g_mc_operation == 4) {
            g_mc_choice = 1;
            g_mc_cursor_x = 324;
        } else {
            g_mc_choice = 1;
            g_mc_cursor_x = 324;
        }
        g_mc_choice_y = 206;
        g_mc_step += 1;
    case 1:
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_step = 3;
            } else {
                g_mc_task = 2;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 2:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 1;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 3:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
    mc_choice_draw();
}

extern s32 mc_task_load_check_card_state;

void mc_task_load_check_card(void) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 sceMcGetDir(s32 arg0, s32 arg1, char * arg2, s32 arg3, s32 arg4, void *arg5);
    s32 result;
    s32 error;

    mc_title_draw();
    switch (g_mc_step) {
    case 0:
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 3:
            case 4:
                g_mc_step = 20;
                break;
            default:
                g_mc_wait = 60;
                g_mc_step += 1;
                break;
            }
        }
        break;
    case 1:
        mc_checking_message_draw();
        if (g_mc_wait != 0) {
            g_mc_wait -= 1;
        } else {
            g_mc_step += 1;
        }
        break;
    case 2:
        mc_checking_message_draw();
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 0:
                g_mc_wait = 10;
                g_mc_step += 1;
                if (g_mc_operation == 4) {
                    g_mc_step = 60;
                }
                if ((g_mc_operation == 6) || (g_mc_operation == 7)) {
                    g_mc_step = 0;
                    g_mc_task = 27;
                }
                break;
            case 1:
                g_mc_step = 40;
                break;
            case 2:
                g_mc_step = 30;
                break;
            case 3:
            case 4:
                g_mc_step = 20;
                break;
            }
        }
        break;
    case 3:
        if (sceMcGetDir(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 0, 99, g_card_directory) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 10;
        }
        break;
    case 4:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                g_mc_step = 50;
            } else {
                g_mc_step = 5;
            }
        }
        break;
    case 5:
        printf("--file size[%d]--\n", g_card_directory[0].size);
        error = 0;
        if (g_mc_file == 0) {
            if (g_card_directory[0].size != 2472) {
                error = 1;
            }
        }
        if (((u32)(g_mc_file - 1) <= 8) || (g_mc_file == 10)) {
            if (g_card_directory[0].size != sizeof(ReplayCardFile)) {
                error = 1;
            }
        }
        if (error != 0) {
            g_mc_step = 35;
        } else {
            g_mc_step = 0;
            g_mc_task = 22;
        }
        break;
    case 9:
        if ((g_mc_operation == 4) && (g_mc_auto != 0)) {
            g_mc_step = 67;
            break;
        }
        if (g_mc_auto != 0) {
            g_mc_step = 67;
        } else {
            g_mc_step = 0;
            g_mc_task = 25;
        }
        break;
    case 60:
        mc_task_load_check_card_state = 0;
        if (sceMcGetDir(g_mc_port, g_mc_slot, g_mc_file_paths[0], 0, 99, g_card_directory) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 10;
        }
        break;
    case 61:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_load_check_card_state += 1;
            }
            g_mc_wait = 10;
            g_mc_step += 1;
        }
        break;
    case 62:
        g_mc_wait = 180;
        g_mc_step = 0;
        if (mc_task_load_check_card_state == 1) {
            g_mc_step = 66;
        } else {
            g_mc_task = 23;
        }
        break;
    case 66:
        mc_no_data_message_draw(11);
        if (g_mc_auto != 0) {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step += 1;
            }
        } else {
            mc_confirm_button_draw();
            if (g_pad_trigger[2] & 0x20) {
                g_mc_step = 9;
            }
        }
        break;
    case 67:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 10:
        mc_load_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    case 30:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    case 35:
        if (g_mc_file == 0) {
            mc_damaged_message_draw(0, 0);
        } else {
            mc_damaged_message_draw(0, g_mc_file);
        }
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    case 40:
        mc_not_formatted_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    case 50:
        mc_no_data_message_draw(g_mc_file);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 9;
        }
        break;
    }
}

extern s32 mc_task_read_state;
extern s32 mc_task_read_state_2;

void mc_task_read(void) {
    s32 sceMcOpen(s32 arg0, s32 arg1, char * arg2, s32 arg3);
    s32 sceMcClose(s32 arg0);
    s32 sceMcRead(s32 arg0, void *arg1, s32 arg2);
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 result;
    s32 status;

    mc_title_draw();
    switch (g_mc_step) {
    case 0:
        g_mc_load_succeeded = 0;
        g_mc_step += 1;
        mc_task_read_state_2 = 0;
        mc_task_read_state = 0x414;
        g_mc_wait_timer = 60;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_wait = 10;
            g_mc_step += 1;
        }
        break;
    case 2:
        status = sceMcOpen(g_mc_port, g_mc_slot, g_mc_file_paths[(u32)g_mc_file], 3);
        if (status == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 30;
            }
        }
        break;
    case 3:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 30;
            } else {
                g_mc_fd = result;
                g_mc_wait = 10;
                g_mc_step += 1;
            }
        }
        break;
    case 4:
        switch ((u32)g_mc_file) {
        case 0:
            status = sceMcRead(g_mc_fd, &g_mc_save_buf.file, sizeof(SettingsCardFile));
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            status = sceMcRead(g_mc_fd, &g_replay_file_loaded, sizeof(ReplayCardFile));
            break;
        }
        if (status == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 30;
            }
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &result) != 0) {
            g_mc_step += 1;
            g_mc_wait = 10;
        }
        break;
    case 6:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
        } else {
            g_mc_wait -= 1;
            if (g_mc_wait == 0) {
                g_mc_step = 30;
            }
        }
        break;
    case 7:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 30;
            } else {
                g_mc_wait = 10;
                if (mc_buffer_checksum_check() == 0) {
                    g_mc_step = 10;
                } else {
                    g_mc_step = 30;
                }
            }
        }
        break;
    case 8:
        g_mc_step = 10;
        break;
    case 9:
        sceMcSync(0, 0, &result);
        if (result < 0) {
            g_mc_step = 30;
        } else {
            g_mc_step += 1;
        }
        break;
    case 10:
        menu_sfx_play(10);
        g_mc_wait = 60;
        g_mc_step += 1;
        break;
    case 11:
        mc_load_done_message_draw();
        if ((u8)g_mc_replay_autosave != 0) {
            g_mc_wait -= 1;
            if ((s32)g_mc_wait <= 0) {
                g_mc_step += 1;
            }
        } else {
            mc_confirm_button_draw();
            if (g_pad_trigger[2] & 0x20) {
                g_mc_step += 1;
            }
        }
        break;
    case 12:
        g_mc_load_succeeded = 1;
        g_mc_step += 1;
        break;
    case 13:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 30:
        menu_sfx_play(11);
        g_mc_step += 1;
    case 31:
        mc_load_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            if (g_mc_auto != 0) {
                g_mc_step = 13;
            } else {
                g_mc_step = 0;
                g_mc_task = 25;
            }
        }
        break;
    }
    if ((g_mc_step < 8) && (g_mc_task == 22)) {
        mc_busy_message_draw(1);
    }
}


void mc_task_read_checked(void) {
    s32 i;
    s32 count;

    mc_title_draw();
    switch (g_mc_task_step) {
    case 0:
        g_card_file_read_ok[0] = 0;
        g_mc_task_step += 1;
        g_card_file_read_ok[1] = 0;
        g_mc_wait_timer = 60;
        g_card_file_read_ok[2] = 0;
        g_mc_step = 0;
        g_card_file_read_ok[3] = 0;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_task_step += 1;
        }
        break;
    case 2:
        g_mc_file = 0;
        mc_read_step();
        break;
    case 3:
        g_mc_task_step += 1;
        break;
    case 4:
        g_mc_task_step += 1;
        break;
    case 5:
        g_mc_task_step += 1;
        break;
    case 6:
        count = 0;
        for (i = 0; i < 4; i++) {
            if (g_card_file_read_ok[i] != 0) {
                count++;
            }
        }
        if (count != 0) {
            menu_sfx_play(10);
            g_mc_task_step += 1;
            g_mc_wait_timer = 60;
        } else {
            g_mc_task_step = 30;
        }
        break;
    case 7:
        mc_load_done_message_draw();
        if (g_mc_auto != 0) {
            g_mc_wait_timer -= 1;
            if (g_mc_wait_timer == 0) {
                g_mc_task_step = 10;
            }
        } else {
            mc_confirm_button_draw();
            if (g_pad_trigger[2] & 0x20) {
                g_mc_task_step = 10;
            }
        }
        break;
    case 10:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 30:
        menu_sfx_play(11);
        g_mc_task_step += 1;
    case 31:
        mc_load_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_card_file_read_ok[0] = 0;
            g_card_file_read_ok[1] = 0;
            g_card_file_read_ok[2] = 0;
            g_card_file_read_ok[3] = 0;
            if (g_mc_auto != 0) {
                g_mc_task_step = 10;
            } else {
                g_mc_task_step = 0;
                g_mc_task = 25;
                g_mc_step = 0;
            }
        }
        break;
    case 35:
        menu_sfx_play(11);
        g_mc_task_step += 1;
    case 36:
        mc_damaged_message_draw(0, 0);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_task_step = 30;
        }
        break;
    }
    if ((g_mc_task_step < 6) && (g_mc_task == 23)) {
        mc_busy_message_draw(2);
    }
}


void mc_read_step(void) {
    s32 sceMcOpen(s32 arg0, s32 arg1, char * arg2, s32 arg3);
    s32 sceMcClose(s32 arg0);
    s32 sceMcRead(s32 arg0, void *arg1, s32 arg2);
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
    s32 sceMcGetDir(s32 arg0, s32 arg1, char * arg2, s32 arg3, s32 arg4, void *arg5);
    s32 result;
    s32 error;
    s32 status;

    switch (g_mc_step) {
    case 0:
        g_card_file_read_ok[g_mc_file] = 0;
        g_mc_wait_timer = 10;
        g_mc_step += 1;
        break;
    case 1:
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 3:
            case 4:
                g_mc_step = 30;
                break;
            default:
                g_mc_wait = 10;
                g_mc_step += 1;
                break;
            }
        }
        break;
    case 2:
        if (sceMcGetDir(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 0, 99, g_card_directory) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 20;
        }
        break;
    case 3:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                g_mc_step = 20;
                break;
            }
            g_mc_step += 1;
            g_mc_wait = 10;
        }
        break;
    case 4:
        if (sceMcOpen(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 3) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 20;
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 20;
                break;
            }
            printf("--file size[%d]--\n", g_card_directory[0].size);
            g_mc_wait = 10;
            error = 0;
            if (g_mc_file == 0) {
                if (g_card_directory[0].size != 2472) {
                    error = 1;
                }
            }
            if (error != 0) {
                g_mc_step = 35;
                break;
            }
            g_mc_wait = 10;
            g_mc_fd = result;
            g_mc_step += 1;
        }
        break;
    case 6:
        switch (g_mc_file) {
        case 0:
            status = sceMcRead(g_mc_fd, &g_mc_save_buf.file, sizeof(SettingsCardFile));
            break;
        }
        if (status == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 30;
        }
        break;
    case 7:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 30;
                break;
            }
            g_mc_step += 1;
            g_mc_wait = 10;
        }
        break;
    case 8:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 30;
        }
        break;
    case 9:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 30;
                break;
            }
            g_mc_wait = 10;
            if (mc_buffer_checksum_check() == 0) {
                g_mc_step += 1;
                break;
            }
            printf("--chksum err--\n");
            g_mc_step = 40;
        }
        break;
    case 10:
        g_mc_step += 1;
        break;
    case 11:
        printf("kaku load ok[%d]\n", g_mc_file);
        g_card_file_read_ok[g_mc_file] = 1;
        g_mc_step = 0;
        g_mc_task_step += 1;
        break;
    case 20:
        printf("file nasi[%d]\n", g_mc_file);
        g_mc_step = 0;
        g_mc_task_step += 1;
        break;
    case 30:
        printf("kaku load err[%d]\n", g_mc_file);
        g_mc_step = 0;
        g_mc_task_step = 30;
        break;
    case 35:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 30;
        }
        break;
    case 36:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                g_mc_step = 30;
                break;
            }
            g_mc_step = 0;
            g_mc_task_step = 35;
        }
        break;
    case 40:
        g_mc_step = 0;
        g_mc_task_step = 35;
        break;
    }
}


void mc_task_replay_list(void) {
    s32 slot;

    mc_title_draw();
    switch (g_mc_task_step) {
    case 0:
        replay_slot_infos_clear();
        g_mc_step = 0;
        g_mc_wait_timer = 2;
        g_mc_task_step += 1;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_task_step += 1;
        }
        break;
    case 2:
        g_mc_file = 1;
        mc_replay_headers_read();
        break;
    case 3:
        g_mc_file = 2;
        mc_replay_headers_read();
        break;
    case 4:
        g_mc_file = 3;
        mc_replay_headers_read();
        break;
    case 5:
        g_mc_file = 4;
        mc_replay_headers_read();
        break;
    case 6:
        g_mc_file = 5;
        mc_replay_headers_read();
        break;
    case 7:
        g_mc_file = 6;
        mc_replay_headers_read();
        break;
    case 8:
        g_mc_file = 7;
        mc_replay_headers_read();
        break;
    case 9:
        g_mc_file = 8;
        mc_replay_headers_read();
        break;
    case 10:
        g_mc_file = 9;
        mc_replay_headers_read();
        break;
    case 11:
        g_mc_file = 10;
        mc_replay_headers_read();
        break;
    case 12:
        if (g_mc_operation == 7) {
            g_mc_task_step = 13;
        } else {
            g_mc_task_step = 20;
        }
        break;
    case 13:
        slot = replay_slot_infos_next();
        if (slot == 0xFF) {
            g_mc_task_step = 20;
            break;
        }
        g_mc_file = slot;
        g_mc_operation = 1;
        g_card_file_read_ok[0] = 0;
        g_card_file_read_ok[1] = 0;
        g_mc_task = 20;
        g_card_file_read_ok[2] = 0;
        g_mc_auto = 1;
        g_mc_replay_list_loaded = 1;
        g_mc_operation_done = 0;
        g_mc_load_succeeded = 0;
        g_mc_save_succeeded = 0;
        g_card_file_read_ok[3] = 0;
        g_mc_overwrite_confirmed = 0;
        g_mc_poll_step = 0;
        g_mc_step = 0;
        printf("---next load file no[%d]\n", slot);
        break;
    case 20:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 30:
        menu_sfx_play(11);
        g_mc_task_step += 1;
    case 31:
        mc_load_failed_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            replay_slot_infos_clear();
            g_mc_task_step = 20;
        }
        break;
    }
    if ((g_mc_task_step < 12) && (g_mc_task == 27)) {
        mc_checking_message_draw();
    }
}


#ifdef DDPDOJ_PC
#define SLOT_SESSION_BYTE(field, index) (g_card_replay_slots[index].header.session.field)
#define REPLAY_SESSION_OFFSET offsetof(ReplayHeader, session)
#else
#define SLOT_SESSION_BYTE(field, index) ((&g_card_replay_slots[0].header.session.field)[(index) * sizeof(ReplayCardSlot)])
#define REPLAY_SESSION_OFFSET ((u32)&((ReplayHeader *)0)->session)
#endif

s32 replay_slot_infos_next(void) {
    s32 i;
    s32 offset;
    ReplayHeader *save;
    s32 j;
    s32 count;

    g_loaded_replay_id.session.stage_reached += 1;
    if (g_loaded_replay_id.session.stage_reached < 11) {
        printf("--next no[%d]\n", g_loaded_replay_id.session.stage_reached);
        for (i = 0, offset = 0; i < 10; i++, offset += sizeof(ReplayCardSlot)) {
            save = (ReplayHeader *)((u8 *)g_card_replay_slots + offset);
            printf("[%d][%d][%d][%d][%d]-[%d] no[%d]\n", save->session.month, save->session.day, save->session.hour, save->session.minute, save->session.second, save->session.stage_reached, i);
            count = 0;
            if (save->status == 1) {
                for (j = 0; j < 6; j++) {
                    if (g_loaded_replay_id.bytes[j] == ((u8 *)save)[j + REPLAY_SESSION_OFFSET]) {
                        count++;
                    }
                }
                if (count == 6) {
                    goto found_next_stage;
                }
            }
        }
    }
    return 0xFF;
found_next_stage:
    printf("[%d][%d][%d][%d][%d]-[%d] no[%d]\n",
           SLOT_SESSION_BYTE(month, i), SLOT_SESSION_BYTE(day, i), SLOT_SESSION_BYTE(hour, i),
           SLOT_SESSION_BYTE(minute, i), SLOT_SESSION_BYTE(second, i), SLOT_SESSION_BYTE(stage_reached, i), i + 1);
    return i + 1;
}
#undef REPLAY_SESSION_OFFSET
#undef SLOT_SESSION_BYTE

void mc_replay_headers_read(void) {
    s32 sceMcOpen();
    s32 sceMcClose();
    s32 sceMcRead();
    s32 sceMcSync();
    s32 sceMcGetDir();
    s32 strcmp();
    s32 sp5C;
    s32 ok;
    s32 i;
    s32 off;
    CardDirectoryEntry *entry;

    switch (g_mc_step) {
    case 0:
        g_mc_wait_timer = 0xA;
        g_mc_step += 1;
        break;
    case 1:
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 3:
            case 4:
                g_mc_step = 0x1E;
                break;
            default:
                g_mc_wait = 0xA;
                g_mc_step += 1;
                break;
            }
        } else {
            break;
        }
        break;
    case 2:
        if (sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_patterns[g_mc_file], 0, 5, g_card_directory) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 0x14;
            break;
        }
        break;
    case 3:
        if (sceMcSync(1, 0, &sp5C) != 0) {
            ok = 1;
            if (sp5C <= 0) {
                g_mc_step = 0x14;
                break;
            }
            i = 0;
            off = 0;
            do {
                if (g_mc_file == 1) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY1") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 2) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY2") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 3) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY3") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 4) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY4") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 5) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY5") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 6) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY6") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 7) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY7") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 8) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY8") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 9) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY9") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                if (g_mc_file == 0xA) {
                    entry = (CardDirectoryEntry *)((u8 *)g_card_directory + off);
                    if ((strcmp(entry->name, (char *)"BISLPS-25233REPLAY10") == 0) && (entry->size == sizeof(ReplayCardFile))) {
                        ok = 0;
                    }
                }
                i += 1;
                off += 0x40;
            } while (i < 5);
            if (ok != 0) {
                g_mc_step = 0x25;
                break;
            }
            g_mc_step += 1;
            g_mc_wait = 0xA;
            break;
        }
        break;
    case 4:
        if (sceMcOpen(g_mc_port, g_mc_slot, g_mc_file_paths[g_mc_file], 3) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 0x14;
            break;
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &sp5C) != 0) {
            if (sp5C < 0) {
                g_mc_step = 0x14;
                break;
            }
            printf((const char *)"--file size[%d]--\n", g_card_directory[0].size);
            g_mc_wait = 0xA;
            g_mc_fd = sp5C;
            g_mc_step += 1;
            break;
        }
        break;
    case 6:
        if (sceMcRead(g_mc_fd, &g_card_replay_slots[g_mc_file - 1], 0x400) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 0x1E;
            break;
        }
        break;
    case 7:
        if (sceMcSync(1, 0, &sp5C) != 0) {
            if (sp5C < 0) {
                g_mc_step = 0x1E;
                break;
            }
            g_mc_step += 1;
            g_mc_wait = 0xA;
            break;
        }
        break;
    case 8:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 0x1E;
            break;
        }
        break;
    case 9:
        if (sceMcSync(1, 0, &sp5C) != 0) {
            if (sp5C < 0) {
                g_mc_step = 0x1E;
                break;
            }
            g_mc_wait = 0xA;
            g_mc_step += 1;
            break;
        }
        break;
    case 10:
        off = g_mc_file - 1;
        ok = g_mc_file;
        g_card_replay_slots[off].header.status = 1;
        if (g_card_replay_slots[off].header.format_version == MAIN_OR_DEATH_LABEL(0xCB, 0x6E)) {
            printf("head load ok[%d]\n", ok);
        } else {
            g_card_replay_slots[off].header.status = 3;
            printf("--version err-[%d] [%d][%d]\n", ok, g_card_replay_slots[off].header.format_version, MAIN_OR_DEATH_LABEL(0xCB, 0x6E));
        }
        g_mc_step = 0;
        g_mc_task_step += 1;
        break;
    case 20:
        printf("file nasi[%d]\n", g_mc_file);
        g_mc_step = 0;
        g_mc_task_step += 1;
        break;
    case 30:
        printf("kaku load err[%d]\n", g_mc_file);
        g_mc_step = 0;
        g_mc_task_step = 0x1E;
        break;
    case 35:
        if (sceMcClose(g_mc_fd) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 0x1E;
            break;
        }
        break;
    case 36:
        if (sceMcSync(1, 0, &sp5C) != 0) {
            if (sp5C < 0) {
                g_mc_step = 0x1E;
                break;
            }
            printf("--hason[%d]\n", g_mc_file);
            ((ReplayCardSlot *)((u8 *)g_card_replay_slots + ((g_mc_file - 1) << 10)))->header.status = 2;
            g_mc_step = 0;
            g_mc_task_step += 1;
            break;
        }
        break;
    case 37:
        printf("--hason[%d]\n", g_mc_file);
        ((ReplayCardSlot *)((u8 *)g_card_replay_slots + ((g_mc_file - 1) << 10)))->header.status = 2;
        g_mc_step = 0;
        g_mc_task_step += 1;
        break;
    }
}


void mc_task_load_continue_ask(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 diff;
    s32 step;

    mc_title_draw();
    mc_message_draw(200, g_mc_msg_load_continue, 0, 20, 14, g_mc_message_alpha, 100);
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 1;
        g_mc_step += 1;
        g_mc_choice_y = 180;
        g_mc_cursor_x = 304;
    case 1:
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_step = 3;
            } else {
                g_mc_task = 2;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 214;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 304;
            }
        }
        break;
    case 2:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 1;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 3:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
    mc_choice_draw();
}


void mc_task_format_ask(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 diff;
    s32 step;

    mc_title_draw();
    if ((g_mc_step != 20) && (g_mc_step != 0)) {
        mc_message_draw(200, g_mc_msg_format_ask[g_mc_message_variant], 0, 20, 14, g_mc_message_alpha, 100);
        mc_choice_draw();
    }
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 1;
        g_mc_wait_timer = 3;
        g_mc_choice_y = 210;
        g_mc_cursor_x = 324;
        g_mc_step += 1;
        g_memcard_watch_delay = 0;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        if (g_memcard_watch_delay > 60) {
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                g_memcard_watch_delay = 0;
                if ((g_mc_poll_error == 4) || (g_mc_poll_error == 3)) {
                    g_mc_step = 20;
                    break;
                }
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 4;
            if (g_mc_poll_retries == 0) {
                g_mc_poll_step = 0;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 3:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 2;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 4:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if ((g_mc_poll_error == 4) || (g_mc_poll_error == 3)) {
                g_mc_step = 20;
                break;
            }
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_task = 17;
            } else {
                g_mc_task += 1;
            }
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 0;
            g_mc_task = 17;
        }
        break;
    }
}

s32 sceMcFormat(s32 arg0, s32 arg1);

void mc_task_format(void) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 result;

    mc_title_draw();
    if (g_mc_step < 6) {
        mc_busy_message_draw(3);
    }
    switch (g_mc_step) {
    case 0:
        g_mc_wait_timer = 30;
        g_mc_step += 1;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_wait = 10;
            g_mc_step += 1;
        }
        break;
    case 2:
        g_mc_info_call_result = sceMcGetInfo(g_mc_port, g_mc_slot, &g_mc_card_type, &g_mc_card_free_kilobytes, &g_mc_card_formatted);
        if (g_mc_info_call_result == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 10;
        }
        break;
    case 3:
        if (sceMcSync(1, 0, &result) != 0) {
            switch (result) {
            case 0:
                g_mc_step += 1;
                g_mc_wait = 10;
                break;
            default:
            case -1:
            case -2:
                g_mc_step = 10;
                break;
            }
        }
        break;
    case 4:
        if (sceMcFormat(g_mc_port, g_mc_slot) == 0) {
            g_mc_step += 1;
            break;
        }
        g_mc_wait -= 1;
        if (g_mc_wait == 0) {
            g_mc_step = 10;
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                g_mc_step += 1;
            } else {
                g_mc_step = 10;
            }
        }
        break;
    case 6:
        mc_message_draw(200, g_mc_msg_format_done, 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step += 1;
        }
        break;
    case 7:
        g_mc_step = 0;
        g_mc_task = 11;
        break;
    case 10:
        mc_message_draw(200, g_mc_msg_format_failed, 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 7;
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 7;
        }
        break;
    }
}


void mc_task_unformat_ask(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 diff;
    s32 step;

    if (g_mc_step != 20) {
        mc_message_draw(200, g_mc_msg_unformat_ask, 0, 20, 14, g_mc_message_alpha, 100);
        mc_choice_draw();
    }
    switch (g_mc_step) {
    case 0:
        g_mc_choice = 1;
        g_mc_choice_y = 180;
        g_mc_wait_timer = 3;
        g_mc_cursor_x = 222;
        g_memcard_watch_delay = 70;
        g_mc_step += 1;
        break;
    case 1:
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            g_mc_step = 0;
            if (g_mc_choice == 1) {
                g_mc_step = 4;
            } else {
                g_mc_task = 2;
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 144;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 222;
            }
        }
        break;
    case 3:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 2;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 4:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
}

s32 sceMcUnformat(s32 arg0, s32 arg1);

void mc_task_unformat(void) {
    s32 sceMcSync(s32 arg0, s32 arg1, s32 *arg2);
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 result;
    s32 status;

    mc_title_draw();
    switch (g_mc_step) {
    case 0:
        status = mc_card_info_wait(0);
        if ((status == 4) || (status == 3)) {
            g_mc_step = 20;
        } else {
            g_mc_step += 1;
        }
        break;
    case 1:
        if (sceMcUnformat(g_mc_port, g_mc_slot) == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        mc_busy_message_draw(4);
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                g_mc_step += 1;
            } else {
                g_mc_step = 10;
            }
        }
        break;
    case 3:
        mc_message_draw(200, g_mc_msg_unformat_done, 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step += 1;
        }
        break;
    case 4:
        g_mc_step = 5;
        break;
    case 5:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 10:
        mc_message_draw(200, g_mc_msg_unformat_failed, 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 4;
        }
        break;
    case 20:
        mc_no_card_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 4;
        }
        break;
    }
}
extern s32 mc_task_startup_check_state;
extern s32 mc_task_startup_check_state_2;
extern s32 mc_task_startup_check_state_3;
extern u8 mc_task_startup_check_state_4;
extern u8 mc_task_startup_check_state_5;
extern u8 mc_task_startup_check_state_6;
extern u8 mc_task_startup_check_state_7;
extern u8 g_mc_startup_flags;

void mc_task_startup_check(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 sceMcSync(s32, s32, s32 *);
    s32 sceMcGetDir(s32, s32, char *, s32, s32, void *);
    s32 result;
    s32 diff;
    s32 step;

    if ((g_mc_step == 3) || (g_mc_step == 4) || (g_mc_step == 30) || (g_mc_step == 31)) {
        mc_message_draw(120, g_mc_msg_start_no_card, 0, 20, 14, g_mc_message_alpha, 100);
        mc_choice_draw();
    }
    if ((g_mc_step == 11) || (g_mc_step == 12) || (g_mc_step == 40) || (g_mc_step == 41)) {
        mc_message_draw(120, g_mc_msg_start_no_space, 0, 20, 14, g_mc_message_alpha, 100);
        mc_message_draw(240, g_mc_msg_start_without_save, 0, 20, 14, g_mc_message_alpha, 100);
        mc_choice_draw();
    }
    switch (g_mc_step) {
    case 0:
        g_mc_wait_timer = 60;
        g_mc_step += 1;
        mc_task_startup_check_state = 0;
        break;
    case 1:
        mc_checking_message_draw();
        g_mc_wait_timer -= 1;
        if (g_mc_wait_timer == 0) {
            g_mc_step += 1;
        }
        break;
    case 2:
        mc_checking_message_draw();
        g_mc_port = 0;
        g_mc_slot = 0;
        g_mc_startup_flags = 0;
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            if ((g_mc_poll_error == 3) || (g_mc_poll_error == 2)) {
                g_mc_startup_flags |= 1;
            } else if (g_mc_poll_error == 1) {
                g_mc_startup_flags |= 0x10;
            }
            if ((g_mc_startup_flags & 0x10) == 0x10) {
                g_mc_step = 20;
            } else if ((g_mc_startup_flags & 1) != 1) {
                g_mc_step = 50;
            } else {
                g_mc_choice = 1;
                g_memcard_watch_delay = 0;
                g_mc_choice_y = 232;
                g_mc_cursor_x = 324;
                g_mc_step += 1;
            }
        }
        break;
    case 3:
        if (g_memcard_watch_delay > 60) {
            g_mc_port = 0;
            g_mc_slot = 0;
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                if (g_mc_poll_error == 4) {
                    g_mc_step = 0;
                    break;
                }
                g_memcard_watch_delay = 0;
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            if (g_mc_poll_retries != 0) {
                g_mc_step = 30;
            } else {
                g_mc_step = 0;
                if (g_mc_choice == 0) {
                    g_mc_step = 5;
                }
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 4:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 3;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 5:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 0x32:
        mc_checking_message_draw();
        mc_task_startup_check_state_3 = 0;
        mc_task_startup_check_state_4 = 0;
        mc_task_startup_check_state_5 = 0;
        mc_task_startup_check_state_6 = 0;
        mc_task_startup_check_state_7 = 0;
        mc_task_startup_check_state = 0;
        mc_task_startup_check_state_2 = 0;
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[0], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x33:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_5 = 1;
                mc_task_startup_check_state_3 += g_mc_needed_kilobytes[0];
            } else {
                mc_task_startup_check_state = 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x34:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[1], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x35:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x36:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[2], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x37:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x38:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[3], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x39:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x3A:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[4], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x3B:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x3C:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[5], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x3D:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x3E:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[6], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x3F:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x40:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[7], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x41:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x42:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[8], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x43:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x44:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[9], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x45:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            g_mc_step += 1;
        }
        break;
    case 0x46:
        mc_checking_message_draw();
        sceMcGetDir(g_mc_port, g_mc_slot, g_mc_dir_names[10], 0, 99, g_card_directory);
        g_mc_step += 1;
        break;
    case 0x47:
        mc_checking_message_draw();
        if (sceMcSync(1, 0, &result) != 0) {
            if (result <= 0) {
                mc_task_startup_check_state_2 += 1;
            }
            printf("free[%d] size[%d] nasi[%d]\n", g_mc_card_free_kilobytes, mc_task_startup_check_state_3, mc_task_startup_check_state_2);
            if ((mc_task_startup_check_state_3 != 0) && (g_mc_card_free_kilobytes < mc_task_startup_check_state_3)) {
                g_mc_startup_flags = 0;
                g_mc_step = 0x50;
            } else {
                g_mc_startup_flags |= 4;
                g_mc_step = 0x50;
            }
        }
        break;
    case 0x50:
        g_mc_port = 0;
        g_mc_slot = 0;
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if ((g_mc_poll_error == 2) || (g_mc_poll_error == 3) || (g_mc_poll_error == 4) || (g_mc_poll_error == 1)) {
                g_mc_step = 0;
            } else {
                g_mc_step = 10;
            }
        }
        break;
    case 10:
        if (g_mc_startup_flags & 0xC) {
            g_mc_step = 20;
            break;
        }
        g_memcard_watch_delay = 0;
        g_mc_step += 1;
        g_mc_choice = 1;
        g_mc_choice_y = 256;
        g_mc_cursor_x = 324;
        break;
    case 11:
        if (g_memcard_watch_delay == 71) {
            g_memcard_watch_delay = 0;
        } else if (g_memcard_watch_delay > 60) {
            g_mc_port = 0;
            g_mc_slot = 0;
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                if (g_mc_poll_error == 4) {
                    g_mc_step = 0;
                    break;
                }
                g_memcard_watch_delay = 71;
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        if (g_pad_trigger[2] & 0x20) {
            menu_sfx_play(2);
            if (g_mc_poll_retries != 0) {
                g_mc_step = 40;
            } else {
                g_mc_step = 0;
                if (g_mc_choice == 0) {
                    g_mc_step = 21;
                }
            }
        } else {
            if ((g_mc_choice == 1) && (g_pad_trigger[2] & 0x8000)) {
                menu_sfx_play(1);
                g_mc_choice = 0;
                g_mc_cursor_target_x = 234;
                g_mc_choice_cursor = 0;
            }
            if ((g_mc_choice == 0) && (g_pad_trigger[2] & 0x2000)) {
                menu_sfx_play(1);
                g_mc_choice_cursor = 0;
                g_mc_choice = 1;
                g_mc_cursor_target_x = 324;
            }
        }
        break;
    case 12:
        if (g_mc_cursor_target_x == g_mc_cursor_x) {
            g_mc_step = 11;
            break;
        }
        diff = g_mc_cursor_target_x - g_mc_cursor_x;
        step = diff / 2;
        if (step == 0) {
            step = 1;
            if (g_mc_choice == 0) {
                step = -1;
            }
        }
        g_mc_cursor_x += step;
        break;
    case 20:
        g_mc_step = 21;
        break;
    case 21:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_operation_phase = 2;
            g_mc_step = 0;
            if (mc_task_startup_check_state != 0) {
                g_mc_startup_flags |= 4;
            }
        }
        break;
    case 30:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if (g_mc_poll_error == 4) {
                g_mc_step = 0;
                break;
            }
            g_memcard_watch_delay = 0;
            g_mc_step = 0;
            if (g_mc_choice == 0) {
                g_mc_step = 5;
            }
        }
        break;
    case 40:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            if (g_mc_poll_error == 4) {
                g_mc_step = 0;
                break;
            }
            g_memcard_watch_delay = 0;
            g_mc_step = 0;
            if (g_mc_choice == 0) {
                g_mc_step = 21;
            }
        }
        break;
    case 100:
        mc_not_formatted_message_draw();
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 21;
        }
        break;
    }
}


void mc_task_no_system_data(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_title_draw();
    switch (g_mc_step) {
    case 0:
        g_mc_load_succeeded = 0;
        g_mc_step += 1;
        g_memcard_watch_delay = 0;
        g_mc_wait = 60;
        break;
    case 1:
        mc_checking_message_draw();
        if (g_mc_wait != 0) {
            g_mc_wait -= 1;
        } else {
            g_mc_step += 1;
        }
        break;
    case 2:
        mc_checking_message_draw();
        mc_card_present_poll(0);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 2:
            case 3:
            case 4:
                menu_sfx_play(11);
                g_mc_step = 20;
                break;
            default:
                g_mc_load_succeeded = 1;
                g_mc_step += 1;
                break;
            }
        }
        break;
    case 3:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    case 20:
        if (g_memcard_watch_delay > 60) {
            g_mc_port = 0;
            g_mc_slot = 0;
            mc_card_present_poll(1);
            if (g_mc_poll_retries == 0) {
                if (g_mc_poll_error == 4) {
                    g_mc_step = 0;
                    break;
                }
                g_memcard_watch_delay = 0;
            }
        } else {
            g_memcard_watch_delay += 1;
        }
        mc_message_draw(200, g_mc_msg_no_card_no_system_data, 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step = 3;
        }
        break;
    }
}


s32 memcard_watch_update(void) {
    switch (g_memcard_watch_step) {
    case 0:
        g_mc_operation_done = 0;
        g_memcard_watch_step += 1;
        break;
    case 1:
        mc_watch_check_begin();
        if (g_mc_operation_done != 0) {
            g_mc_operation_done = 0;
            g_memcard_watch_delay = 30;
            g_memcard_watch_step += 1;
        }
        break;
    case 2:
        g_memcard_watch_delay -= 1;
        if ((s32)g_memcard_watch_delay <= 0) {
            g_memcard_watch_step += 1;
        }
        break;
    case 3:
        mc_card_present_poll(1);
        if (g_mc_poll_retries == 0) {
            switch (g_mc_poll_error) {
            case 4:
                g_memcard_watch_step = 0;
                break;
            case 1:
            case 2:
            case 3:
                replay_slot_infos_clear();
            default:
                g_memcard_watch_delay = 30;
                g_memcard_watch_step = 2;
                break;
            }
        }
        break;
    }
    return g_memcard_watch_step >= 2;
}

void memcard_watch_recheck(void) {
    g_mc_operation_done = 0;
    g_memcard_watch_step = 2;
    g_memcard_watch_delay = 0x1E;
}



void mc_confirm_button_draw(void)
{
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 displayValue = (*(u16 *)&g_mc_message_alpha);
    char *displayData = g_mc_msg_confirm_button;

    mc_message_draw(0x168, displayData, 0, 0x14, 0xE, displayValue, 0x64);
    if (g_pad_trigger[2] & 0x20) {
        menu_sfx_play(2);
    }
}

void overlay_queue_sjis_vertical(s16 x, s16 y, const char *text, u16 texturePage, u16 glyphWidth, u16 glyphHeight, u16 alpha, u16 depth);

void mc_text_draw_vertical(s16 x, s16 y, char *text, u16 page, u16 w, u16 h, u16 alpha, u16 depth) {
    overlay_queue_sjis_vertical(0x1C0 - y, x, text, page, w, h, alpha, depth);
}

extern char *g_pad_dma_buf;

void mc_choice_draw(void) {
    s32 shrink;
    s32 color;
    s32 w;
    s32 h;

    if (g_mc_choice_cursor < 4) {
        g_mc_choice_cursor += 2;
    }
    color = g_mc_message_alpha;
    shrink = 0;
    if (g_mc_choice_cursor != 0) {
        shrink = (s32)(g_mc_choice_cursor & 0xFF) / 2;
    }
    w = (g_mc_choice_cursor & 0xFF) + 20;
    h = (g_mc_choice_cursor & 0xFF) + 14;
    if (g_mc_choice == 0) {
        sprintf(g_pad_dma_buf, SJIS("はい"));
        mc_text_draw_vertical(48 - shrink, 364 - shrink, g_pad_dma_buf, 4, w, h, color, 100);
        sprintf(g_pad_dma_buf, SJIS("／"));
        mc_text_draw_vertical(104, 364, g_pad_dma_buf, 0, 20, 14, color, 100);
        sprintf(g_pad_dma_buf, SJIS("いいえ"));
        mc_text_draw_vertical(136, 364, g_pad_dma_buf, 0, 20, 14, color, 100);
    } else {
        sprintf(g_pad_dma_buf, SJIS("はい"));
        mc_text_draw_vertical(48, 364, g_pad_dma_buf, 0, 20, 14, color, 100);
        sprintf(g_pad_dma_buf, SJIS("／"));
        mc_text_draw_vertical(104, 364, g_pad_dma_buf, 0, 20, 14, color, 100);
        sprintf(g_pad_dma_buf, SJIS("いいえ"));
        mc_text_draw_vertical(136 - shrink, 364 - shrink, g_pad_dma_buf, 4, w, h, color, 100);
    }
}


void mc_busy_message_draw(s32 arg0) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    if (g_mc_file == 0) {
        mc_message_draw(200, g_mc_msg_busy_game[arg0], 0, 20, 14, g_mc_message_alpha, 100);
    } else {
        mc_message_draw(200, g_mc_msg_busy_replay[arg0], 0, 20, 14, g_mc_message_alpha, 100);
    }
    mc_message_draw(300, g_mc_msg_do_not_remove, 0, 20, 14, g_mc_message_alpha, 100);
}



void mc_no_card_message_draw(void) {
#ifndef DDPDOJ_PC
    void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xC8, g_mc_msg_no_card[g_mc_message_variant], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}

void mc_checking_message_draw(void) {
#ifndef DDPDOJ_PC
    void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 t = (*(u16 *)&g_mc_message_alpha);
    mc_message_draw(0xC8, g_mc_msg_checking, 0, 0x14, 0xE, t, 0x64);
}

void mc_damaged_message_draw(s32 arg0, s32 arg1) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xB4, g_mc_msg_damaged[arg1], 0, 0x14, 14, (*(u16 *)&g_mc_message_alpha), 100);
    if (arg0 == 1) {
        s32 t = (*(u16 *)&g_mc_message_alpha);
        mc_message_draw(300, g_mc_msg_delete_to_save, 0, 0x14, 14, t, 100);
    }
}

void mc_save_failed_message_draw(void) {
#ifndef DDPDOJ_PC
    void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 t = (*(u16 *)&g_mc_message_alpha);
    mc_message_draw(0xC8, g_mc_msg_save_failed, 0, 0x14, 0xE, t, 0x64);
}


void mc_no_data_message_draw(s32 arg0) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xC8, g_mc_msg_on_card[g_mc_message_variant], 0, 0x14, 14, (*(u16 *)&g_mc_message_alpha), 100);
    mc_message_draw(0xF0, g_mc_msg_no_data[arg0], 0, 0x14, 14, (*(u16 *)&g_mc_message_alpha), 100);
}


void mc_load_ask_message_draw(s32 index) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xC8, g_mc_msg_load_ask[index], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}



void mc_load_done_message_draw(void) {
    void mc_message_draw(s32, char *, s32, s32, s32, s32, s32);
    mc_message_draw(0xC8, g_mc_msg_load_done, 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}



void mc_load_failed_message_draw(void) {
    void mc_message_draw(s32, char *, s32, s32, s32, s32, s32);
    mc_message_draw(0xC8, g_mc_msg_load_failed, 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}

void mc_not_formatted_message_draw(void) {
#ifndef DDPDOJ_PC
    void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s32 t = (*(u16 *)&g_mc_message_alpha);
    mc_message_draw(0xC8, g_mc_msg_not_formatted, 0, 0x14, 0xE, t, 0x64);
}



void mc_overwrite_ask_message_draw(s32 index) {
#ifndef DDPDOJ_PC
    void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xC8, g_mc_msg_overwrite_ask[index], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}


void mc_save_to_card_ask_message_draw(s32 index) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    mc_message_draw(0xC8, g_mc_msg_save_to_card_ask[index], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
}


void mc_no_space_message_draw(s32 arg0) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#define MC_PROMPT_BUFFER ((char *)(*(s32 *)&g_pad_dma_buf))
#else
#define MC_PROMPT_BUFFER g_pad_dma_buf
#endif
    mc_message_draw(160, g_mc_msg_no_space, 0, 20, 14, g_mc_message_alpha, 100);
    mc_message_draw(220, g_mc_msg_to_save[arg0], 0, 20, 14, g_mc_message_alpha, 100);
    mc_message_draw(260, g_mc_msg_needed_space[g_mc_message_variant], 0, 20, 14, g_mc_message_alpha, 100);
    if (arg0 == 0) {
        sprintf(MC_PROMPT_BUFFER, SJIS("　　　　 %2d "), g_mc_needed_kilobytes[g_mc_file * 2]);
    } else {
        sprintf(MC_PROMPT_BUFFER, SJIS("　　　　%3d "), g_mc_needed_kilobytes[g_mc_file * 2]);
    }
    mc_message_draw(300, MC_PROMPT_BUFFER, 0, 20, 14, g_mc_message_alpha, 100);
#undef MC_PROMPT_BUFFER
}


s32 mc_save_ask_message_draw(s32 index) {
#ifdef DDPDOJ_PC
    mc_message_draw(0xC8, g_mc_msg_save_ask[index], 0, 0x14, 0xE, (u16)g_mc_message_alpha, 0x64);
    return 0;
#else
    s32 mc_message_draw(s32, char *, s32, s32, s32, s32, s32);
    return mc_message_draw(0xC8, g_mc_msg_save_ask[index], 0, 0x14, 0xE, (*(u16 *)&g_mc_message_alpha), 0x64);
#endif
}

extern u8 g_game_mode;
extern u16 g_stored_ranking_score_tops[5];
extern u16 g_stored_ranking_continues[5];
extern u16 g_stored_ranking_hits[5];
extern u16 g_stored_ranking_power_styles[5];
extern u16 g_stored_ranking_ship_types[5];
extern u16 g_stored_ranking_stages[5];
extern u16 g_stored_ranking_loops[5];
extern s32 g_stored_ranking_names[15];
extern s32 g_stored_ranking_scores[5];
extern s8 g_display_offset_y;
extern s8 g_display_offset_x;
extern u8 g_stage_select_unlocked;
extern u8 g_p1_btn_map_a[2][4];
extern u8 g_setting_autosave;
extern u8 g_pad_vib_enabled;
extern u8 g_stage_map_enabled;
extern u8 g_setting_replay_save;
extern u8 g_screen_wide;
extern u8 g_bgm_alternate_set;
extern u16 g_unlocked_options;
extern u16 g_setting_wallpaper;
extern u8 g_setting_screen_variant;
extern u8 g_setting_screen_mode;
extern u8 g_pad_vib_state_p2;
extern u8 g_pad_vib_state_p1;
extern u8 g_slowdown_setting;
extern u8 g_setting_rapid_fire;
extern u8 g_setting_ship_stock;
extern u8 g_setting_extend;
extern u8 g_setting_difficulty;
extern u8 g_setting_chute_type;
extern u8 g_setting_demo_sound;
extern u8 g_setting_continue;
extern u8 g_setting_coin_mode;
extern u8 g_stored_ranking_texts[5][30];
extern u8 g_death_label_ranking_texts[5][30];
extern u16 g_death_label_ranking_score_tops[5];
extern u16 g_death_label_ranking_continues[5];
extern u16 g_death_label_ranking_hits[5];
extern u16 g_death_label_ranking_power_styles[5];
extern u16 g_death_label_ranking_ship_types[5];
extern u16 g_death_label_ranking_stages[5];
extern u16 g_death_label_ranking_loops[5];
extern s32 g_death_label_ranking_names[15];
extern s32 g_death_label_ranking_scores[5];
extern u16 g_ranking_score_tops[5];
extern u16 g_ranking_continues[5];
extern u16 g_ranking_hits[5];
extern u16 g_ranking_power_styles[5];
extern u16 g_ranking_ship_types[5];
extern u16 g_ranking_stages[5];
extern u16 g_ranking_loops[5];
extern s32 g_ranking_names[15];
extern s32 g_ranking_scores[5];
extern s32 g_stage_ranking_scores[10][4][5];

void save_block_from_settings(void) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        g_mc_save_buf.file.settings.main_ranking.ship_types[i] = g_ranking_ship_types[i];
        g_mc_save_buf.file.settings.main_ranking.power_styles[i] = g_ranking_power_styles[i];
        g_mc_save_buf.file.settings.main_ranking.loops[i] = g_ranking_loops[i];
        g_mc_save_buf.file.settings.main_ranking.stages[i] = g_ranking_stages[i];
        g_mc_save_buf.file.settings.main_ranking.hits[i] = g_ranking_hits[i];
        g_mc_save_buf.file.settings.main_ranking.scores[i] = g_ranking_scores[i];
        g_mc_save_buf.file.settings.main_ranking.score_tops[i] = g_ranking_score_tops[i];
        g_mc_save_buf.file.settings.main_ranking.continues[i] = g_ranking_continues[i];
        g_mc_save_buf.file.settings.death_label_ranking.ship_types[i] = g_death_label_ranking_ship_types[i];
        g_mc_save_buf.file.settings.death_label_ranking.power_styles[i] = g_death_label_ranking_power_styles[i];
        g_mc_save_buf.file.settings.death_label_ranking.loops[i] = g_death_label_ranking_loops[i];
        g_mc_save_buf.file.settings.death_label_ranking.stages[i] = g_death_label_ranking_stages[i];
        g_mc_save_buf.file.settings.death_label_ranking.hits[i] = g_death_label_ranking_hits[i];
        g_mc_save_buf.file.settings.death_label_ranking.scores[i] = g_death_label_ranking_scores[i];
        g_mc_save_buf.file.settings.death_label_ranking.score_tops[i] = g_death_label_ranking_score_tops[i];
        g_mc_save_buf.file.settings.death_label_ranking.continues[i] = g_death_label_ranking_continues[i];
    }
    for (i = 0; i < 15; i++) {
        g_mc_save_buf.file.settings.main_ranking.names[i] = g_ranking_names[i];
        g_mc_save_buf.file.settings.death_label_ranking.names[i] = g_death_label_ranking_names[i];
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 30; j++) {
            g_mc_save_buf.file.settings.death_label_ranking_texts[i][j] = g_death_label_ranking_texts[i][j];
            g_mc_save_buf.file.settings.main_ranking_texts[i][j] = g_stored_ranking_texts[i][j];
        }
    }
    if (g_game_mode == 2) {
        for (i = 0; i < 5; i++) {
            g_mc_save_buf.file.settings.main_ranking.ship_types[i] = g_stored_ranking_ship_types[i];
            g_mc_save_buf.file.settings.main_ranking.power_styles[i] = g_stored_ranking_power_styles[i];
            g_mc_save_buf.file.settings.main_ranking.loops[i] = g_stored_ranking_loops[i];
            g_mc_save_buf.file.settings.main_ranking.stages[i] = g_stored_ranking_stages[i];
            g_mc_save_buf.file.settings.main_ranking.hits[i] = g_stored_ranking_hits[i];
            g_mc_save_buf.file.settings.main_ranking.scores[i] = g_stored_ranking_scores[i];
            g_mc_save_buf.file.settings.main_ranking.score_tops[i] = g_stored_ranking_score_tops[i];
            g_mc_save_buf.file.settings.main_ranking.continues[i] = g_stored_ranking_continues[i];
            g_mc_save_buf.file.settings.death_label_ranking.ship_types[i] = g_ranking_ship_types[i];
            g_mc_save_buf.file.settings.death_label_ranking.power_styles[i] = g_ranking_power_styles[i];
            g_mc_save_buf.file.settings.death_label_ranking.loops[i] = g_ranking_loops[i];
            g_mc_save_buf.file.settings.death_label_ranking.stages[i] = g_ranking_stages[i];
            g_mc_save_buf.file.settings.death_label_ranking.hits[i] = g_ranking_hits[i];
            g_mc_save_buf.file.settings.death_label_ranking.scores[i] = g_ranking_scores[i];
            g_mc_save_buf.file.settings.death_label_ranking.score_tops[i] = g_ranking_score_tops[i];
            g_mc_save_buf.file.settings.death_label_ranking.continues[i] = g_ranking_continues[i];
        }
        for (i = 0; i < 15; i++) {
            g_mc_save_buf.file.settings.main_ranking.names[i] = g_stored_ranking_names[i];
            g_mc_save_buf.file.settings.death_label_ranking.names[i] = g_ranking_names[i];
        }
    }
    g_mc_save_buf.file.settings.coin_mode = g_setting_coin_mode;
    g_mc_save_buf.file.settings.continue_enabled = g_setting_continue;
    g_mc_save_buf.file.settings.demo_sound = g_setting_demo_sound;
    g_mc_save_buf.file.settings.chute_type = g_setting_chute_type;
    g_mc_save_buf.file.settings.screen_mode = g_setting_screen_mode;
    g_mc_save_buf.file.settings.difficulty = g_setting_difficulty;
    g_mc_save_buf.file.settings.extend = g_setting_extend;
    g_mc_save_buf.file.settings.ship_stock = g_setting_ship_stock;
    g_mc_save_buf.file.settings.rapid_fire = g_setting_rapid_fire;
    g_mc_save_buf.file.settings.slowdown_setting = g_slowdown_setting;
    g_mc_save_buf.file.settings.pad_vib_state_p1 = g_pad_vib_state_p1;
    g_mc_save_buf.file.settings.pad_vib_state_p2 = g_pad_vib_state_p2;
    g_mc_save_buf.file.settings.wallpaper = g_setting_wallpaper;
    g_mc_save_buf.file.settings.pad_vib_enabled = g_pad_vib_enabled;
    g_mc_save_buf.file.settings.autosave = g_setting_autosave;
    g_mc_save_buf.file.settings.display_offset_x = g_display_offset_x;
    g_mc_save_buf.file.settings.display_offset_y = g_display_offset_y;
    g_mc_save_buf.file.settings.stage_select_unlocked = g_stage_select_unlocked;
    g_mc_save_buf.file.settings.unlocked_options = g_unlocked_options;
    g_mc_save_buf.file.settings.bgm_alternate_set = g_bgm_alternate_set;
    g_mc_save_buf.file.settings.screen_wide = g_screen_wide;
    g_mc_save_buf.file.settings.replay_save = g_setting_replay_save;
    g_mc_save_buf.file.settings.screen_variant = g_setting_screen_variant;
    g_mc_save_buf.file.settings.stage_map_enabled = g_stage_map_enabled;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                g_mc_save_buf.file.settings.stage_ranking_scores[i][j][k] = g_stage_ranking_scores[i][j][k];
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g_mc_save_buf.file.settings.button_map[i][j] = g_p1_btn_map_a[i][j];
        }
    }
}

extern void menu_values_from_settings(void);

void save_block_to_settings(void) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        g_ranking_ship_types[i] = g_mc_save_buf.file.settings.main_ranking.ship_types[i];
        g_ranking_power_styles[i] = g_mc_save_buf.file.settings.main_ranking.power_styles[i];
        g_ranking_loops[i] = g_mc_save_buf.file.settings.main_ranking.loops[i];
        g_ranking_stages[i] = g_mc_save_buf.file.settings.main_ranking.stages[i];
        g_ranking_hits[i] = g_mc_save_buf.file.settings.main_ranking.hits[i];
        g_ranking_scores[i] = g_mc_save_buf.file.settings.main_ranking.scores[i];
        g_ranking_score_tops[i] = g_mc_save_buf.file.settings.main_ranking.score_tops[i];
        g_ranking_continues[i] = g_mc_save_buf.file.settings.main_ranking.continues[i];
        g_stored_ranking_ship_types[i] = g_mc_save_buf.file.settings.main_ranking.ship_types[i];
        g_stored_ranking_power_styles[i] = g_mc_save_buf.file.settings.main_ranking.power_styles[i];
        g_stored_ranking_loops[i] = g_mc_save_buf.file.settings.main_ranking.loops[i];
        g_stored_ranking_stages[i] = g_mc_save_buf.file.settings.main_ranking.stages[i];
        g_stored_ranking_hits[i] = g_mc_save_buf.file.settings.main_ranking.hits[i];
        g_stored_ranking_scores[i] = g_mc_save_buf.file.settings.main_ranking.scores[i];
        g_stored_ranking_score_tops[i] = g_mc_save_buf.file.settings.main_ranking.score_tops[i];
        g_stored_ranking_continues[i] = g_mc_save_buf.file.settings.main_ranking.continues[i];
        g_death_label_ranking_ship_types[i] = g_mc_save_buf.file.settings.death_label_ranking.ship_types[i];
        g_death_label_ranking_power_styles[i] = g_mc_save_buf.file.settings.death_label_ranking.power_styles[i];
        g_death_label_ranking_loops[i] = g_mc_save_buf.file.settings.death_label_ranking.loops[i];
        g_death_label_ranking_stages[i] = g_mc_save_buf.file.settings.death_label_ranking.stages[i];
        g_death_label_ranking_hits[i] = g_mc_save_buf.file.settings.death_label_ranking.hits[i];
        g_death_label_ranking_scores[i] = g_mc_save_buf.file.settings.death_label_ranking.scores[i];
        g_death_label_ranking_score_tops[i] = g_mc_save_buf.file.settings.death_label_ranking.score_tops[i];
        g_death_label_ranking_continues[i] = g_mc_save_buf.file.settings.death_label_ranking.continues[i];
    }
    for (i = 0; i < 15; i++) {
        g_ranking_names[i] = g_mc_save_buf.file.settings.main_ranking.names[i];
        g_death_label_ranking_names[i] = g_mc_save_buf.file.settings.death_label_ranking.names[i];
        g_stored_ranking_names[i] = g_mc_save_buf.file.settings.main_ranking.names[i];
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 30; j++) {
            g_death_label_ranking_texts[i][j] = g_mc_save_buf.file.settings.death_label_ranking_texts[i][j];
            g_stored_ranking_texts[i][j] = g_mc_save_buf.file.settings.main_ranking_texts[i][j];
        }
    }
    if (g_game_mode == 2) {
        for (i = 0; i < 5; i++) {
            g_ranking_ship_types[i] = g_mc_save_buf.file.settings.death_label_ranking.ship_types[i];
            g_ranking_power_styles[i] = g_mc_save_buf.file.settings.death_label_ranking.power_styles[i];
            g_ranking_loops[i] = g_mc_save_buf.file.settings.death_label_ranking.loops[i];
            g_ranking_stages[i] = g_mc_save_buf.file.settings.death_label_ranking.stages[i];
            g_ranking_hits[i] = g_mc_save_buf.file.settings.death_label_ranking.hits[i];
            g_ranking_scores[i] = g_mc_save_buf.file.settings.death_label_ranking.scores[i];
            g_ranking_score_tops[i] = g_mc_save_buf.file.settings.death_label_ranking.score_tops[i];
            g_ranking_continues[i] = g_mc_save_buf.file.settings.death_label_ranking.continues[i];
        }
        for (i = 0; i < 15; i++) {
            g_ranking_names[i] = g_mc_save_buf.file.settings.death_label_ranking.names[i];
        }
    }
    g_setting_coin_mode = g_mc_save_buf.file.settings.coin_mode;
    g_setting_continue = g_mc_save_buf.file.settings.continue_enabled;
    g_setting_demo_sound = g_mc_save_buf.file.settings.demo_sound;
    g_setting_chute_type = g_mc_save_buf.file.settings.chute_type;
    g_setting_screen_mode = g_mc_save_buf.file.settings.screen_mode;
    g_setting_difficulty = g_mc_save_buf.file.settings.difficulty;
    g_setting_extend = g_mc_save_buf.file.settings.extend;
    g_setting_ship_stock = g_mc_save_buf.file.settings.ship_stock;
    g_setting_rapid_fire = g_mc_save_buf.file.settings.rapid_fire;
    g_slowdown_setting = g_mc_save_buf.file.settings.slowdown_setting;
    g_pad_vib_state_p1 = g_mc_save_buf.file.settings.pad_vib_state_p1;
    g_pad_vib_state_p2 = g_mc_save_buf.file.settings.pad_vib_state_p2;
    g_setting_wallpaper = g_mc_save_buf.file.settings.wallpaper;
    g_pad_vib_enabled = g_mc_save_buf.file.settings.pad_vib_enabled;
    g_setting_autosave = g_mc_save_buf.file.settings.autosave;
    g_display_offset_x = g_mc_save_buf.file.settings.display_offset_x;
    g_display_offset_y = g_mc_save_buf.file.settings.display_offset_y;
    g_stage_select_unlocked = g_mc_save_buf.file.settings.stage_select_unlocked;
    g_unlocked_options = g_mc_save_buf.file.settings.unlocked_options;
    g_bgm_alternate_set = g_mc_save_buf.file.settings.bgm_alternate_set;
    g_screen_wide = g_mc_save_buf.file.settings.screen_wide;
    g_setting_replay_save = g_mc_save_buf.file.settings.replay_save;
    g_setting_screen_variant = g_mc_save_buf.file.settings.screen_variant;
    g_stage_map_enabled = g_mc_save_buf.file.settings.stage_map_enabled;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                g_stage_ranking_scores[i][j][k] = g_mc_save_buf.file.settings.stage_ranking_scores[i][j][k];
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g_p1_btn_map_a[i][j] = g_mc_save_buf.file.settings.button_map[i][j];
        }
    }
    menu_values_from_settings();
    display_settings_apply();
}

extern void display_set_offset(s8, s8);
extern s8 g_display_reset_pending;

void display_settings_apply(void)
{
    u16 selection;

    g_display_reset_pending = 1;
    display_set_offset(g_display_offset_x, g_display_offset_y);

    selection = g_setting_wallpaper;
    if (selection != 5) {
        menu_wallpaper_load_columns(selection);
    }
}

extern s32 g_autosave_step;

void save_snapshot_take(void) {
    s32 i;
    s32 j;
    s32 k;

    g_autosave_step = 0;
    for (i = 0; i < 5; i++) {
        g_save_snapshot.file.settings.main_ranking.ship_types[i] = g_ranking_ship_types[i];
        g_save_snapshot.file.settings.main_ranking.power_styles[i] = g_ranking_power_styles[i];
        g_save_snapshot.file.settings.main_ranking.loops[i] = g_ranking_loops[i];
        g_save_snapshot.file.settings.main_ranking.stages[i] = g_ranking_stages[i];
        g_save_snapshot.file.settings.main_ranking.hits[i] = g_ranking_hits[i];
        g_save_snapshot.file.settings.main_ranking.scores[i] = g_ranking_scores[i];
        g_save_snapshot.file.settings.main_ranking.score_tops[i] = g_ranking_score_tops[i];
        g_save_snapshot.file.settings.main_ranking.continues[i] = g_ranking_continues[i];
        g_save_snapshot.file.settings.death_label_ranking.ship_types[i] = g_death_label_ranking_ship_types[i];
        g_save_snapshot.file.settings.death_label_ranking.power_styles[i] = g_death_label_ranking_power_styles[i];
        g_save_snapshot.file.settings.death_label_ranking.loops[i] = g_death_label_ranking_loops[i];
        g_save_snapshot.file.settings.death_label_ranking.stages[i] = g_death_label_ranking_stages[i];
        g_save_snapshot.file.settings.death_label_ranking.hits[i] = g_death_label_ranking_hits[i];
        g_save_snapshot.file.settings.death_label_ranking.scores[i] = g_death_label_ranking_scores[i];
        g_save_snapshot.file.settings.death_label_ranking.score_tops[i] = g_death_label_ranking_score_tops[i];
        g_save_snapshot.file.settings.death_label_ranking.continues[i] = g_death_label_ranking_continues[i];
    }
    for (i = 0; i < 15; i++) {
        g_save_snapshot.file.settings.main_ranking.names[i] = g_ranking_names[i];
        g_save_snapshot.file.settings.death_label_ranking.names[i] = g_death_label_ranking_names[i];
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 30; j++) {
            g_save_snapshot.file.settings.death_label_ranking_texts[i][j] = g_death_label_ranking_texts[i][j];
            g_save_snapshot.file.settings.main_ranking_texts[i][j] = g_stored_ranking_texts[i][j];
        }
    }
    g_save_snapshot.file.settings.coin_mode = g_setting_coin_mode;
    g_save_snapshot.file.settings.continue_enabled = g_setting_continue;
    g_save_snapshot.file.settings.demo_sound = g_setting_demo_sound;
    g_save_snapshot.file.settings.chute_type = g_setting_chute_type;
    g_save_snapshot.file.settings.screen_mode = g_setting_screen_mode;
    g_save_snapshot.file.settings.difficulty = g_setting_difficulty;
    g_save_snapshot.file.settings.extend = g_setting_extend;
    g_save_snapshot.file.settings.ship_stock = g_setting_ship_stock;
    g_save_snapshot.file.settings.rapid_fire = g_setting_rapid_fire;
    g_save_snapshot.file.settings.slowdown_setting = g_slowdown_setting;
    g_save_snapshot.file.settings.pad_vib_state_p1 = g_pad_vib_state_p1;
    g_save_snapshot.file.settings.pad_vib_state_p2 = g_pad_vib_state_p2;
    g_save_snapshot.file.settings.wallpaper = g_setting_wallpaper;
    g_save_snapshot.file.settings.pad_vib_enabled = g_pad_vib_enabled;
    g_save_snapshot.file.settings.autosave = g_setting_autosave;
    g_save_snapshot.file.settings.display_offset_x = g_display_offset_x;
    g_save_snapshot.file.settings.display_offset_y = g_display_offset_y;
    g_save_snapshot.file.settings.stage_select_unlocked = g_stage_select_unlocked;
    g_save_snapshot.file.settings.unlocked_options = g_unlocked_options;
    g_save_snapshot.file.settings.bgm_alternate_set = g_bgm_alternate_set;
    g_save_snapshot.file.settings.screen_wide = g_screen_wide;
    g_save_snapshot.file.settings.replay_save = g_setting_replay_save;
    g_save_snapshot.file.settings.screen_variant = g_setting_screen_variant;
    g_save_snapshot.file.settings.stage_map_enabled = g_stage_map_enabled;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                g_save_snapshot.file.settings.stage_ranking_scores[i][j][k] = g_stage_ranking_scores[i][j][k];
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g_save_snapshot.file.settings.button_map[i][j] = g_p1_btn_map_a[i][j];
        }
    }
}


s32 save_snapshot_changed_check(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 stage;

    stage = 0;
    for (i = 0; i < 5; i++) {
        if (g_save_snapshot.file.settings.main_ranking.ship_types[i] != g_ranking_ship_types[i]) {
            printf("typhi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.power_styles[i] != g_ranking_power_styles[i]) {
            printf("kyohi chg[%d] [%d][%d]\n", i, g_save_snapshot.file.settings.main_ranking.power_styles[i], g_ranking_power_styles[i]);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.loops[i] != g_ranking_loops[i]) {
            printf("roundhi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.stages[i] != g_ranking_stages[i]) {
            printf("areahi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.hits[i] != g_ranking_hits[i]) {
            printf("gphi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.scores[i] != g_ranking_scores[i]) {
            printf("scohi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.score_tops[i] != g_ranking_score_tops[i]) {
            printf("okuhi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.main_ranking.continues[i] != g_ranking_continues[i]) {
            printf("cnthi chg\n", i);
            goto settings_changed;
        }
        if (g_save_snapshot.file.settings.death_label_ranking.ship_types[i] != g_death_label_ranking_ship_types[i] || g_save_snapshot.file.settings.death_label_ranking.power_styles[i] != g_death_label_ranking_power_styles[i] ||
            g_save_snapshot.file.settings.death_label_ranking.loops[i] != g_death_label_ranking_loops[i] || g_save_snapshot.file.settings.death_label_ranking.stages[i] != g_death_label_ranking_stages[i] ||
            g_save_snapshot.file.settings.death_label_ranking.hits[i] != g_death_label_ranking_hits[i] || g_save_snapshot.file.settings.death_label_ranking.scores[i] != g_death_label_ranking_scores[i] ||
            g_save_snapshot.file.settings.death_label_ranking.score_tops[i] != g_death_label_ranking_score_tops[i] || g_save_snapshot.file.settings.death_label_ranking.continues[i] != g_death_label_ranking_continues[i]) {
            goto settings_changed;
        }
    }
    stage++;
    for (i = 0; i < 15; i++) {
        if (g_save_snapshot.file.settings.main_ranking.names[i] != g_ranking_names[i] || g_save_snapshot.file.settings.death_label_ranking.names[i] != g_death_label_ranking_names[i]) {
            goto settings_changed;
        }
    }
    stage++;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 30; j++) {
            if (g_save_snapshot.file.settings.death_label_ranking_texts[i][j] != g_death_label_ranking_texts[i][j] || g_save_snapshot.file.settings.main_ranking_texts[i][j] != g_stored_ranking_texts[i][j]) {
                goto settings_changed;
            }
        }
    }
    if (g_save_snapshot.file.settings.coin_mode != g_setting_coin_mode) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.continue_enabled != g_setting_continue) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.demo_sound != g_setting_demo_sound) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.chute_type != g_setting_chute_type) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.screen_mode != g_setting_screen_mode) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.difficulty != g_setting_difficulty) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.extend != g_setting_extend) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.ship_stock != g_setting_ship_stock) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.rapid_fire != g_setting_rapid_fire) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.slowdown_setting != g_slowdown_setting) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.pad_vib_state_p1 != g_pad_vib_state_p1) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.pad_vib_state_p2 != g_pad_vib_state_p2) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.wallpaper != g_setting_wallpaper) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.pad_vib_enabled != g_pad_vib_enabled) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.autosave != g_setting_autosave) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.display_offset_x != g_display_offset_x) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.display_offset_y != g_display_offset_y) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.stage_select_unlocked != g_stage_select_unlocked) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.unlocked_options != g_unlocked_options) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.bgm_alternate_set != g_bgm_alternate_set) {
        printf("com_bgm\n");
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.screen_wide != g_screen_wide) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.replay_save != g_setting_replay_save) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.screen_variant != g_setting_screen_variant) {
        goto settings_changed;
    }
    stage++;
    if (g_save_snapshot.file.settings.stage_map_enabled != g_stage_map_enabled) {
        goto settings_changed;
    }
    stage++;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                if (g_save_snapshot.file.settings.stage_ranking_scores[i][j][k] != g_stage_ranking_scores[i][j][k]) {
                    goto settings_changed;
                }
            }
        }
    }
    stage++;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (g_save_snapshot.file.settings.button_map[i][j] != g_p1_btn_map_a[i][j]) {
                goto settings_changed;
            }
        }
    }
    printf("--Data Ok!--\n");
    return 0;
settings_changed:
    printf("--Data Chg!-[%d]-\n", stage);
    return 1;
}


s32 autosave_update(void) {
    if (g_setting_autosave == 0) {
        g_autosave_step = 10;
    }
    switch (g_autosave_step) {
    case 0:
        if (save_snapshot_changed_check() != 0) {
            g_autosave_step++;
        } else {
            g_autosave_step = 10;
        }
        break;
    case 1:
        save_block_from_settings();
        g_mc_operation_done = 0;
        g_autosave_step++;
    case 2:
        mc_autosave_update(0);
        if (g_mc_operation_done != 0) {
            g_mc_operation_done = 0;
            g_autosave_step = 10;
        }
        break;
    }
    if (g_autosave_step == 10) {
        save_snapshot_take();
        g_autosave_step = 0;
        return 1;
    }
    return 0;
}

extern void sfx_extend(void);
extern u16 g_unlocked_options_shown;

void mc_task_option_unlocked(void) {
#ifndef DDPDOJ_PC
    extern void mc_message_draw(s32, char *, s32, s32, s32, u16, s32);
#endif
    s16 pressed;

    switch (g_mc_step) {
    case 0:
        pressed = (s16)(s32)g_unlocked_options ^ (s16)g_unlocked_options_shown;
        pressed &= (s16)g_unlocked_options;
        if (pressed == 0) {
            g_mc_step = 99;
        } else {
            g_mc_step++;
        }
        break;
    case 1:
        if (pressed & 1) {
            sfx_extend();
            g_mc_step++;
        } else {
            g_mc_step = 3;
        }
        break;
    case 2:
        mc_message_draw(200, g_mc_msg_option_unlocked[0], 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step++;
        }
        break;
    case 3:
        if (pressed & 2) {
            sfx_extend();
            g_mc_step++;
        } else {
            g_mc_step = 5;
        }
        break;
    case 4:
        mc_message_draw(200, g_mc_msg_option_unlocked[1], 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step++;
        }
        break;
    case 5:
        if (pressed & 8) {
            sfx_extend();
            g_mc_step++;
        } else {
            g_mc_step = 7;
        }
        break;
    case 6:
        mc_message_draw(200, g_mc_msg_option_unlocked[2], 0, 20, 14, g_mc_message_alpha, 100);
        mc_confirm_button_draw();
        if (g_pad_trigger[2] & 0x20) {
            g_mc_step++;
        }
        break;
    case 7:
        g_mc_step = 99;
        break;
    case 99:
        g_mc_message_fade_out = 1;
        if (g_mc_message_alpha == 0) {
            g_mc_step = 0;
            g_mc_operation_phase = 2;
        }
        break;
    }
}

extern u16 g_unlocked_options_shown;
extern s32 g_autosave_unread_flag;

s32 unlock_notice_reset(void) {
    g_autosave_unread_flag = 0;
    g_unlocked_options_shown = g_unlocked_options;
    return 1;
}

void replay_slot_infos_clear(void)
{
    u8 *buffer;
    u8 *cursor;
    s32 blockIndex;
    s32 bytesCleared;
    s32 blockOffset;

    blockIndex = 0;
    blockOffset = 0;

    do {
        buffer = (u8 *)g_card_replay_slots;
        cursor = buffer + blockOffset;
        bytesCleared = 0;

        do {
            cursor[0] = 0;
            cursor[1] = 0;
            bytesCleared += 8;
            cursor[2] = 0;
            cursor[3] = 0;
            cursor[4] = 0;
            cursor[5] = 0;
            cursor[6] = 0;
            cursor[7] = 0;
            cursor += 8;
        } while (bytesCleared < 0x400);

        blockIndex += 1;
        blockOffset += 0x400;
    } while (blockIndex < 12);
}


void replay_slot_info_fill(s32 slot) {
    g_card_replay_slots[slot].header.p1_type = g_recorded_replay.payload.header.p1_type;
    g_card_replay_slots[slot].header.p1_doll = g_recorded_replay.payload.header.p1_doll;
    g_card_replay_slots[slot].header.p2_type = g_recorded_replay.payload.header.p2_type;
    g_card_replay_slots[slot].header.p2_doll = g_recorded_replay.payload.header.p2_doll;
    g_card_replay_slots[slot].header.difficulty = g_recorded_replay.payload.header.difficulty;
    g_card_replay_slots[slot].header.round = g_recorded_replay.payload.header.round;
    g_card_replay_slots[slot].header.stage = g_recorded_replay.payload.header.stage;
    g_card_replay_slots[slot].header.status = g_recorded_replay.payload.header.status;
    g_card_replay_slots[slot].header.laser_level = g_recorded_replay.payload.header.laser_level;
    g_card_replay_slots[slot].header.shot_level = g_recorded_replay.payload.header.shot_level;
    g_card_replay_slots[slot].header.hyper_stock = g_recorded_replay.payload.header.hyper_stock;
    g_card_replay_slots[slot].header.hyper_gauge = g_recorded_replay.payload.header.hyper_gauge;
    g_card_replay_slots[slot].header.rank = g_recorded_replay.payload.header.rank;
    g_card_replay_slots[slot].header.start = g_recorded_replay.payload.header.start;
    g_card_replay_slots[slot].header.death = g_recorded_replay.payload.header.death;
    g_card_replay_slots[slot].header.max_bomb = g_recorded_replay.payload.header.max_bomb;
    g_card_replay_slots[slot].header.stock_bomb = g_recorded_replay.payload.header.stock_bomb;
    g_card_replay_slots[slot].header.custom_rank = g_recorded_replay.payload.header.custom_rank;
    g_card_replay_slots[slot].header.ship_stock = g_recorded_replay.payload.header.ship_stock;
    g_card_replay_slots[slot].header.extend = g_recorded_replay.payload.header.extend;
    g_card_replay_slots[slot].header.hyper_active = g_recorded_replay.payload.header.hyper_active;
    g_card_replay_slots[slot].header.hyper_time_percent = g_recorded_replay.payload.header.hyper_time_percent;
    g_card_replay_slots[slot].header.maximum_level = g_recorded_replay.payload.header.maximum_level;
    g_card_replay_slots[slot].header.maximum_multiplier = g_recorded_replay.payload.header.maximum_multiplier;
    g_card_replay_slots[slot].header.hyper_uses = g_recorded_replay.payload.header.hyper_uses;
    g_card_replay_slots[slot].header.format_version = g_recorded_replay.payload.header.format_version;
    g_card_replay_slots[slot].header.status = 1;
    g_card_replay_slots[slot].header.other_40 = 0;
}

/* .sbss (the compiler lays these out in reverse) */
s8 mc_state_reset_state;
ReplaySessionId g_loaded_replay_id __attribute__((aligned(8)));
s32 g_mc_game_icon_size;
s32 g_mc_replay_icon_size;
s32 g_mc_operation;
s32 g_mc_file;
s32 g_mc_operation_phase;
s32 g_mc_task_step;
s32 g_mc_message_alpha;
s32 g_mc_operation_done;
s32 g_mc_message_fade_out;
s32 g_memcard_watch_step;
s32 g_mc_replay_list_loaded;
u8 g_mc_task __attribute__((aligned(4)));
u8 g_mc_wait __attribute__((aligned(4)));
u8 g_mc_startup_flags __attribute__((aligned(4)));
u8 g_mc_step __attribute__((aligned(4)));
u8 g_mc_choice __attribute__((aligned(4)));
u8 g_mc_message_variant __attribute__((aligned(4)));
u8 g_mc_wait_timer __attribute__((aligned(4)));
u8 g_memcard_watch_delay __attribute__((aligned(4)));
u8 g_mc_choice_cursor __attribute__((aligned(4)));
u8 g_mc_overwrite_confirmed __attribute__((aligned(4)));
s8 g_mc_replay_autosave;
s32 g_mc_poll_retries;
s32 g_mc_poll_step;
s32 g_mc_poll_error;
s32 g_mc_load_succeeded;
s32 g_mc_save_succeeded;
s8 g_mc_auto;
s32 g_mc_card_type;
s32 g_mc_card_free_kilobytes;
s32 g_mc_card_formatted;
s32 g_mc_info_call_result;
s32 g_mc_fd;
u16 g_mc_cursor_x __attribute__((aligned(4)));
u16 g_mc_choice_y __attribute__((aligned(4)));
u16 g_mc_cursor_target_x;
s32 mc_task_read_state_2;
s32 mc_task_read_state;
s32 mc_task_load_check_card_state;
u8 mc_task_startup_check_state_7;
u8 mc_task_startup_check_state_6;
u8 mc_task_startup_check_state_5;
u8 mc_task_startup_check_state_4;
s32 mc_task_startup_check_state_3;
s32 mc_task_startup_check_state_2;
s32 mc_task_startup_check_state;
s32 g_autosave_step;
s32 g_autosave_unread_flag;
s32 g_mc_slot;
s32 g_mc_port;

/* .bss (the compiler lays these out in reverse) */
SettingsCardBuffer g_mc_save_buf;
#ifndef DDPDOJ_PC
ReplayCardFile g_replay_file_loaded;
#endif
SettingsCardBuffer g_save_snapshot;
ReplayCardSlot g_card_replay_slots[12];
s32 g_card_file_read_ok[4];
CardDirectoryEntry g_card_directory[99] __attribute__((aligned(64)));
#ifdef DEATH_LABEL
u8 g_mc_game_icon_file[34864];
#else
u8 g_mc_game_icon_file[34816];
#endif
u8 g_mc_replay_icon_file[34816];
CardIcon g_mc_icon __attribute__((aligned(16)));
