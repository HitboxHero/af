#ifndef C_6C97F0_H
#define C_6C97F0_H

#include "ultra64.h"
#include "lb_rtc.h"
#include "m_npc.h"

#define mNtc_BOARD_POST_COUNT 15
#define mNtc_MESSAGE_LEN 96

typedef struct {
    u8 message[mNtc_MESSAGE_LEN];
    lbRTC_time_c post_time;
} mNtc_board_post_c;

/* N64 message first: 0x60 bytes, then 8-byte RTC timestamp. */
typedef char NoticePostSizeCheck[(sizeof(mNtc_board_post_c) == 0x68) ? 1 : -1];
#define mNtc_ClearPage func_800A5B50_jp
#define mNtc_SetInitData func_800A5BC4_jp
#define mNtc_notice_write_num func_800A5CB0_jp
#define mNtc_notice_write func_800A5D30_jp
#define mNtc_set_landname_string func_800A5DF4_jp
#define mNtc_set_treasure_string func_800A5E58_jp
#define mNtc_set_near_old_nwrite_data func_800A62EC_jp
#define mNtc_make_auto_nwrite_day_string func_800A6384_jp
#define mNtc_set_auto_nwrite_common_string func_800A63F8_jp
#define mNtc_set_auto_nwrite_string func_800A6450_jp
#define mNtc_auto_nwrite_time_ct func_800A6548_jp

void mNtc_ClearPage(mNtc_board_post_c*, s32);
s32 mNtc_notice_write_num(void);
void mNtc_notice_write(mNtc_board_post_c*);
s32 mNtc_set_landname_string(char*);
void mNtc_set_treasure_string(AnmPersonalID_c*, u16, s32, s32);
void mNtc_set_near_old_nwrite_data(lbRTC_time_c*, u16*, u8*);
s32 mNtc_make_auto_nwrite_day_string(char*, s32, s32);
void mNtc_set_auto_nwrite_common_string(void);
void mNtc_set_auto_nwrite_string(u16);
void mNtc_auto_nwrite_time_ct(void);

void mNtc_SetInitData(void);
void func_800A65C4_jp(void);

#endif
