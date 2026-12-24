#include "m_police_box.h"
#include "game.h"
#include "6E3240.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_lib.h"
#include "m_name_table.h"
#include "libc64/qrand.h"

#define mPB_get_force_set_item_goods func_800B6474_jp
#define mPB_get_force_set_item_item func_800B6520_jp
#define mPB_get_force_set_item_flower func_800B6564_jp
#define mPB_get_force_set_item_umbrella func_800B6618_jp
#define mPB_get_force_set_item func_800B6640_jp

u16 mPB_get_force_set_item(void);
/* Original native data tables, retained in the extracted data segment. */
#define goodsCategoryTable D_8010C5B0_jp
#define goodsProbabilityTable D_8010C5C4_jp
#define toolTable D_8010C5D8_jp
#define forceSelectProc D_8010C5E4_jp
#define forceSelectProbabilityTable D_8010C5F4_jp

extern u16 toolTable[5];
extern s32 goodsCategoryTable[5], goodsProbabilityTable[5], forceSelectProbabilityTable[4];
typedef u16 (*PoliceBoxItemSelectProc)(void);
extern PoliceBoxItemSelectProc forceSelectProc[4];

void mPB_copy_itemBuf(u16* itemBuf) {
    u16* keepItem = common_data.save.policeKeepItems;
    s32 count = 0;
    s32 i;

    for (i = 0; i < mPB_POLICE_BOX_ITEM_STORAGE_COUNT; i++) {
        if (*itemBuf != EMPTY_NO) {
            *keepItem = *itemBuf;
            count++;
            keepItem++;
        }
        itemBuf++;
    }
    for (i = count; i < mPB_POLICE_BOX_ITEM_STORAGE_COUNT; i++) {
        *keepItem++ = EMPTY_NO;
    }
}

s32 mPB_get_keep_item_sum(void) {
    u16* keepItem = common_data.save.policeKeepItems;
    s32 sum = 0;
    s32 i;

    for (i = 0; i < mPB_POLICE_BOX_ITEM_STORAGE_COUNT; i++) {
        if (*keepItem != EMPTY_NO) {
            sum++;
        }
        keepItem++;
    }
    return sum;
}

/* The original N64 accepts only name types 1 and 2 (not the later GC type 3). */
void mPB_keep_item(u16 item) {
    s32 type = GET_NAME_ITEM_TYPE(item);
    if (type == 2 || type == 1) {
        s32 count = mPB_get_keep_item_sum();
        if (count >= mPB_POLICE_BOX_ITEM_STORAGE_COUNT) {
            u16* keepItem = common_data.save.policeKeepItems;
            s32 i;
            for (i = 1; i < mPB_POLICE_BOX_ITEM_STORAGE_COUNT; i++) {
                keepItem[0] = keepItem[1];
                keepItem++;
            }
            count = mPB_POLICE_BOX_ITEM_STORAGE_COUNT - 1;
        }
        common_data.save.policeKeepItems[count] = item;
    }
}

void mPB_keep_all_item_in_block(s32 blockX, s32 blockZ) {
    u16 newItems[mPB_POLICE_BOX_ITEM_STORAGE_COUNT];
    s32 count;
    u16* blockItems;
    s32 itemType;
    s32 i;
    s32 keepItemSum;

    keepItemSum = mPB_get_keep_item_sum();
    blockItems = mFI_BkNumtoUtFGTop(blockX, blockZ);
    count = 0;
    bzero(newItems, sizeof(newItems));
    for (i = 0; i < UT_TOTAL_NUM; i++) {
        itemType = GET_NAME_ITEM_TYPE(*blockItems);
        if (itemType == 2 || itemType == 1) {
            if (count < mPB_POLICE_BOX_ITEM_STORAGE_COUNT) {
                newItems[count] = *blockItems;
                count++;
            } else {
                newItems[(s32)(fqrand() * 20.0f)] = *blockItems;
            }
            *blockItems = EMPTY_NO;
        }
        blockItems++;
    }
    if (count > 0) {
        s32 totalSum = count + keepItemSum;
        if (totalSum <= mPB_POLICE_BOX_ITEM_STORAGE_COUNT) {
            mem_copy((u8*)(common_data.save.policeKeepItems + keepItemSum), (u8*)newItems, count * sizeof(u16));
        } else {
            u16* dst = common_data.save.policeKeepItems;
            s32 saveCount = totalSum - mPB_POLICE_BOX_ITEM_STORAGE_COUNT;
            s32 keepSum = keepItemSum - saveCount;
            for (i = 0; i < keepSum; i++) {
                dst[i] = dst[i + saveCount];
            }
            mem_copy((u8*)(common_data.save.policeKeepItems + keepSum), (u8*)newItems, count * sizeof(u16));
        }
    }
    mFI_ClearDeposit(blockX, blockZ);
}

/* Keep the original table bounds/default and RNG comparison order. */
u16 mPB_get_force_set_item_goods(void) {
    u16 item = EMPTY_NO;
    s32 roll;
    s32 category = 5;
    s32 i;
    roll = (s32)(fqrand() * 100.0f);
    for (i = 0; i < 5; i++) {
        if (roll <= goodsProbabilityTable[i]) {
            category = i;
            break;
        }
    }
    mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0, goodsCategoryTable[category], 0);
    return item;
}

u16 mPB_get_force_set_item_item(void) {
    return toolTable[(s32)(fqrand() * 5.0f)];
}

u16 mPB_get_force_set_item_flower(void) {
    return 0x2901 + (u32)(fqrand() * 8.0f);
}

u16 mPB_get_force_set_item_umbrella(void) {
    u16 umbrella;
    mSP_RandomUmbSelect(&umbrella, 1);
    return umbrella;
}

u16 mPB_get_force_set_item(void) {
    s32 roll;
    s32 category = 4;
    s32 i;
    roll = (s32)(fqrand() * 100.0f);
    for (i = 0; i < 4; i++) {
        if (roll <= forceSelectProbabilityTable[i]) {
            category = i;
            break;
        }
    }
    return forceSelectProc[category]();
}

void mPB_force_set_keep_item(void) {
    if (mPB_get_keep_item_sum() < 6 && (s32)qrand() >= 0) {
        mPB_keep_item(mPB_get_force_set_item());
    }
}

void mPB_police_box_init(Game* game) {
    u16* keepItems = common_data.save.policeKeepItems;
    s32 i;
    mSP_SelectRandomItem_New(game, keepItems, 1, NULL, 0, 0, 8);
    mSP_SelectRandomItem_New(game, keepItems + 1, 2, NULL, 0, 2, 8);
    keepItems += 3;
    for (i = 3; i < mPB_POLICE_BOX_ITEM_STORAGE_COUNT; i++) {
        *keepItems++ = EMPTY_NO;
    }
}
