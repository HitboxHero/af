#include "global.h"
#include "6E3240.h"
#include "game.h"
#include "m_common_data.h"
#include "m_shop_native.h"
#include "m_event.h"
#include "lb_rtc.h"
#include "m_name_table.h"
#include "libc64/qrand.h"

extern s32 func_800C165C_jp(void);
extern u8 D_8010DC90_jp[4];
typedef char ShopEventEndTime_offset[(offsetof(ShopNativeData, shopEventEndTime) == 0xEDB8) ? 1 : -1];


lbRTC_hour_t mSP_GetShopCloseTime_Bgm(void) {
    s32 level = func_800C165C_jp();
    if (func_8007D318_jp(0)) {
        lbRTC_time_c end = SHOP_NATIVE.shopEventEndTime;
        return end.hour;
    }
    return D_8010DC90_jp[level];
}

/* GameCube mSP_InRenewal; original N64 renewal check uses two days. */
s32 func_800C23EC_jp(void) {
    if (func_8007D318_jp(0x20000000) == TRUE) {
        lbRTC_time_c renewTime = SHOP_NATIVE.shopRenewalTime;
        lbRTC_time_c* now = &common_data.time.rtcTime;
        lbRTC_Sub_DD(&renewTime, 2);
        if (lbRTC_IsOverTime(&renewTime, now) == TRUE ||
            lbRTC_IsEqualTime(now, &renewTime, lbRTC_CHECK_YEARS | lbRTC_CHECK_MONTHS | lbRTC_CHECK_DAYS)) {
            return TRUE;
        }
    }
    return FALSE;
}

#include "m_room_type.h"
#include "m_field_info.h"
extern s32 func_8008A81C_jp(u16, s32, s32, s32);
extern lbRTC_hour_t func_800C22F8_jp(void);
extern lbRTC_hour_t func_800C2354_jp(void);
extern s32 func_800C2E80_jp(void);
#define mSP_RandomHaniwaSelect func_800C2718_jp
#define mSP_CountBirth func_800C2AAC_jp
#define mSP_FtrBirthIdx2ItemNo func_800C2B70_jp
#define mSP_RandomOneFossilSelect func_800C2CC8_jp
#define mSP_SetGoods2ReservedPoint func_800C2DF0_jp
#define mSP_CheckSpecialSalesSoldOut func_800C2480_jp
s32 mSP_CheckSpecialSalesSoldOut(void) {
    if (func_8007D318_jp(0) == TRUE) {
        u16* item = SHOP_NATIVE.shopEventItems;
        s32 i;

        for (i = 0; i < 5; i++) {
            if (*item != EMPTY_NO &&
                (*item < 0x1F33 || *item >= 0x1F3D)) {
                return FALSE;
            }

            item++;
        }
    }

    return TRUE;
}

s32 func_800C2578_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;

    if (mEv_CheckFirstJob()) {
        return 2;
    }

    if (func_8007D318_jp(0) == TRUE) {
        lbRTC_time_c start = SHOP_NATIVE.shopEventStartTime;
        lbRTC_time_c end = SHOP_NATIVE.shopEventEndTime;

        if (lbRTC_IsOverTime(&start, &now) == 1 &&
            lbRTC_IsOverTime(&now, &end) == 1) {
            if (func_800C2480_jp() == TRUE) {
                return 1;
            }

            return 2;
        }

        if (lbRTC_IsOverTime(&now, &start) == 1) {
            return 0;
        }

        return 1;
    }

    {
        lbRTC_hour_t hour = now.hour;

        if (func_800C23EC_jp()) {
            return 3;
        }

        if (hour >= func_800C22F8_jp() &&
            hour < func_800C2354_jp()) {
            return 2;
        }

        if (hour >= 6 && hour < func_800C22F8_jp()) {
            return 0;
        }

        return 1;
    }
}

void mSP_RandomHaniwaSelect(u16* list, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        list[i] = EMPTY_NO;
    }

    for (i = 0; i < count; i++) {
        s32 set = FALSE;

        while (!set) {
            u16 item = 0x15B0 + (s32)(fqrand() * 127.0f) * 4;

            if (mSP_GoodsExistAlready(list, count, item) == FALSE) {
                list[i] = item;
                set = TRUE;
            } else if (count > 127) {
                list[i] = item;
                set = TRUE;
            }
        }
    }
}

