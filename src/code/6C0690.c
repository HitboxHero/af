#include "global.h"
#include "m_common_data.h"
#include "m_house.h"
#include "m_field_info.h"
#include "6C0690.h"

s32 func_8007D650_jp(void);

typedef struct HomeHraFlags {
    u8 house_updated : 1;
    u8 unk_1 : 1;
    u8 hra_member : 1;
    u8 unk_3 : 5;
} HomeHraFlags;

typedef struct HomeHraFields {
    lbRTC_ymd_t mark_time;
    HomeHraFlags flags;
} HomeHraFields;

/* Native room evaluation fields at home +0x18 and +0x1C.
 * Keep the recovered view local until the shared home layout is established. */
#define HOME_HRA(house) ((HomeHraFields*)((house)->unk_016 + 2))
typedef char HomeHra_date_offset[(offsetof(mHm_hs_c, unk_016) + 2 == 0x18) ? 1 : -1];
typedef char HomeHra_flags_offset[(offsetof(HomeHraFields, flags) == 4) ? 1 : -1];
typedef char HomeHra_size_check[(sizeof(mHm_hs_c) == 0xB48) ? 1 : -1];


void func_8009C9F0_jp(s32 houseNo) {
    mHm_hs_c* house = &common_data.save.homes[houseNo];

    HOME_HRA(house)->flags.house_updated = 0;
    bzero(&HOME_HRA(house)->mark_time, sizeof(lbRTC_ymd_t));
}

void func_8009CA54_jp(void) {
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++) {
        func_8009C9F0_jp(i);
    }
}

/* GameCube counterpart: mMkRm_GetMarkOrder. */
s32 func_8009CA94_jp(s32 playerNo) {
    if (func_8007D650_jp() == FALSE &&
        playerNo < PLAYER_NUM) {
        s32 index = mHS_get_arrange_idx(playerNo);
        lbRTC_time_c now = common_data.time.rtcTime;
        lbRTC_year_t year = HOME_HRA(&common_data.save.homes[index])->mark_time.year;
        lbRTC_month_t month = HOME_HRA(&common_data.save.homes[index])->mark_time.month;
        lbRTC_day_t day = HOME_HRA(&common_data.save.homes[index])->mark_time.day;

        if (year != now.year ||
            month != now.month ||
            day != now.day) {
            return TRUE;
        }
    }

    return FALSE;
}

/* GameCube counterpart: mMkRm_ReportMarkEnd. */
void func_8009CB5C_jp(s32 playerNo) {
    if (playerNo < PLAYER_NUM) {
        s32 index = mHS_get_arrange_idx(playerNo);
        lbRTC_time_c now = common_data.time.rtcTime;
        mHm_hs_c* house = &common_data.save.homes[index];

        HOME_HRA(house)->flags.house_updated = 0;
        HOME_HRA(house)->mark_time.year = now.year;
        HOME_HRA(house)->mark_time.month = now.month;
        HOME_HRA(house)->mark_time.day = now.day;
    }
}

/* GameCube counterpart: mMkRm_ReportChangePlayerRoom; native only marks the room updated. */
void func_8009CC00_jp(void) {
    s32 playerNo = common_data.playerNumber;

    if (playerNo < PLAYER_NUM) {
        s32 index = mHS_get_arrange_idx(playerNo);
        u16 fieldId = mFI_GetFieldId();

        if ((fieldId & 0xF000) == 0x6000 &&
            (u16)(fieldId - 0x6000) == index) {
            mHm_hs_c* house = &common_data.save.homes[index];
            HOME_HRA(house)->flags.house_updated = 1;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6C0690/func_8009CC94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6C0690/mMkRm_MarkRoom.s")
