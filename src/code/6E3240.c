#include "global.h"
#include "game.h"
#include "libc64/qrand.h"
#include "6E3240.h"
#include "m_common_data.h"
#include "m_lib.h"
#include "m_private.h"
#include "sys_math.h"

typedef struct {
    u16 items[5];
} mSP_dummy_items_c;
extern mSP_dummy_items_c D_8010DADC_jp;
extern u8 D_600021C[];

/* Native list codes: ABC is a weighted request, not a direct list index. */
enum {
    mSP_LISTTYPE_COMMON, mSP_LISTTYPE_UNCOMMON, mSP_LISTTYPE_RARE,
    mSP_LISTTYPE_EVENT, mSP_LISTTYPE_TRAIN, mSP_LISTTYPE_LOTTERY,
    mSP_LISTTYPE_HALLOWEEN, mSP_LISTTYPE_PRESENT, mSP_LISTTYPE_ABC,
    mSP_LISTTYPE_CHRISTMAS, mSP_LISTTYPE_SNOW, mSP_LISTTYPE_HALLOWEEN2
};

/* Native list table omits the ABC request code. */
enum {
    mSP_LIST_A, mSP_LIST_B, mSP_LIST_C, mSP_LIST_EVENT, mSP_LIST_TRAIN,
    mSP_LIST_LOTTERY, mSP_LIST_HALLOWEEN, mSP_LIST_PRESENT,
    mSP_LIST_CHRISTMAS, mSP_LIST_SNOW, mSP_LIST_HALLOWEEN2
};

void mSP_InitItemTable(u16* item_table, s32 count) {
    s32 i;
    if (item_table == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        *item_table++ = 0;
    }
}

u16* mSP_SelectListFromPriority(u16** lists, u8* priorities, s32 list_type) {
    s32 i;
    u8* priority;
    if (list_type == mSP_LISTTYPE_EVENT) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_EVENT]);
    } else if (list_type == mSP_LISTTYPE_TRAIN) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_TRAIN]);
    } else if (list_type == mSP_LISTTYPE_LOTTERY) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_LOTTERY]);
    } else if (list_type == mSP_LISTTYPE_HALLOWEEN) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_HALLOWEEN]);
    } else if (list_type == mSP_LISTTYPE_HALLOWEEN2) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_HALLOWEEN2]);
    } else if (list_type == mSP_LISTTYPE_PRESENT) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_PRESENT]);
    } else if (list_type == mSP_LISTTYPE_CHRISTMAS) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_CHRISTMAS]);
    } else if (list_type == mSP_LISTTYPE_SNOW) {
        return Lib_SegmentedToVirtual(lists[mSP_LIST_SNOW]);
    }
    for (i = 0, priority = priorities; i < 3; i++, priority++) {
        if (list_type == *priority) {
            switch (i) {
                case 0:
                    return Lib_SegmentedToVirtual(lists[mSP_LIST_A]);
                case 1:
                    return Lib_SegmentedToVirtual(lists[mSP_LIST_B]);
                case 2:
                    return Lib_SegmentedToVirtual(lists[mSP_LIST_C]);
            }
        }
    }
    return Lib_SegmentedToVirtual(lists[mSP_LIST_A]);
}

void mSP_SetSeasonFTR_local_december(u16* item_table, s32 count, u16 ftr0, u16 ftr1) {
    if (count > 1) {
        item_table[0] = ftr0;
        item_table[1] = ftr1;
    } else if (fqrand() < 0.5f) {
        item_table[0] = ftr0;
    } else {
        item_table[0] = ftr1;
    }
}

void mSP_SetSeasonFTR(u16* item_table, s32 count) {
    lbRTC_time_c rtc_time = common_data.time.rtcTime;
    lbRTC_month_t month = rtc_time.month;
    lbRTC_day_t day = rtc_time.day;
    /* Native calendar includes two early-year seasonal furniture windows. */
    if (count > 0) {
        if ((month == 2 && day >= 20) || (month == 3 && day < 4)) {
            item_table[0] = 0x10E4;
        } else if ((month == 4 && day >= 20) || (month == 5 && day < 6)) {
            item_table[0] = 0x1DCC;
        } else if (month == 12) {
            if (day <= 24) {
                mSP_SetSeasonFTR_local_december(item_table, count, 0x1E0C, 0x1DD8);
            } else if (day >= 26) {
                mSP_SetSeasonFTR_local_december(item_table, count, 0x1220, 0x1224);
            }
        }
    }
}

u16* mSP_GetItemList(u16** lists, u8* priorities, s32 list_type) {
    if (list_type == mSP_LISTTYPE_ABC) {
        s32 roll = RANDOM(100);
        s32 power = mPr_GetGoodsPower();
        s32 rare;
        if (power < 0) {
            rare = 5;
        } else {
            rare = power + 5;
        }
        if (roll < rare) {
            return mSP_SelectListFromPriority(lists, priorities, mSP_LISTTYPE_RARE);
        } else if (roll < power + 40) {
            return mSP_SelectListFromPriority(lists, priorities, mSP_LISTTYPE_UNCOMMON);
        } else {
            return mSP_SelectListFromPriority(lists, priorities, mSP_LISTTYPE_COMMON);
        }
    } else {
        return mSP_SelectListFromPriority(lists, priorities, list_type);
    }
}

s32 mSP_GoodsExistAlready(u16* goods_table, s32 count, u16 item) {
    s32 i;
    if (goods_table != NULL) {
        for (i = 0; i < count; i++) {
            if (goods_table[i] == item) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 mSP_CountElementInCommonList(u16* list) {
    s32 count = 0;
    for (; list[0] != 0; list++, count++) {}
    return count;
}

s32 mSP_CountElementInClothList(s32* selected) {
    s32 count;
    lbRTC_time_c rtc_time = common_data.time.rtcTime;
    u8* count_p = Lib_SegmentedToVirtual(D_600021C);
    /* March-May is season 1; index 0 includes all-season clothing. */
    s32 cloth_season = (rtc_time.month + 9) % 12 / 3 + 1;
    count = count_p[0] + count_p[cloth_season];
    selected[0] = RANDOM(count);
    if (selected[0] >= count_p[0]) {
        s32 i;
        for (i = 1; i < cloth_season; i++) {
            selected[0] += count_p[i];
        }
    }
    return count;
}

s32 func_800BFC00_jp(u16* items, s32 count, u16* list) {
    s32 i;
    if (list == NULL) {
        for (i = 0; i < count; i++, items++) {
            *items = 0;
        }
        return TRUE;
    }
    return FALSE;
}

void mSP_SetDummyItem(u16* item_table, s32 count, s32 kind) {
    s32 i;
    mSP_dummy_items_c dummy_table = D_8010DADC_jp;
    u16 dummy_item = dummy_table.items[kind];
    for (i = 0; i < count; i++) {
        item_table[i] = dummy_item;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6E3240/mSP_SelectRandomItem_New.s")

s32 mSP_CountPriceTableElement(u16* price_table) {
    s32 n = 0;
    while (price_table[0] != 0xFFFF) {
        price_table++;
        n++;
    }
    return n;
}
