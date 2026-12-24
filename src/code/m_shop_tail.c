#include "global.h"
#include "game.h"
#include "m_common_data.h"
#include "m_shop_native.h"
#include "m_event.h"
#include "lb_rtc.h"
#include "m_name_table.h"
#include "libc64/qrand.h"

extern s32 func_800C165C_jp(void);
extern s32 func_800BF9B0_jp(u16*, s32, u16);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2480_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2578_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2718_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C284C_jp.s")

void mSP_RandomUmbSelect(u16* list, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        list[i] = EMPTY_NO;
    }
    for (i = 0; i < count; i++) {
        s32 set = FALSE;
        while (!set) {
            u16 umbrella = 0x2204 + (s32)(fqrand() * 32.0f);
            if (func_800BF9B0_jp(list, count, umbrella) == FALSE) {
                list[i] = umbrella;
                set = TRUE;
            } else if (count > 32) {
                list[i] = umbrella;
                set = TRUE;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2AAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2B70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2CC8_jp.s")

/* GameCube mSP_Chk_HukubukuroSail */
s32 func_800C2D2C_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    if (now.month == 1 && now.day > 0 && now.day < 4) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2D8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2DF0_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_tail/func_800C2EE0_jp.s")
