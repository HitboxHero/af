#include "global.h"
#include "6C97F0.h"
#include "m_common_data.h"
#include "m_handbill.h"
#include "m_item_name.h"
#include "m_mail.h"
#include "m_string.h"
#include "m_lib.h"
#include "m_npc.h"
#include "m_time.h"
#include "lb_reki.h"

#define mNtc_DATE_COUNT 39

typedef struct {
    s32 ids[4];
} mNtc_init_post_ids_c;

/* Native save record at 0x2F6A; the shared Save layout remains unchanged. */
#define NOTICEBOARD ((mNtc_board_post_c*)(void*)common_data.save.unk_02F6A)
extern mNtc_init_post_ids_c D_8010B4A0_jp;
/* The native final entry has its own disassembly label, but is contiguous. */
extern u16 D_8010B4B0_jp[mNtc_DATE_COUNT];
extern u8 D_8010B500_jp[];
extern lbRTC_ymd_t D_8010B504_jp[];
s32 func_800C165C_jp(void);

void mNtc_ClearPage(mNtc_board_post_c* page, s32 count) {
    for (; count != 0; count--) {
        page->post_time = mTM_rtcTime_clear_code;
        mem_clear(page->message, mNtc_MESSAGE_LEN, 0x20);
        page++;
    }
}

void mNtc_SetInitData(void) {
    mNtc_board_post_c* post;
    mNtc_init_post_ids_c handbill_no_tbl = D_8010B4A0_jp;
    lbRTC_time_c rtc_time;
    u8 header[16];
    u8 footer[16];
    s32 header_back_pos;
    s32 i;
    post = NOTICEBOARD;
    lbRTC_GetTime(&rtc_time);
    for (i = 0; i < 4; i++) {
        post->post_time = rtc_time;
        mHandbill_Load_HandbillFromRom(header, &header_back_pos, footer, post->message, handbill_no_tbl.ids[i]);
        post++;
    }
    mNtc_ClearPage(post, mNtc_BOARD_POST_COUNT - 4);
}

s32 mNtc_notice_write_num(void) {
    mNtc_board_post_c* post = NOTICEBOARD;
    s32 i;

    i = 0;
    while (i < mNtc_BOARD_POST_COUNT) {
        if (lbRTC_IsEqualTime(&post->post_time, &mTM_rtcTime_clear_code, lbRTC_CHECK_ALL) == TRUE) {
            break;
        }
        i++;
        post++;
    }
    return i;
}

void mNtc_notice_write(mNtc_board_post_c* new_post) {
    s32 write_num = mNtc_notice_write_num();
    if (write_num == mNtc_BOARD_POST_COUNT) {
        mNtc_board_post_c* post = NOTICEBOARD;
        s32 i;
        for (i = 0; i < mNtc_BOARD_POST_COUNT - 1; i++) {
            mem_copy((u8*)post, (u8*)(post + 1), sizeof(mNtc_board_post_c));
            post++;
        }
        mem_copy((u8*)post, (u8*)new_post, sizeof(mNtc_board_post_c));
    } else {
        mem_copy((u8*)(NOTICEBOARD + write_num), (u8*)new_post, sizeof(mNtc_board_post_c));
    }
}

s32 mNtc_set_landname_string(char* buf) {
    s32 len;
    mem_copy((u8*)buf, (u8*)common_data.save.landInfo.name, LAND_NAME_SIZE);
    len = mMl_strlen(common_data.save.landInfo.name, LAND_NAME_SIZE, 0x20);
    mem_copy((u8*)buf + len, D_8010B500_jp, 2);
    len += 2;
    return len;
}

void mNtc_set_treasure_string(AnmPersonalID_c* sender_id, u16 item_no, s32 block_x, s32 block_z) {
    char land_name[10];
    char anm_name[6];
    char item_name[10];
    char b_str;
    mNpc_GetNpcWorldNameAnm(anm_name, sender_id);
    mHandbill_Set_free_str(1, anm_name, 6);
    mIN_copy_name_str(item_name, item_no);
    mHandbill_Set_free_str(2, item_name, 10);
    /* N64 uses numeric acre names rather than the GC letter/number scheme. */
    b_str = block_z + '0';
    mHandbill_Set_free_str(3, &b_str, 1);
    b_str = block_x + '0';
    mHandbill_Set_free_str(4, &b_str, 1);
    mHandbill_Set_free_str(5, land_name, mNtc_set_landname_string(land_name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6C97F0/func_800A5F08_jp.s")

void mNtc_set_near_old_nwrite_data(lbRTC_time_c* time, u16* year, u8* num) {
    s16 date = (time->month << 8) + time->day;
    u16* date_p = D_8010B4B0_jp + mNtc_DATE_COUNT - 1;
    s32 i;
    for (i = mNtc_DATE_COUNT - 1; i >= 0; i--) {
        /* A notice on the current day becomes eligible at 06:00. */
        if (date > *date_p || (date == *date_p && time->hour >= 6)) {
            break;
        }
        date_p--;
    }
    if (i != -1) {
        *year = time->year;
        *num = i;
    } else {
        *year = time->year - 1;
        *num = mNtc_DATE_COUNT - 1;
    }
}

s32 mNtc_make_auto_nwrite_day_string(char* str, s32 month, s32 day) {
    char buf[4];
    s32 month_len;
    s32 day_len;
    month_len = mString_Load_MonthStringFromRom(buf, month);
    mem_copy((u8*)str, (u8*)buf, month_len);
    day_len = mString_Load_DayStringFromRom(buf, day);
    mem_copy((u8*)str + month_len, (u8*)buf, day_len);
    return month_len + day_len;
}

void mNtc_set_auto_nwrite_common_string(void) {
    char land_name[10];
    char shop_name[10];
    mHandbill_Set_free_str(0, land_name, mNtc_set_landname_string(land_name));
    mString_Load_StringFromRom(shop_name, 10, 0x558 + func_800C165C_jp());
    mHandbill_Set_free_str(1, shop_name, 10);
}

void mNtc_set_auto_nwrite_string(u16 year) {
    s32 len;
    lbRTC_ymd_t date;
    char buf[8];
    s32 i;
    lbRTC_ymd_t* date_p = D_8010B504_jp;
    lbRTC_weekday_t weekday;
    s32 day;
    for (i = 0; i < 2; i++) {
        date_p->year = year;
        if (!lbRk_ToSeiyouReki(&date, date_p)) {
            mem_copy((u8*)&date, (u8*)date_p, sizeof(date));
        }
        len = mNtc_make_auto_nwrite_day_string(buf, date.month, date.day);
        mHandbill_Set_free_str(i + 2, buf, len);
        date_p++;
    }
    weekday = lbRTC_Week(year, 10, 14);
    day = (weekday == 0) ? 8 : 15 - weekday;
    len = mNtc_make_auto_nwrite_day_string(buf, 10, day);
    mHandbill_Set_free_str(4, buf, len);
}

void mNtc_auto_nwrite_time_ct(void) {
    lbRTC_time_c rtc_time;
    if (lbRTC_IsEqualTime(&common_data.save.saveTime, &mTM_rtcTime_clear_code, lbRTC_CHECK_ALL) == TRUE) {
        lbRTC_GetTime(&rtc_time);
        mNtc_set_near_old_nwrite_data(&rtc_time, (u16*)&common_data.unk_10A79[1], (u8*)&common_data.unk_10A79[0]);
    } else {
        mNtc_set_near_old_nwrite_data(&common_data.save.saveTime, (u16*)&common_data.unk_10A79[1], (u8*)&common_data.unk_10A79[0]);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6C97F0/func_800A65C4_jp.s")
