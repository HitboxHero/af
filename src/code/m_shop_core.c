#include "global.h"
#include "game.h"
#include "m_common_data.h"
#include "m_shop_native.h"
#include "m_land.h"
#include "m_private.h"
#include "m_name_table.h"
#include "6E3240.h"
#include "libc64/qrand.h"

typedef char ShopVisitorIds_offset[(offsetof(ShopNativeData, visitorIds) == 0xEC82) ? 1 : -1];
typedef char ShopPriority_size_check[(sizeof(ShopPriority) == 1) ? 1 : -1];
typedef char ShopInfo_size_check[(sizeof(ShopInfo) == 2) ? 1 : -1];
typedef char ShopPriority_offset[(offsetof(ShopNativeData, shopPriority) == 0xEC7C) ? 1 : -1];
typedef char ShopItems_offset[(offsetof(ShopNativeData, shopItems) == 0xED22) ? 1 : -1];
typedef char ShopInfo_offset[(offsetof(ShopNativeData, shopInfo) == 0xED72) ? 1 : -1];
typedef char ShopSales_offset[(offsetof(ShopNativeData, shopSales) == 0xED74) ? 1 : -1];
typedef char ShopExchangeTime_offset[(offsetof(ShopNativeData, shopExchangeTime) == 0xED78) ? 1 : -1];
typedef char ShopRenewalTime_offset[(offsetof(ShopNativeData, shopRenewalTime) == 0xED80) ? 1 : -1];
typedef char ShopVisitorFlag_offset[(offsetof(ShopNativeData, shopVisitorFlag) == 0xED88) ? 1 : -1];

s32 func_800C0CF0_jp(void);
s32 func_800C0D48_jp(void);
void func_800C0DA0_jp(void);
void func_800C0BA0_jp(Game*);
void func_800C0CB4_jp(Game*);
void func_800C1C70_jp(void);
void func_800C1C38_jp(void);
void func_800C1D5C_jp(void);
s32 func_800C16F0_jp(void);
extern ShopPriority D_8010DC7C_jp[6];


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0490_jp.s")