typedef char ShopEventStart_offset[(offsetof(ShopNativeData, shopEventStartTime) == 0xEDB0) ? 1 : -1];
typedef char ShopEventItems_offset[(offsetof(ShopNativeData, shopEventItems) == 0xEDC0) ? 1 : -1];

void func_800C284C_jp(u16* list, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        list[i] = EMPTY_NO;
    }
    for (i = 0; i < count; i++) {
        s32 set = FALSE;
        while (!set) {
            u16 item = 0x2A00 + (s32)(fqrand() * 52.0f);
            if (mSP_GoodsExistAlready(list, count, item) == FALSE) {
                list[i] = item;
                set = TRUE;
            } else if (count > 52) {
                list[i] = item;
                set = TRUE;
            }
        }
    }
}

void mSP_RandomUmbSelect(u16* list, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        list[i] = EMPTY_NO;
    }
    for (i = 0; i < count; i++) {
        s32 set = FALSE;
        while (!set) {
            u16 umbrella = 0x2204 + (s32)(fqrand() * 32.0f);
            if (mSP_GoodsExistAlready(list, count, umbrella) == FALSE) {
                list[i] = umbrella;
                set = TRUE;
            } else if (count > 32) {
                list[i] = umbrella;
                set = TRUE;
            }
        }
    }
}

s32 mSP_CountBirth(u8 birthType) {
    s32 i;
    s32 count = 0;
    u8* birth = mRmTp_CheckFtrBirthInfoTop();

    for (i = 0; i < 0x3B3; i++) {
        if (*birth == birthType) {
            count++;
        }

        birth++;
    }

    return count;
}

u16 mSP_FtrBirthIdx2ItemNo(u8 birthType, s32 birthIndex) {
    s32 i;
    s32 count = 0;
    u8* birth = mRmTp_CheckFtrBirthInfoTop();

    for (i = 0; i < 0x3B3; i++) {
        if (*birth == birthType) {
            if (count == birthIndex) {
                return 0x1000 + i * 4;
            }

            count++;
        }

        birth++;
    }

    return 0x1E48;
}

s32 mSP_RandomOneFossilSelect(s32 multiFossil) {
    u8 birthType = multiFossil == FALSE ? 12 : 13;
    s32 count = func_800C2AAC_jp(birthType);
    f32 number = (f32)count;
    s32 index = (s32)(fqrand() * number);

    return func_800C2B70_jp(birthType, index);
}

/* GameCube mSP_Chk_HukubukuroSail */
s32 func_800C2D2C_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    if (now.month == 1 && now.day > 0 && now.day < 4) {
        return TRUE;
    }
    return FALSE;
}

s32 func_800C2D8C_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    lbRTC_year_t year = now.year;
    lbRTC_month_t month = now.month;
    lbRTC_day_t day = now.day;

    if (day == lbRTC_GetDaysByMonth(year, month)) {
        return TRUE;
    }

    return FALSE;
}

s32 mSP_SetGoods2ReservedPoint(u16 item, u16 reserve) {
    u16* fg = mFI_BkNumtoUtFGTop(0, 0);
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (*fg == reserve) {
            func_8008A81C_jp(item, i % 16, i / 16, FALSE);
            return TRUE;
        }

        fg++;
    }

    return FALSE;
}

/* GameCube mSP_CheckHallowinDay; native October 16 through 30. */
s32 func_800C2E80_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    s32 result = FALSE;
    if (now.month == 10) {
        s32 day = now.day;
        if (day >= 16 && day < 31) {
            result = TRUE;
        }
    }
    return result;
}

void func_800C2EE0_jp(void) {
    s32 scene = common_data.save.sceneNo;
    s32 previous = common_data.unk_10004;

    if (scene == 9 || scene == 23 || scene == 24 ||
        scene == 25 || scene == 29) {

        if (previous != 9 && previous != 23 &&
            previous != 24 && previous != 25 &&
            previous != 29 && previous != 30) {

            if (func_8007D318_jp(0) == TRUE) {
                common_data.shop_status = 1;
            } else if (func_800C2D8C_jp()) {
                common_data.shop_status = 3;
            } else if (func_800C2D2C_jp()) {
                common_data.shop_status = 4;
            } else if (func_800C2E80_jp()) {
                common_data.shop_status = 2;
            } else {
                common_data.shop_status = 0;
            }
        }
    }
}
