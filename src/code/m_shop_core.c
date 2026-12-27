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
extern u8* D_8010DC1C_jp[4];
extern u16 D_8010DC2C_jp[4][2];
s32 func_800C2D2C_jp(void);
s32 func_800C2D8C_jp(void);
s32 func_800C0490_jp(u16, s32, s32, Game*);
s32 func_800C165C_jp(void);
void mSP_MakeRandomGoodsList(Game*, s32*, u16*);
void func_800C0AAC_jp(s8*, u8*, s32);


#include "m_event.h"
#include "m_handbill.h"
#include "m_item_name.h"
#include "m_mail.h"
#include "6DA460.h"

extern s32 func_80094C10_jp(s32);
extern s32 D_8010DC3C_jp[4][2];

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

void mSP_MakeRandomGoodsList(Game* game, s32* count, u16* goods) {
    s32 level = func_800C165C_jp();
    u8* config = D_8010DC1C_jp[level];
    ShopNativeData* shop = &SHOP_NATIVE;
    u16 rare;
    if (config[3] != 0) {
        mSP_SelectRandomItem_New(game, &rare, 1, NULL, 0, 0, 2);
    } else {
        rare = EMPTY_NO;
    }
    SHOP_NATIVE.rareItem = rare;
    mSP_SelectRandomItem_New(game, goods + *count, config[2], NULL, 0, 0, 8);
    mSP_SetSeasonFTR(goods + *count, config[2]);
    *count += config[2];
    if (func_800C2D2C_jp()) {
        ((s8*)shop->unk_ED68)[0] += (s8)config[0];
    } else {
        mSP_SelectRandomItem_New(game, goods + *count, config[0], NULL, 0, 1, 8);
        *count += config[0];
    }
    mSP_SelectRandomItem_New(game, goods + *count, config[1], NULL, 0, 2, 8);
    *count += config[1];
    mSP_SelectRandomItem_New(game, goods + *count, config[4], NULL, 0, 3, 8);
    *count += config[4];
    mSP_SelectRandomItem_New(game, goods + *count, config[5], NULL, 0, 4, 8);
    *count += config[5];
}

#define mSP_CountElementInGoodsList func_800C088C_jp

s32 mSP_CountElementInGoodsList(void) {
    u16* items = SHOP_NATIVE.shopItems;
    s32 count = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(SHOP_NATIVE.shopItems); i++) {
        if (items[i] != 0) {
            count++;
        }
    }
    return count;
}

/* GameCube mSP_SelectTool; original N64 tool and umbrella stock. */
void func_800C092C_jp(u16* goods, s32* count, s32 toolCount, s32 level) {
    s32 added = 0;
    u32 sales = SHOP_NATIVE.shopSales;
    f32 toolMax;
    if (level > 0) {
        toolMax = 4.0f;
    } else if (sales < 3000) {
        toolMax = 1.0f;
    } else if (sales < 8000) {
        toolMax = 2.0f;
    } else if (sales < 12000) {
        toolMax = 3.0f;
    } else {
        toolMax = 4.0f;
    }
    if (toolCount > (s32)toolMax) {
        toolCount = (s32)toolMax;
    }
    while (added < toolCount) {
        s32 index = (s32)(fqrand() * toolMax);
        u16 item = D_8010DC2C_jp[index][1];
        if (!mSP_GoodsExistAlready(goods, *count, item)) {
            goods[*count] = item;
            added++;
            (*count)++;
        }
    }
    mSP_RandomUmbSelect(goods + *count, 1);
    (*count)++;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C0AAC_jp.s")

/* GameCube mSP_MakeGoodsList; native seasonal stock. */
void func_800C0BA0_jp(Game* game) {
    u16* items = SHOP_NATIVE.shopItems;
    ShopNativeData* shop = &SHOP_NATIVE;
    s32 count = 0;
    s32 level = func_800C165C_jp();
    u8* config = D_8010DC1C_jp[level];
    s32 toolCount = config[9];
    s32 plantCount = config[10];
    if (!func_800C2D8C_jp()) {
        if (func_800C2D2C_jp()) {
            ((s8*)shop->unk_ED68)[0] = 0;
        }
        mSP_MakeRandomGoodsList(game, &count, items);
        if (func_800C2D2C_jp()) {
            ((s8*)shop->unk_ED68)[0] += (s8)toolCount;
            ((s8*)shop->unk_ED68)[0] += (s8)plantCount;
            ((s8*)shop->unk_ED68)[0] += (s8)config[8];
            if (level == 3) {
                ((s8*)shop->unk_ED68)[0]++;
            }
        } else {
            func_800C092C_jp(items, &count, toolCount, level & 3);
            func_800C0AAC_jp((s8*)shop->unk_ED68, config, plantCount);
        }
    }
}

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

/* GameCube mSP_SearchRareFurniture; native furniture range. */
s32 func_800C0DEC_jp(u16* goods, s32 count, Game* game) {
    s32 i = 0;
    if (count > 0) {
        u16* item = goods;
        do {
            if (*item >= 0x1000 && *item < 0x1ECC) {
                s32 category = func_800C05E0_jp(*item);
                if (category != -1 && func_800C0490_jp(*item, 0, 2, game)) {
                    return *item;
                }
            }
            i++;
            item++;
        } while (i != count);
    }
    return -1;
}

/* GameCube counterpart: mSP_ShopItsumoChirashi */
void func_800C0E98_jp(s32 houseNo, s32 shopLevel,
                      u16 item, s32 type, s32 sendProc) {
    char itemName[10];
    s32 headerBackStart;
    Mail_c leaflet;
    MailContent* content = &leaflet.content;
    s32 playerNo;
    s32 freeIndex;
    s32 typeIndex;

    if (common_data.save.homes[houseNo].ownerID.landId != 0xFFFF) {
        freeIndex = mMl_chk_mail_free_space(
            common_data.save.homes[houseNo].mailbox, 10);

        playerNo = func_80094C10_jp(houseNo) & 3;
        if (func_800816C0_jp(playerNo) != TRUE) {
            mIN_copy_name_str(itemName, item);
            mHandbill_Set_free_str(7, itemName, 10);

            mMl_clear_mail(&leaflet);

            typeIndex = type & 1;
            mHandbill_Load_HandbillFromRom(
                content->header,
                &headerBackStart,
                content->footer,
                content->body,
                D_8010DC3C_jp[shopLevel][typeIndex]);

            content->font = 0;
            content->headerBackStart = headerBackStart;
            content->mailType = 2;
            content->paperType = 0x37;

            if (sendProc == 0) {
                mPO_receipt_proc(&leaflet, 1);
            } else if (freeIndex >= 0) {
                mPr_CopyPersonalID(
                    &leaflet.header.recipient.personalID,
                    &common_data.save.saveFilePrivateInfo[
                        func_80094C10_jp(houseNo) & 3].playerId);

                leaflet.header.recipient.type = 0;

                mMl_copy_mail(
                    &common_data.save.homes[houseNo].mailbox[freeIndex],
                    &leaflet);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1070_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/mSP_ExchangeLineUp_InGame.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_shop_core/func_800C1498_jp.s")

s32 func_800C15A8_jp(void) {
    PersonalID_c* id = SHOP_NATIVE.visitorIds;
    s32 result = 0;
    s32 i;
    for (i = 0; i < 10; i++, id++) {
        if (!mPr_NullCheckPersonalID(id)) {
            result++;
        }
    }
    return result;
}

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