/* Native shop-priority category. */
s32 func_800C05E0_jp(u16 item) {
    if (item >= 0x1000 && item < 0x1ECC) {
        return 0;
    }
    if (item >= 0x2000 && item < 0x2040) {
        return 1;
    }
    if (item >= 0x2400 && item < 0x24FF) {
        return 2;
    }
    if (item >= 0x2700 && item < 0x2740) {
        return 4;
    }
    if (item >= 0x2600 && item < 0x2640) {
        return 3;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/mSP_MakeRandomGoodsList.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C088C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C092C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0AAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0BA0_jp.s")

/* GameCube mSP_MakeLotteryList; original three-prize selection. */
void func_800C0CB4_jp(Game* game) {
    mSP_SelectRandomItem_New(game, SHOP_NATIVE.lotteryItems, 3, NULL, 0, 0, 5);
}

/* GameCube mSP_CheckExchangeDay2 */
s32 func_800C0CF0_jp(void) {
    ShopNativeData* shop = &SHOP_NATIVE;
    lbRTC_time_c snapshot;
    s32 equal;

    snapshot = common_data.time.rtcTime;
    equal = lbRTC_IsEqualTime(
        &snapshot,
        &shop->shopExchangeTime,
        lbRTC_CHECK_YEARS |
        lbRTC_CHECK_MONTHS |
        lbRTC_CHECK_DAYS
    );

    if (equal == 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/* GameCube mSP_CheckExchangeMonth */
s32 func_800C0D48_jp(void) {
    ShopNativeData* shop = &SHOP_NATIVE;
    lbRTC_time_c snapshot;
    s32 equal;

    snapshot = common_data.time.rtcTime;
    equal = lbRTC_IsEqualTime(
        &snapshot,
        &shop->shopExchangeTime,
        lbRTC_CHECK_YEARS |
        lbRTC_CHECK_MONTHS
    );

    if (equal == 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/* GameCube mSP_NewExchangeDay */
void func_800C0DA0_jp(void) {
    ShopNativeData* shop = &SHOP_NATIVE;
    lbRTC_time_c snapshot;

    snapshot = common_data.time.rtcTime;
    shop->shopExchangeTime = snapshot;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0DEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0E98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1070_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/mSP_ExchangeLineUp_InGame.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1498_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C15A8_jp.s")

/* GameCube mSP_SetNewVisitor */
s32 func_800C1610_jp(void) {
    if (mLd_PlayerManKindCheck()) {
        SHOP_NATIVE.shopVisitorFlag = TRUE;
        return TRUE;
    }
    return FALSE;
}

/* GameCube mSP_GetSalesSum */
u32 func_800C164C_jp(void) {
    return SHOP_NATIVE.shopSales;
}

/* GameCube mSP_GetShopLevel */
s32 func_800C165C_jp(void) {
    u16 level = SHOP_NATIVE.shopInfo.level;
    return level;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1674_jp.s")

/* GameCube mSP_GetRealShopLevel; native thresholds 25k, 90k, 240k. */
s32 func_800C16F0_jp(void) {
    u32 sales = func_800C164C_jp();
    if (sales >= 240000 && SHOP_NATIVE.shopVisitorFlag != FALSE) {
        return 3;
    } else if (sales >= 90000) {
        return 2;
    } else if (sales >= 25000) {
        return 1;
    }
    return 0;
}

/* GameCube mSP_GetGoodsPercent */
s32 func_800C1764_jp(s32 priority) {
    s32 power = mPr_GetGoodsPower();
    if (priority >= 0 && priority <= 2) {
        s32 rare = power < 0 ? 5 : power + 5;
        switch (priority) {
            case 0: return 60 - power;
            case 1: return power - rare + 40;
            case 2: return rare;
            default: return 0;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C17F8_jp.s")

/* GameCube mSP_GetGoodsPriority; N64 packed byte per category. */
void func_800C1BF0_jp(u8* priorities, s32 category) {
    ShopPriority* list = &SHOP_NATIVE.shopPriority[category];
    priorities[0] = list->a;
    priorities[1] = list->b;
    priorities[2] = list->c;
}

/* GameCube mSP_SetExchangeDay */
void func_800C1C38_jp(void) {
    SHOP_NATIVE.shopExchangeTime = common_data.time.rtcTime;
}

/* GameCube mSP_InitGoods; native 31 slots. */
void func_800C1C70_jp(void) {
    s32 i;
    u16* items = SHOP_NATIVE.shopItems;
    for (i = 0; i < 31; i++, items++) {
        *items = EMPTY_NO;
    }
}

/* GameCube mSP_ExchangeLineUp_ZeldaMalloc */
void func_800C1CB8_jp(void) {
    func_800C1C70_jp();
    func_800C0BA0_jp(NULL);
    func_800C1C38_jp();
}

/* GameCube mSP_LotteryLineUp_ZeldaMalloc */
void func_800C1CE8_jp(void) {
    func_800C0CB4_jp(NULL);
}

/* GameCube mSP_ExchangeLineUp_GameAlloc */
void func_800C1D08_jp(Game* game) {
    func_800C1C70_jp();
    func_800C0BA0_jp(game);
    func_800C1C38_jp();
}

/* GameCube mSP_LotteryLineUp_GameAlloc */
void func_800C1D3C_jp(Game* game) {
    func_800C0CB4_jp(game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1D5C_jp.s")

void mSP_DecideUniqueCommonList(ShopPriority* priority) {
    *priority = D_8010DC7C_jp[(s32)(fqrand() * 6.0f)];
}

/* GameCube mSP_DecideGoodsCommonList */
void func_800C1F08_jp(void) {
    mSP_DecideUniqueCommonList(&SHOP_NATIVE.shopPriority[0]);
    mSP_DecideUniqueCommonList(&SHOP_NATIVE.shopPriority[1]);
    mSP_DecideUniqueCommonList(&SHOP_NATIVE.shopPriority[2]);
    mSP_DecideUniqueCommonList(&SHOP_NATIVE.shopPriority[3]);
    mSP_DecideUniqueCommonList(&SHOP_NATIVE.shopPriority[4]);
}

/* GameCube mSP_ShopGameStartCt */
void func_800C1F5C_jp(Game* game) {
    func_800C1F08_jp();
    func_800C1D5C_jp();
    mSP_ExchangeLineUp_InGame(game);
}
