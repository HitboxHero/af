#define mAGrw_SetAroundBlockInfo func_80AB0810_jp
#define mAGrw_GetGrassMax func_80AB4754_jp
#define mAGrw_CancelOn func_80AB31E0_jp
#include "global.h"
#include "m_time.h"
#include "m_police_box.h"
#include "m_scene_table.h"
#include "m_common_data.h"
#include "m_name_table.h"
#include "m_field_make.h"
#include "m_snowman.h"
#include "lb_rtc.h"
#include "m_event.h"
#include "m_all_grow.h"
#include "game.h"
#include "6E3240.h"
#include "libc64/qrand.h"

typedef struct DumpGrowInfo {
    s32 blockX, blockZ, utX, utZ;
    u16* blockData;
} DumpGrowInfo;
s32 func_80AB41FC_jp(lbRTC_time_c*, lbRTC_time_c*);
void func_80AB43CC_jp(DumpGrowInfo*);
extern s32 D_80AB52E4_jp[10];

extern void func_800A3CF0_jp(u16*, u16, u32*, u16*, u16*, u8);

typedef struct GrowInfo {
    /* 0x00 */ Foreground* around[4];
    /* 0x10 */ s32 checkPlant;
    /* 0x14 */ s32 pastDays;
    /* 0x18 */ s32 flowerTime;
    /* 0x1C */ s32 spoilKabu;
    /* 0x20 */ s32 blockX;
    /* 0x24 */ s32 blockZ;
    /* 0x28 */ s32 utX;
    /* 0x2C */ s32 utZ;
    /* 0x30 */ s32 depositedItem;
    /* 0x34 */ s32 moneyTreeCount;
    /* 0x38 */ u8 fossilRecord;
    /* 0x39 */ u8 unk_39[3];
    /* 0x3C */ s32 fossilNum;
    /* 0x40 */ u8 honeycombRecord;
    /* 0x41 */ u8 furnitureRecord;
    /* 0x42 */ u8 moneyStoneFound;
    /* 0x43 */ u8 unk_43;
} GrowInfo; // size = 0x44

typedef char GrowInfo_size_check[(sizeof(GrowInfo) == 0x44) ? 1 : -1];
typedef char GrowInfo_pastDays_offset[((u32)&((GrowInfo*)0)->pastDays == 0x14) ? 1 : -1];
typedef char GrowInfo_honeycomb_offset[((u32)&((GrowInfo*)0)->honeycombRecord == 0x40) ? 1 : -1];

s32 func_80AB0A3C_jp(u16*, s32);
s32 func_80AB0B58_jp(u16*, GrowInfo*, s32, s32);
void func_80AB0F6C_jp(u16*, s32, s32);
s32 func_80AB0FA8_jp(u16*, GrowInfo*, s32, s32, s32, s32);
typedef s32 (*GrowthTreeProc)(u16);
extern GrowthTreeProc D_80AB5208_jp[7];
extern u16 D_80AB5224_jp[12];
s32 func_80AB13F0_jp(u8*, u16, u16, s32);
s32 func_80AB1334_jp(u16*, GrowInfo*);
typedef struct CarpBlockInfo {
    u8 signboardInBlock : 1;
    u8 carpAlreadyExists : 1;
    u8 villagerHouseInBlock : 1;
    u8 signboardCount : 5;
} CarpBlockInfo;
typedef struct CarpInfo {
    CarpBlockInfo blockFlags[30];
    u8 signboardBlocks;
    u8 carpBlocks;
    u8 villagerHouseBlocks;
} CarpInfo;
typedef char CarpInfo_size_check[(sizeof(CarpInfo) == 0x21) ? 1 : -1];
extern u16 B_80AB5340_jp[16];
extern u8 B_80AB5360_jp[30];
extern s32 func_800A4184_jp(u8*, u16, s32);
extern u8 func_800A41BC_jp(u8);
void func_80AB1574_jp(s32, u16);
void func_80AB1800_jp(Foreground*, u8*, u8*);
void func_80AB18D0_jp(s32);
void func_80AB2014_jp(u16*, u16*, s32, s32);
void func_80AB2DE4_jp(u16*, mCoBG_unkStructUnion*, u16*, GrowInfo*, s32);
u8 func_80AB19D4_jp(u16*);
u16 func_80AB1A88_jp(u16);
void func_80AB1AA4_jp(u16*, u8);
void func_80AB1F00_jp(u16*, u16*, s32*, s32*);
s32 func_80AB218C_jp(lbRTC_time_c*);
void func_80AB2210_jp(CarpBlockInfo*, u16*);
void func_80AB2314_jp(CarpInfo*, Foreground*);
void func_80AB23F4_jp(u16*, s32);
void func_80AB248C_jp(u16*, s32, s32);
void func_80AB2510_jp(CarpInfo*, Foreground*);
void func_80AB2958_jp(CarpInfo*, Foreground*, s32);
void func_80AB2C6C_jp(CarpInfo*, Foreground*);
void func_80AB2CE8_jp(Foreground*);
void mAGrw_CancelOn(u16*, s32, s32);
void func_80AB36A4_jp(u16*, s32, s32, s32, s32, s32, s32);
void func_80AB3774_jp(u16*, u16*, s32, s32);
typedef s32 (*GrowthCancelProc)(u16);
extern GrowthCancelProc D_80AB52B4_jp[10];
extern u8 B_80AB5380_jp[30];
extern void func_800C2718_jp(u16*, s32);
extern s8 D_80AB51D0_jp[10][4];

/* GameCube mAGrw_ClearGrowInfo */
void func_80AB07C0_jp(GrowInfo* info) {
    bzero(info, sizeof(GrowInfo));
}

/* GameCube mAGrw_GetTreeGrowCond */
u8 func_80AB07E0_jp(s32 x, s32 z) {
    return (x ^ z) & 1;
}

/* GameCube mAGrw_ClearAroundBlockInfo */
void func_80AB07F4_jp(GrowInfo* info) {
    s32 i;
    Foreground** block = info->around;
    for (i = 0; i < 4; i++, block++) {
        *block = NULL;
    }
}

#include "m_field_info.h"
#include "m_collision_bg.h"

extern s32 D_80AB52DC_jp[2];

extern s32 func_80072880_jp(u32 attribute);
extern s32 func_800728B4_jp(mCoBG_unkStructUnion* col);


u8 func_80AB47D8_jp(u16*, mCoBG_unkStructUnion*,
                    u16*, s32, s32);
void func_80AB4988_jp(u16*, u16, mCoBG_unkStructUnion*,
                      u8*, u16*, s32, s32);
void func_80AB457C_jp(u16*);
extern xyz_t D_80AB530C_jp, D_80AB5318_jp, D_80AB5324_jp, D_80AB5330_jp;

// Established sibling names retain native linker symbols.
#define mAGrw_GetDepositAbleFlatNum func_80AB391C_jp
#define mAGrw_SearchDump func_80AB4328_jp
#define mAGrw_ClearDumpArea func_80AB43CC_jp
#define mAGrw_SetItemDump func_80AB4674_jp
#define mAGrw_ClearGrass func_80AB4DE4_jp
#define mAGrw_AllMeltSnowman func_80AB4E9C_jp
#define mAGrw_CheckClearDumpDay func_80AB41FC_jp
#define mAGrw_GetChangeAbleGrass func_80AB47D8_jp
#define mAGrw_PutGrassBlock func_80AB4988_jp

void mAGrw_SetAroundBlockInfo(GrowInfo* info, s32 bx, s32 bz) {
    func_80AB07F4_jp(info);
    if (bx > 0) {
        info->around[2] = &common_data.save.foreground[bz][bx - 1];
    }
    if (bx < 4) {
        info->around[3] = &common_data.save.foreground[bz][bx + 1];
    }
    if (bz > 0) {
        info->around[0] = &common_data.save.foreground[bz - 1][bx];
    }
    if (bz < 5) {
        /* Preserve the original south-neighbor indexing, also present on GameCube. */
        info->around[1] = &common_data.save.foreground[bz + 1][bz];
    }
}

/* GameCube mAGrw_get_pastDays */
u8 func_80AB08EC_jp(lbRTC_time_c* now, lbRTC_time_c* lastGrowTime) {
    lbRTC_time_c temp;
    s32 pastDays;
    lbRTC_TimeCopy(&temp, lastGrowTime);
    for (pastDays = 0; pastDays < 6; pastDays++) {
        if (lbRTC_IsOverTime(now, &temp) == 1) {
            break;
        }
        lbRTC_Add_DD(&temp, 1);
    }
    return pastDays;
}

/* GameCube mAGrw_CheckSpoilKabuTime */
s32 func_80AB0970_jp(lbRTC_time_c* growTime, lbRTC_time_c* now) {
    lbRTC_time_c temp;
    s32 days = 0;
    s32 spoil = FALSE;

    lbRTC_TimeCopy(&temp, growTime);
    if (temp.weekday != 0 && temp.weekday < 7) {
        days = 7 - temp.weekday;
    }
    lbRTC_Add_DD(&temp, days);
    if (lbRTC_IsOverTime(&temp, now) == 1) {
        spoil = TRUE;
    }
    return spoil;
}

s32 func_80AB09EC_jp(lbRTC_time_c* time) {
    lbRTC_month_t month = time->month;
    lbRTC_day_t day = time->day;
    s32 result = 1;

    if ((month == 2 && day >= 25) ||
        (month >= 3 && month < 12) ||
        (month == 12 && day < 10)) {
        result = 0;
    }
    return result;
}

/* GameCube aAGrw_GrowFlower; native includes seasonal withering. */
s32 func_80AB0A3C_jp(u16* item, s32 winter) {
    s32 result = FALSE;
    if (*item >= 0x83C && *item < 0x84E) {
        result = TRUE;
        if (!winter) {
            if (*item < 0x845) {
                *item += 9;
            }
        } else {
            if (*item >= 0x845) {
                *item -= 9;
            }
        }
    }
    return result;
}

/* GameCube mAGrw_GetUpUt */
#define mAGrw_GetUpUt func_80AB0A90_jp
void mAGrw_GetUpUt(u16** output, u16* item, Foreground* around, s32 x, s32 z) {
    if (z > 0) {
        *output = item - UT_Z_NUM;
    } else if (around != NULL) {
        *output = x + around->items[UT_Z_NUM - 1];
    }
}

/* GameCube mAGrw_GetDownUt */
#define mAGrw_GetDownUt func_80AB0AC4_jp
void mAGrw_GetDownUt(u16** output, u16* item, Foreground* around, s32 x, s32 z) {
    if (z < UT_Z_NUM - 1) {
        *output = item + UT_Z_NUM;
    } else if (around != NULL) {
        *output = x + around->items[0];
    }
}

/* GameCube mAGrw_GetLeftUt */
void func_80AB0AF8_jp(u16** output, u16* item, Foreground* around, s32 x, s32 z) {
    if (x > 0) {
        *output = item - 1;
    } else if (around != NULL) {
        *output = &around->items[z][UT_X_NUM - 1];
    }
}

/* GameCube mAGrw_GetRightUt */
#define mAGrw_GetRightUt func_80AB0B28_jp
void mAGrw_GetRightUt(u16** output, u16* item, Foreground* around, s32 x, s32 z) {
    if (x < UT_X_NUM - 1) {
        *output = item + 1;
    } else if (around != NULL) {
        *output = (z + around->items)[0];
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0B58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0E54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0E78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0E9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0EC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0EE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0F08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB0F2C_jp.s")

/* GameCube mAGrw_GrowTree_sub */
void func_80AB0F6C_jp(u16* item, s32 checkPlant, s32 pastDays) {
    *item = bg_item_fg_sub_tree_grow(*item, pastDays - 1, checkPlant);
}

/* GameCube mAGrw_GrowTree */
s32 func_80AB0FA8_jp(u16* item, GrowInfo* info, s32 utX, s32 utZ, s32 checkPlant, s32 pastDays) {
    s32 result = FALSE;
    if ((*item >= 0x800 && *item < 0x83C) || (*item >= 0x84F && *item < 0x854)) {
        s32 i;
        if (func_80AB0B58_jp(item, info, utX, utZ) == TRUE) {
            for (i = 0; i < 7; i++) {
                if (D_80AB5208_jp[i](*item) == TRUE) {
                    func_80AB0F6C_jp(item, checkPlant, pastDays);
                    break;
                }
            }
        }
        result = TRUE;
    }
    return result;
}

/* GameCube mAGrw_GrowPlant_First */
s32 func_80AB106C_jp(u16* item, GrowInfo* info) {
    s32 result = FALSE;
    if (((*item & 0xF000) >> 12) == 0 && ((*item & 0x800) >> 11) == 1) {
        if (info->checkPlant != -1) {
            result = func_80AB0A3C_jp(item, info->flowerTime);
        }
    }
    return result;
}

s32 func_80AB10D0_jp(u16* item, GrowInfo* info) {
    s32 result = FALSE;

    if (((*item & 0xF000) >> 12) == 0) {
        if (((*item & 0x800) >> 11) == 1) {
            switch (info->checkPlant) {
                case -1:
                    *item = 0;
                    result = TRUE;
                    break;

                case 0:
                    result = func_80AB0A3C_jp(
                        item, info->flowerTime);

                    if (result == FALSE) {
                        if ((*item >= 0x800 && *item < 0x83C) ||
                            (*item >= 0x84F && *item < 0x854)) {
                            *item = 0x84E;
                            result = TRUE;
                        } else if (*item == 0x84E) {
                            *item = 0;
                            result = TRUE;
                        }
                    }
                    break;

                default:
                    result = func_80AB0A3C_jp(
                        item, info->flowerTime);

                    if (result == FALSE) {
                        result = func_80AB0FA8_jp(
                            item, info, info->utX, info->utZ,
                            info->checkPlant, info->pastDays);

                        if (result == FALSE && *item == 0x84E) {
                            *item = 0;
                            result = TRUE;
                        }
                    }
                    break;
            }
        } else if (*item >= 8 && *item < 11) {
            switch (info->checkPlant) {
                case -1:
                    *item = 0;
                    break;
            }

            result = TRUE;
        }
    }

    return result;
}

/* GameCube mAGrw_MeltSnowman */
s32 func_80AB1240_jp(u16* item, GrowInfo* info) {
    return mSN_MeltSnowman(item, info->pastDays);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB1264_jp.s")

/* Native: Spoiled turnip check */
s32 func_80AB1334_jp(u16* item, GrowInfo* growInfo) {
    s32 res = 0;

    if (((*item & 0xF000) >> 12) == 2 &&
        ((*item & 0x0F00) >> 8) == 15) {
        if (growInfo != 0) {
            if (growInfo->spoilKabu == 1) {
                *item = 0x2F03;
            }
        } else {
            *item = 0x2F03;
        }

        res = 1;
    }

    return res;
}

s32 func_80AB1398_jp(u16* item, GrowInfo* info UNUSED) {
    s32 result = FALSE;
    if (*item == 0x2F03) {
        *item = 0;
        result = TRUE;
    }
    return result;
}

/* GameCube mAGrw_ClearShineGround */
s32 func_80AB13C4_jp(u16* item, GrowInfo* info UNUSED) {
    s32 result = FALSE;
    if (*item == 0x5C) {
        *item = 0;
        result = TRUE;
    }
    return result;
}

s32 func_80AB13F0_jp(u8* record, u16 item, u16 target, s32 blockIndex) {
    s32 result = FALSE;
    if (item == target) {
        *record |= 1 << blockIndex;
        result = TRUE;
    }
    return result;
}

/* GameCube mAGrw_RecordHoneycombTree */
s32 func_80AB142C_jp(u16* item, GrowInfo* info) {
    return func_80AB13F0_jp(&info->honeycombRecord, *item, 0x5E, info->blockX);
}

/* GameCube mAGrw_RecordFtrTree */
s32 func_80AB1468_jp(u16* item, GrowInfo* info) {
    return func_80AB13F0_jp(&info->furnitureRecord, *item, 0x5F, info->blockX);
}

/* Native: Fossil record */
s32 func_80AB14A4_jp(u16* item, GrowInfo* growInfo) {
    s32 res = 0;

    if (growInfo->depositedItem == 1) {
        res = func_800A4184_jp(&growInfo->fossilRecord,
                               *item, growInfo->blockX);

        if (res == 1) {
            growInfo->fossilNum++;
        }
    }

    return res;
}

/* GameCube mAGrw_CountMoneyTree */
s32 func_80AB150C_jp(u16* item, GrowInfo* info) {
    s32 result = FALSE;
    if (*item == 0x69) {
        info->moneyTreeCount++;
        result = TRUE;
    }
    return result;
}

/* GameCube mAGrw_CheckMoneyStone */
s32 func_80AB153C_jp(u16* item, GrowInfo* info) {
    s32 result = FALSE;
    if ((*item >= 0x6A && *item < 0x6F) || *item == 0x6F) {
        info->moneyStoneFound = TRUE;
        result = TRUE;
    }
    return result;
}

void func_80AB1574_jp(s32 blockX, u16 item) {
    u8 counts[6];
    s32 possible = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        counts[i] = func_80055E34_jp(
            common_data.save.foreground[i][blockX].items[0]);

        if (counts[i] > 0) {
            possible++;
        }
    }

    if (possible > 0) {
        s32 selected = (s32)(fqrand() * possible);

        for (i = 0; i < 6; i++) {
            if (counts[i] > 0) {
                if (selected == 0) {
                    mAGrw_ChangeItemBlock2(
                        common_data.save.foreground[i][blockX].items[0],
                        item, counts[i]);
                    break;
                } else {
                    selected--;
                }
            }
        }
    }
}

/* GameCube mAGrw_SetHoneycombTree */
void func_80AB1680_jp(u8 honeycombRecord) {
    s32 blockNum = func_800A41BC_jp(honeycombRecord);
    s32 i;

    if (blockNum < 5) {
        for (i = 0; i < 5; i++) {
            if (((honeycombRecord >> (i + 1)) & 1) == 0) {
                func_80AB1574_jp(i, 0x005E);
            }
        }
    }
}

void func_80AB16F4_jp(u8 record) {
    s32 blockNum;
    s32 selected;
    s32 vacantLines;
    s32 n;
    s32 i;
    s32 j;

    blockNum = func_800A41BC_jp(record);

    if (blockNum < 2) {
        vacantLines = 5 - blockNum;
        n = 2 - blockNum;

        for (i = 0; i < n; i++) {
            selected = (s32)(fqrand() * vacantLines);

            for (j = 0; j < 5; j++) {
                if (((record >> (j + 1)) & 1) == 0) {
                    if (selected == 0) {
                        func_80AB1574_jp(j, 0x005F);
                        record |= 1 << (j + 1);
                        vacantLines--;
                        break;
                    } else {
                        selected--;
                    }
                }
            }
        }
    }
}

void func_80AB1800_jp(Foreground* fg, u8* counts, u8* remaining) {
    s32 idx = (s32)((f32)*remaining * fqrand());
    s32 i;

    for (i = 0; i < 30; i++, fg++, counts++) {
        if (*counts > 0) {
            if (idx <= 0) {
                mAGrw_ChangeItemBlock2(fg->items[0], 0x69, *counts);
                (*counts)--;
                if (*counts == 0) {
                    (*remaining)--;
                }
                break;
            }
            idx--;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB18D0_jp.s")

/* GameCube mAGrw_CountNormalStone */
u8 func_80AB19D4_jp(u16* blockItems) {
    u8 normalStone = 0;
    s32 i;

    if (blockItems != 0) {
        for (i = 0; i < 256; i++) {
            if (*blockItems >= 0x0063 &&
                *blockItems <= 0x0067) {
                normalStone++;
            }

            blockItems++;
        }
    }

    return normalStone;
}

/* GameCube mAGrw_ToMoneyStone */
u16 func_80AB1A88_jp(u16 stone) {
    u16 index = stone - 0x63;
    return index + 0x6A;
}

/* GameCube mAGrw_SetMoneyStoneBlock */
void func_80AB1AA4_jp(u16* items, u8 candidateNum) {
    s32 selected = (s32)(fqrand() * candidateNum);
    s32 i;

    for (i = 0; i < 256; i++) {
        if (*items >= 0x0063 && *items <= 0x0067) {
            if (selected <= 0) {
                *items = func_80AB1A88_jp(*items);
                break;
            } else {
                selected--;
            }
        }

        items++;
    }
}

void func_80AB1B4C_jp(u16* items) {
    u8* counts = B_80AB5360_jp;
    u8 candidateBlocks = 0;
    s32 total = 0;
    s32 selected;
    s32 i;

    bzero(counts, 30);

    for (i = 0; i < 30; i++) {
        counts[0] = func_80AB19D4_jp(items);

        if (counts[0] > 0) {
            candidateBlocks++;
            total += counts[0];
        }

        counts++;
        items += 256;
    }

    items -= 30 * 256;

    if (total > 0) {
        counts = B_80AB5360_jp;
        selected = (s32)(fqrand() * candidateBlocks);

        for (i = 0; i < 30; i++) {
            if (counts[0] > 0) {
                if (selected <= 0) {
                    func_80AB1AA4_jp(items, counts[0]);
                    break;
                }

                selected--;
            }

            counts++;
            items += 256;
        }
    }
}

/* GameCube mAGrw_SetTree0Info */
void func_80AB1C60_jp(u16* tree0Info, u16* items) {
    s32 z;
    s32 x;

    bzero(tree0Info, 16 * sizeof(u16));

    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++) {
            if (*items == 0x0800 ||
                *items == 0x0805 ||
                *items == 0x080D ||
                *items == 0x0815 ||
                *items == 0x081D ||
                *items == 0x0825 ||
                *items == 0x082D ||
                *items == 0x0832 ||
                *items == 0x0837 ||
                *items == 0x084F) {
                *tree0Info |= 1 << x;
            }

            items++;
        }

        tree0Info++;
    }
}

/* GameCube mAGrw_ResetTree0Info */
void func_80AB1DCC_jp(u16* tree0Info, u8* normalTrees,
                      u8* otherTrees, u16* items) {
    s32 z;
    s32 x;

    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++) {
            if (((*tree0Info >> x) & 1) == 1) {
                if (*items == 0x084E) {
                    *tree0Info &= ~(1 << x);
                } else if (*items >= 0x0800 &&
                           *items < 0x0805) {
                    (*normalTrees)++;
                } else if (*items != 0) {
                    (*otherTrees)++;
                }
            }

            items++;
        }

        tree0Info++;
    }
}

void func_80AB1F00_jp(u16* items, u16* tree0Info,
                      s32* normalTrees, s32* otherTrees) {
    s32 normal = TRUE;
    s32* count = otherTrees;
    s32 selected;
    s32 z;
    s32 x;

    if (*normalTrees > 0) {
        count = normalTrees;
    } else {
        normal = FALSE;
    }

    selected = (s32)(*count * fqrand());

    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++, items++) {
            if (((*tree0Info >> x) & 1) == 1) {
                if ((*items >= 0x0800 &&
                     *items < 0x0805) == normal) {
                    if (selected <= 0) {
                        *tree0Info &= ~(1 << x);
                        *items = 0x084E;
                        (*count)--;
                        z = 16;
                        break;
                    }

                    selected--;
                }
            }
        }

        tree0Info++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB2014_jp.s")

/* GameCube mAGrw_CheckCarpTime */
s32 func_80AB218C_jp(lbRTC_time_c* time) {
    s32 carpType = 0;

    if (mEv_check_schedule(0x18) == 1) {
        carpType = 1;
    } else if ((time->month == 4 && time->day >= 29) ||
               (time->month == 5 && time->day <= 5)) {
        carpType = 2;
    }

    return carpType;
}

/* GameCube mAGrw_SetCarpBlockInfo */
void func_80AB2210_jp(CarpBlockInfo* blockInfo, u16* items) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (*items >= 0x5810 && *items <= 0x5824) {
            blockInfo->signboardInBlock = 1;
            blockInfo->signboardCount++;
        } else if (*items == 0x5839) {
            blockInfo->carpAlreadyExists = 1;
        } else if (*items >= 0x5000 && *items < 0x50DA) {
            blockInfo->villagerHouseInBlock = 1;
        }

        items++;
    }
}

/* GameCube mAGrw_SetCarpInfo */
void func_80AB2314_jp(CarpInfo* carpInfo, Foreground* fgBlock) {
    CarpBlockInfo* blockInfo = carpInfo->blockFlags;
    s32 i;

    for (i = 0; i < 30; i++) {
        func_80AB2210_jp(blockInfo, fgBlock->items[0]);

        if (blockInfo->carpAlreadyExists == 1) {
            carpInfo->carpBlocks++;
            blockInfo->signboardInBlock = 0;
        } else if (blockInfo->signboardInBlock == 1) {
            carpInfo->signboardBlocks++;
        }

        if (blockInfo->villagerHouseInBlock == 1) {
            carpInfo->villagerHouseBlocks++;
        }

        blockInfo++;
        fgBlock++;
    }
}

/* GameCube mAGrw_SetCarpBlock */
void func_80AB23F4_jp(u16* items, s32 signboardCount) {
    s32 selected;
    s32 i;

    if (signboardCount > 0 && items != 0) {
        selected = (s32)(fqrand() * signboardCount);

        for (i = 0; i < 256; i++) {
            if (*items >= 0x5810 && *items <= 0x5824) {
                if (selected <= 0) {
                    *items = 0x5839;
                    break;
                } else {
                    selected--;
                }
            }

            items++;
        }
    }
}

/* GameCube mAGrw_ClearCarpBlock */
void func_80AB248C_jp(u16* items, s32 blockX, s32 blockZ) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (*items == 0x5839) {
            *items = mFM_GetReseveName(blockX, blockZ);
        }

        items++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB2510_jp.s")

/* GameCube mAGrw_SetCarpOnHomeBlock; native selection and field flags. */
void func_80AB2958_jp(CarpInfo* carpInfo, Foreground* fgBlock, s32 count) {
    CarpBlockInfo* blockInfo;
    Foreground* start = fgBlock;
    u8 house = 1;
    u8 available[2];
    s32 i;
    s32 selected;

    bzero(available, sizeof(available));
    blockInfo = carpInfo->blockFlags;

    for (i = 0; i < 30; i++) {
        if (blockInfo->signboardInBlock == 1) {
            if (blockInfo->villagerHouseInBlock == 1) {
                available[1]++;
            } else {
                available[0]++;
            }
        }
        blockInfo++;
    }

    while (count != 0 && carpInfo->signboardBlocks != 0) {
        while (available[house] != 0 && count != 0) {
            blockInfo = carpInfo->blockFlags;
            fgBlock = start;
            selected = (s32)(available[house] * fqrand());

            for (i = 0; i < 30; i++) {
                if (blockInfo->signboardInBlock == 1 &&
                    blockInfo->villagerHouseInBlock == house) {
                    if (selected <= 0) {
                        func_80AB23F4_jp(
                            fgBlock->items[0],
                            blockInfo->signboardCount
                        );
                        blockInfo->signboardInBlock = 0;
                        carpInfo->signboardBlocks--;
                        blockInfo->carpAlreadyExists = 1;
                        carpInfo->carpBlocks++;
                        available[house]--;
                        count--;
                        break;
                    } else {
                        selected--;
                    }
                }

                fgBlock++;
                blockInfo++;
            }
        }

        if (available[0] == 0 && available[1] == 0) {
            break;
        }

        house ^= 1;
    }
}

/* GameCube mAGrw_SetEnoughCarp */
void func_80AB2C6C_jp(CarpInfo* carpInfo, Foreground* fgBlock) {
    s32 count;
    s32 signboardBlocks;

    func_80AB2510_jp(carpInfo, fgBlock);

    if (carpInfo->signboardBlocks > 3 &&
        carpInfo->carpBlocks < 5) {
        count = 5 - carpInfo->carpBlocks;
        signboardBlocks = carpInfo->signboardBlocks - 3;

        if (count > signboardBlocks) {
            count = signboardBlocks;
        }

        if (count > 0) {
            func_80AB2958_jp(carpInfo, fgBlock, count);
        }
    }
}

/* GameCube mAGrw_ClearAllCarp */
void func_80AB2CE8_jp(Foreground* fgBlock) {
    s32 bz;
    s32 bx;

    for (bz = 0; bz < 6; bz++) {
        for (bx = 0; bx < 5; bx++) {
            func_80AB248C_jp(fgBlock->items[0],
                             bx + 1, bz + 1);
            fgBlock++;
        }
    }
}

/* GameCube mAGrw_SetCarp, preserving native 5-by-6 foreground. */
void func_80AB2D6C_jp(lbRTC_time_c* time) {
    s32 state = func_80AB218C_jp(time);
    Foreground* fg = common_data.save.foreground[0];
    CarpInfo info;
    if (state == 1 || state == 2) {
        if (state == 1) {
            bzero(&info, sizeof(info));
            func_80AB2314_jp(&info, fg);
            func_80AB2C6C_jp(&info, fg);
        } else {
            func_80AB2CE8_jp(fg);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB2DE4_jp.s")

/* GameCube mAGrw_GrowFieldFgItem; native five-by-six field. */
void func_80AB2FD8_jp(lbRTC_time_c* now, lbRTC_time_c* lastGrowTime,
                      s32 flowerTime, s32 spoilKabu, u8* fossilRecord,
                      s32* fossilNum, s32 procType) {
    u8 normalTrees;
    u8 otherTrees;
    mCoBG_unkStructUnion* col;
    Foreground* fgBlock;
    GrowInfo info;
    s32 bz;
    s32 bx;

    fgBlock = common_data.save.foreground[0];
    func_80AB07C0_jp(&info);
    info.spoilKabu = spoilKabu;

    if (procType == 1) {
        info.pastDays = func_80AB08EC_jp(now, lastGrowTime);
    } else if (procType == 2) {
        if (now->day != common_data.save.allGrowRenewTime.day) {
            info.pastDays = -1;
        } else {
            info.pastDays = 0;
        }
    }

    info.flowerTime = flowerTime;

    for (bz = 0; bz < 6; bz++) {
        for (bx = 0; bx < 5; bx++) {
            normalTrees = 0;
            otherTrees = 0;

            func_80AB1C60_jp(B_80AB5340_jp, fgBlock->items[0]);
            info.blockX = bx + 1;
            info.blockZ = bz + 1;
            col = mFI_GetBkNum2ColTop(info.blockX, info.blockZ);

            if (col != NULL) {
                if (procType == 1) {
                    mAGrw_SetAroundBlockInfo(&info, bx, bz);
                }

                func_80AB2DE4_jp(fgBlock->items[0], col,
                                     common_data.save.deposit[bx + bz * 5], &info, procType);
            }

            func_80AB1DCC_jp(B_80AB5340_jp, &normalTrees, &otherTrees, fgBlock->items[0]);
            func_80AB2014_jp(fgBlock->items[0], B_80AB5340_jp, normalTrees, otherTrees);
            fgBlock++;
        }
    }

    *fossilRecord = info.fossilRecord;
    *fossilNum = info.fossilNum;

    func_80AB1680_jp(info.honeycombRecord);
    func_80AB16F4_jp(info.furnitureRecord);
    func_80AB18D0_jp(info.moneyTreeCount);

    if (!info.moneyStoneFound) {
        func_80AB1B4C_jp(common_data.save.foreground[0][0].items[0]);
    }
}

void mAGrw_CancelOn(u16* cancel, s32 x, s32 z) {
    if (x < 0) return;
    if (x >= 80) return;
    if (z < 0) return;
    if (z >= 96) return;

    {
        s32 bx = x / 16;
        s32 bz = z / 16;
        s32 utX = x % 16;
        s32 utZ = z % 16;
        cancel += (bx + bz * 5) * 16;
        cancel += utZ;
        *cancel |= 1 << utX;
    }
}

/* GameCube mAGrw_CheckCancel12; retain native comparison order and repeated checks. */
s32 func_80AB327C_jp(u16 item) {
    if (item == TREE_S0 || item == TREE_APPLE_S0 || item == TREE_ORANGE_S0 ||
        item == TREE_PEACH_S0 || item == TREE_PEAR_S0 || item == TREE_CHERRY_S0 ||
        item == TREE_1000BELLS_S0 || item == TREE_10000BELLS_S0 || item == TREE_30000BELLS_S0 ||
        item == TREE_1000BELLS_S0 || item == TREE_10000BELLS_S0 || item == TREE_30000BELLS_S0 ||
        item == TREE_100BELLS_S0 || item == TREE_S1 || item == TREE_APPLE_S1 ||
        item == TREE_ORANGE_S1 || item == TREE_PEACH_S1 || item == TREE_PEAR_S1 ||
        item == TREE_CHERRY_S1 || item == TREE_1000BELLS_S1 || item == TREE_10000BELLS_S1 ||
        item == TREE_30000BELLS_S1 || item == TREE_1000BELLS_S1 || item == TREE_10000BELLS_S1 ||
        item == TREE_30000BELLS_S1 || item == TREE_100BELLS_S1) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel32; retain native comparison order and repeated checks. */
s32 func_80AB3370_jp(u16 item) {
    if (item == TREE_S2 || item == TREE_APPLE_S2 || item == TREE_ORANGE_S2 ||
        item == TREE_PEACH_S2 || item == TREE_PEAR_S2 || item == TREE_CHERRY_S2 ||
        item == TREE_1000BELLS_S2 || item == TREE_10000BELLS_S2 || item == TREE_30000BELLS_S2 ||
        item == TREE_1000BELLS_S2 || item == TREE_10000BELLS_S2 || item == TREE_30000BELLS_S2 ||
        item == TREE_100BELLS_S2 || item == TREE || item == TREE_APPLE_FRUIT ||
        item == TREE_ORANGE_FRUIT || item == TREE_PEACH_FRUIT || item == TREE_PEAR_FRUIT ||
        item == TREE_CHERRY_FRUIT || item == TREE_1000BELLS || item == TREE_10000BELLS ||
        item == TREE_30000BELLS || item == TREE_100BELLS || item == TREE_APPLE_NOFRUIT_0 ||
        item == TREE_ORANGE_NOFRUIT_0 || item == TREE_PEACH_NOFRUIT_0 ||
        item == TREE_PEAR_NOFRUIT_0 || item == TREE_CHERRY_NOFRUIT_0 ||
        item == TREE_APPLE_NOFRUIT_1 || item == TREE_ORANGE_NOFRUIT_1 ||
        item == TREE_PEACH_NOFRUIT_1 || item == TREE_PEAR_NOFRUIT_1 ||
        item == TREE_CHERRY_NOFRUIT_1 || item == TREE_APPLE_NOFRUIT_2 ||
        item == TREE_ORANGE_NOFRUIT_2 || item == TREE_PEACH_NOFRUIT_2 ||
        item == TREE_PEAR_NOFRUIT_2 || item == TREE_CHERRY_NOFRUIT_2 || item == 0x5E ||
        item == 0x5F || item == 0x60 || item == 0x61 || item == 0x69) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel22 */
s32 func_80AB34EC_jp(u16 item) {
    if (item == 7 || item == 0xC || item == 0xE) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel36 */
s32 func_80AB3520_jp(u16 item) {
    if (((item & 0xF000) >> 12) == 5) {
        if ((item >= 0x5810 && item < 0x5825) || (item >= 0x5000 && item < 0x50DB) || item == 0x5829 || item == 0x580C) {
            return TRUE;
        }
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancelLeft45 */
s32 func_80AB3584_jp(u16 item) {
    if (((item & 0xF000) >> 12) == 5) {
        if (item == 0x5800 || item == 0x5802) {
            return TRUE;
        }
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancelRight45 */
s32 func_80AB35C4_jp(u16 item) {
    if (((item & 0xF000) >> 12) == 5) {
        if (item == 0x5801 || item == 0x5803) {
            return TRUE;
        }
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel46 */
s32 func_80AB3604_jp(u16 item) {
    if (item == 0x5808 || item == 0x5804) {
        return TRUE;
    }
    return FALSE;
}

s32 func_80AB3630_jp(u16 item) {
    if (item == 0x5843) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel57 */
s32 func_80AB3654_jp(u16 item) {
    if (item == 0x5805) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_CheckCancel68 */
s32 func_80AB3678_jp(u16 item) {
    if (item == 0x5806 || item == 0x5807) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube mAGrw_SetCancelOn */
void func_80AB36A4_jp(u16* cancel, s32 baseX, s32 baseZ, s32 startX, s32 endX, s32 startZ, s32 endZ) {
    s32 z;
    s32 x;
    for (z = startZ; z <= endZ; z++) {
        for (x = startX; x <= endX; x++) {
            mAGrw_CancelOn(cancel, baseX + x, baseZ + z);
        }
    }
}

/* GameCube mAGrw_SetblockCancelUtInfo */
void func_80AB3774_jp(u16* cancel, u16* items, s32 baseX, s32 baseZ) {
    s32 proc;
    s32 z;
    s32 x;
    for (z = 0; z < UT_Z_NUM; z++) {
        for (x = 0; x < UT_X_NUM; x++) {
            for (proc = 0; proc < 10; proc++) {
                if (D_80AB52B4_jp[proc](*items) == TRUE) {
                    func_80AB36A4_jp(cancel, baseX + x, baseZ + z, D_80AB51D0_jp[proc][0], D_80AB51D0_jp[proc][1],
                                     D_80AB51D0_jp[proc][2], D_80AB51D0_jp[proc][3]);
                    break;
                }
            }
            items++;
        }
    }
}

/* GameCube mAGrw_SetCancelUtInfo. */
void func_80AB3884_jp(u16* cancel) {
    Foreground* fg = &SAVE_GET(foreground[0][0]);
    s32 x;
    s32 z;
    bzero(cancel, FG_BLOCK_X_NUM * FG_BLOCK_Z_NUM * UT_Z_NUM * sizeof(u16));
    for (z = 0; z < 96; z += UT_Z_NUM) {
        for (x = 0; x < 80; x += UT_X_NUM) {
            func_80AB3774_jp(cancel, fg->items[0], x, z);
            fg++;
        }
    }
}

void mAGrw_GetDepositAbleFlatNum(u8* candidates, u8* flat,
                      u16* items, mCoBG_unkStructUnion* col,
                      u16* cancel) {
    s32 z;
    s32 x;

    *candidates = 0;
    *flat = 0;

    if (items != NULL && col != NULL) {
        for (z = 0; z < 16; z++) {
            for (x = 0; x < 16; x++) {
                if (((*cancel >> x) & 1) != 1 &&
                    *items == 0 &&
                    func_80072880_jp(col->data.unitAttribute)) {
                    (*candidates)++;

                    if (col->data.center == col->data.top_left &&
                        col->data.center == col->data.bot_left &&
                        col->data.center == col->data.bot_right &&
                        col->data.center == col->data.top_right &&
                        func_800728B4_jp(col) != TRUE) {
                        (*flat)++;
                    }
                }

                items++;
                col++;
            }

            cancel++;
        }
    }
}

/* GameCube counterpart: mAGrw_SetShineGroundBlock (native writes the glowing tile directly) */
void func_80AB3A74_jp(u16* items,
                      mCoBG_unkStructUnion* col,
                      u8 flatNum, u16* cancel) {
    s32 selected = (s32)(fqrand() * flatNum);
    s32 z;
    s32 x;

    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++) {
            if (((*cancel >> x) & 1) != 1 &&
                *items == EMPTY_NO &&
                func_80072880_jp(col->data.unitAttribute)) {
                if (col->data.center == col->data.top_left &&
                    col->data.center == col->data.bot_left &&
                    col->data.center == col->data.bot_right &&
                    col->data.center == col->data.top_right &&
                    func_800728B4_jp(col) != TRUE) {
                    if (selected == 0) {
                        *items = 0x5C;
                        z = 16;
                        break;
                    } else {
                        selected--;
                    }
                }
            }

            items++;
            col++;
        }

        cancel++;
    }
}

/* GameCube counterpart: mAGrw_SetShineGround_com (native single flat-count family) */
void func_80AB3BF4_jp(u8* blockFlatCandidates,
                      u8* flatNum, u16* cancel) {
    s32 selectedBlock;
    Foreground* block;
    s32 i;

    if (*blockFlatCandidates > 0) {
        selectedBlock =
            (s32)(*blockFlatCandidates * fqrand());

        block = common_data.save.foreground[0];

        for (i = 0; i < 30; i++) {
            if (*flatNum > 0) {
                if (selectedBlock == 0) {
                    s32 bx = i % 5 + 1;
                    s32 bz = i / 5 + 1;

                    func_80AB3A74_jp(
                        block->items[0],
                        mFI_GetBkNum2ColTop(bx, bz),
                        *flatNum, cancel);

                    (*flatNum)--;

                    if (*flatNum <= 0) {
                        (*blockFlatCandidates)--;
                    }

                    break;
                } else {
                    selectedBlock--;
                }
            }

            flatNum++;
            block++;
            cancel += 16;
        }
    }
}

void func_80AB3D30_jp(u16* items, u16 item, u32* collision, u16* selected, u16* mask, u8 count) {
    func_800A3CF0_jp(items, item, collision, selected, mask, count);
}

/* GameCube counterpart: mAGrw_SetHaniwa */
void func_80AB3D64_jp(u8* blockCandidates,
                      u8* candidateNum,
                      u16* cancel) {
    u16 haniwas[3];
    u8* candidateStart = candidateNum;
    u16* cancelStart = cancel;
    s32 selectedBlock;
    s32 bz;
    s32 bx;
    s32 i;
    s32 block;

    func_800C2718_jp(haniwas, 3);

    for (i = 0; i < 3; i++) {
        candidateNum = candidateStart;
        cancel = cancelStart;

        if (*blockCandidates <= 0) {
            break;
        }

        selectedBlock =
            (s32)(*blockCandidates * fqrand());

        for (block = 0; block < 30; block++) {
            if (*candidateNum > 0) {
                if (selectedBlock <= 0) {
                    bx = block % 5;
                    bz = block / 5;

                    func_80AB3D30_jp(
                        common_data.save.foreground[bz][bx]
                            .items[0],
                        haniwas[i],
                        (u32*)mFI_GetBkNum2ColTop(
                            bx + 1, bz + 1),
                        common_data.save.deposit[block],
                        cancel,
                        *candidateNum);

                    if (*blockCandidates > 1) {
                        (*blockCandidates)--;
                        *candidateNum = 0;
                    }

                    break;
                } else {
                    selectedBlock--;
                }
            }

            candidateNum++;
            cancel += 16;
        }
    }
}

/* GameCube counterpart: mAGrw_SetDigItem (native single glowing tile) */
void func_80AB3F20_jp(s32* depositHaniwa,
                      u16* cancel) {
    Foreground* block = common_data.save.foreground[0];
    u8 blockCandidates = 0;
    u8 blockFlatCandidates = 0;
    u8* candidateNum = B_80AB5360_jp;
    u8* flatNum = B_80AB5380_jp;
    u16* cancelStart = cancel;
    s32 bz;
    s32 bx;

    bzero(B_80AB5360_jp, 30);
    bzero(B_80AB5380_jp, 30);

    for (bz = 0; bz < 6; bz++) {
        for (bx = 0; bx < 5; bx++) {
            if (mFI_CheckBlockKind_OR(
                    bx + 1, bz + 1, 0x18025) == FALSE) {
                mAGrw_GetDepositAbleFlatNum(
                    candidateNum, flatNum,
                    block->items[0],
                    mFI_GetBkNum2ColTop(bx + 1, bz + 1),
                    cancel);

                if (*candidateNum > 0) {
                    blockCandidates++;
                }

                if (*flatNum > 0) {
                    blockFlatCandidates++;
                }
            }

            candidateNum++;
            flatNum++;
            block++;
            cancel += 16;
        }
    }

    func_80AB3BF4_jp(&blockFlatCandidates,
                     B_80AB5380_jp, cancelStart);

    if (*depositHaniwa == TRUE) {
        func_80AB3D64_jp(&blockCandidates,
                         B_80AB5360_jp, cancelStart);
        *depositHaniwa = FALSE;
    }
}

void func_80AB40A8_jp(u16* items, s32 count) {
    for (; count != 0; count--, items++) {
        func_80AB1334_jp(items, NULL);
    }
}

/* GameCube counterpart: mAGrw_SpoilAllPossession */
void func_80AB40F0_jp(s32 spoilKabu) {
    PrivateInfo* priv;
    Haniwa_Item_c* haniwaItem;
    s32 i;
    s32 j;

    /* Native room item storage is still represented by unk_038; see m_field_make.c. */
    if (spoilKabu == TRUE) {
        priv = common_data.save.saveFilePrivateInfo;

        for (i = 0; i < 4; i++) {
            func_80AB40A8_jp(
                priv->inventory.pockets, 15);
            priv++;
        }

        if (common_data.playerNumber == 4) {
            func_80AB40A8_jp(
                common_data.privateInfo->inventory.pockets,
                15);
        }

        for (i = 0; i < 4; i++) {
            func_80AB40A8_jp(
                (u16*)&common_data.save.homes[i]
                    .unk_038[0],
                256);

            func_80AB40A8_jp(
                (u16*)&common_data.save.homes[i]
                    .unk_038[0x200],
                256);

            haniwaItem =
                common_data.save.homes[i].haniwa.items;

            for (j = 0; j < 4; j++) {
                func_80AB1334_jp(
                    &haniwaItem->item, NULL);
                haniwaItem++;
            }
        }
    }
}

s32 mAGrw_CheckClearDumpDay(lbRTC_time_c* growTime,
                     lbRTC_time_c* nowTime) {
    lbRTC_time_c temp;
    s32 deltaDays;
    s32 addDays;
    s32 result = FALSE;
    s32 i;

    if (lbRTC_IsOverTime(growTime, nowTime) == 1) {
        deltaDays = lbRTC_GetIntervalDays(growTime, nowTime);
    } else {
        deltaDays = lbRTC_GetIntervalDays(nowTime, growTime);
    }

    if (deltaDays >= 7) {
        result = TRUE;
    } else {
        for (i = 0; i < 2; i++) {
            addDays = 0;
            lbRTC_TimeCopy(&temp, growTime);

            if (temp.weekday > D_80AB52DC_jp[i]) {
                addDays = D_80AB52DC_jp[i] - temp.weekday + 7;
            } else if (temp.weekday < D_80AB52DC_jp[i]) {
                addDays = D_80AB52DC_jp[i] - temp.weekday;
            }

            lbRTC_Add_DD(&temp, addDays);

            if (lbRTC_IsOverTime(&temp, nowTime) == 1) {
                result = TRUE;
                break;
            }
        }
    }

    return result;
}

void mAGrw_SearchDump(DumpGrowInfo* dump) {
    if (mFI_BlockKind2BkNum(&dump->blockX, &dump->blockZ,
                            0x10000)) {
        u16* items;

        items = mFI_BkNumtoUtFGTop(dump->blockX, dump->blockZ);
        dump->blockData = items;

        if (items != NULL) {
            s32 i;

            for (i = 0; i < 256; i++) {
                if (*items == 0x583A) {
                    dump->utX = i & 15;
                    dump->utZ = i >> 4;
                    break;
                }

                items++;
            }
        }
    } else {
        dump->blockX = -1;
        dump->blockZ = -1;
        dump->blockData = NULL;
    }
}

void mAGrw_ClearDumpArea(DumpGrowInfo* dump) {
    u16* deposit = mFI_GetDepositP(dump->blockX, dump->blockZ);
    u16* items = dump->blockData + dump->utX +
                 dump->utZ * 16 - 68;
    s32 x;
    s32 z;
    s32 startX = dump->utX - 4;
    s32 startZ = dump->utZ - 4;

    for (z = 0; z < 4; z++) {
        for (x = 0; x < 4; x++) {
            if (items != NULL) {
                mSN_ClearSnowman(items);
                *items = 0;

                if (deposit != NULL) {
                    mFI_BlockDepositOFF(deposit,
                                        startX + x, startZ + z);
                }
            }

            items++;
        }

        items += 12;
    }
}

/* GameCube mAGrw_ClearDump */
void func_80AB44A0_jp(DumpGrowInfo* dump, lbRTC_time_c* growTime, lbRTC_time_c* nowTime) {
    if (func_80AB41FC_jp(growTime, nowTime) == TRUE && dump->blockData != NULL) {
        func_80AB43CC_jp(dump);
    }
}

/* GameCube mAGrw_GetSetItemDump */
u16 func_80AB44EC_jp(void) {
    u16 item = 0;
    s32 category = D_80AB52E4_jp[(s32)(fqrand() * 10.0f)];
    if (category == 5) {
        mSP_RandomUmbSelect(&item, 1);
    } else {
        mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0, category, 8);
    }
    return item;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB457C_jp.s")

void mAGrw_SetItemDump(DumpGrowInfo* dump) {
    s32 count = 0;
    s32 x;
    s32 z;
    u16* items;
    u16* start;

    if (dump->blockData != NULL) {
        items = dump->blockData + dump->utX +
                dump->utZ * 16 - 68;
        start = items;

        for (z = 0; z < 4; z++) {
            for (x = 0; x < 4; x++) {
                if (*items != 0) {
                    count++;
                }

                items++;
            }

            items += 12;
        }

        if (count < 8) {
            for (z = 0; z < 2; z++) {
                func_80AB457C_jp(start);
            }
        }
    }
}

s32 mAGrw_GetGrassMax(lbRTC_time_c* now, lbRTC_time_c* grow) {
    s32 days;
    if (lbRTC_IsOverTime(grow, now) == 1) {
        days = lbRTC_GetIntervalDays(grow, now);
    } else {
        days = lbRTC_GetIntervalDays(now, grow);
    }
    days++;
    if (days > 1 && now->hour < 6) {
        days--;
    }
    return days * 5;
}

u8 mAGrw_GetChangeAbleGrass(u16* items, mCoBG_unkStructUnion* col,
                     u16* cancel, s32 bx, s32 bz) {

    u8 count = 0;
    s32 z;
    s32 x;

    xyz_t pos = D_80AB530C_jp;
    xyz_t origin = D_80AB5318_jp;

    mFI_BkNum2WposXZ(&origin.x, &origin.z, bx, bz);

    origin.x += 20.0f;
    origin.z += 20.0f;
    pos = origin;

    for (z = 0; z < 16; z++) {
        pos.x = origin.x;

        for (x = 0; x < 16; x++) {
            if (((*cancel >> x) & 1) != 1 &&
                *items == 0 &&
                mCoBG_Attribute2CheckPlant(
                    col->data.unitAttribute, &pos) == 4) {
                count++;
            }

            items++;
            col++;
            pos.x += 40.0f;
        }

        cancel++;
        pos.z += 40.0f;
    }

    return count;
}

void mAGrw_PutGrassBlock(u16* items, u16 grass,
                      mCoBG_unkStructUnion* col,
                      u8* count, u16* cancel,
                      s32 bx, s32 bz) {

    s32 selected;
    s32 z;
    s32 x;

    xyz_t pos = D_80AB5324_jp;
    xyz_t origin = D_80AB5330_jp;

    mFI_BkNum2WposXZ(&origin.x, &origin.z, bx, bz);

    origin.x += 20.0f;
    origin.z += 20.0f;
    pos = origin;

    selected = (s32)(*count * fqrand());

    for (z = 0; z < 16; z++) {
        pos.x = origin.x;

        for (x = 0; x < 16; x++) {
            if (((*cancel >> x) & 1) != 1 &&
                *items == 0 &&
                mCoBG_Attribute2CheckPlant(
                    col->data.unitAttribute, &pos) == 4) {
                if (selected <= 0) {
                    *items = grass;
                    (*count)--;
                    return;
                } else {
                    selected--;
                }
            }

            items++;
            col++;
            pos.x += 40.0f;
        }

        cancel++;
        pos.z += 40.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl/func_80AB4B90_jp.s")

void mAGrw_ClearGrass(void) {
    Foreground* block = common_data.save.foreground[0];
    u16* items;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        items = block->items[0];

        for (j = 0; j < 256; j++) {
            if (*items >= 8 && *items < 11) {
                *items = 0;
            }

            items++;
        }

        block++;
    }
}

void mAGrw_AllMeltSnowman(void) {
    Foreground* block = common_data.save.foreground[0];
    u16* items;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        items = block->items[0];

        for (j = 0; j < 256; j++) {
            mSN_ClearSnowman(items);
            items++;
        }

        block++;
    }
}

extern void func_80AB2FD8_jp(lbRTC_time_c*, lbRTC_time_c*, s32, s32, u8*, s32*, s32);
extern void func_800A4254_jp(u8, s32, u16*, s32);
extern void func_80AB4B90_jp(lbRTC_time_c*, lbRTC_time_c*, u16*);
extern u16 B_80AB53A0_jp[0x1E0];

void mAGrw_RenewalFgItem_ovl(lbRTC_time_c* now, s32* depositHaniwa) {
    lbRTC_time_c* lastGrowTime = &common_data.save.allGrowRenewTime;
    lbRTC_time_c growTime;
    DumpGrowInfo dump;
    s32 flowerTime;
    s32 spoilKabu;
    s32 procType;
    u8 fossilRecord;
    s32 fossilNum;
    s32 equal;
    s32 over;

    fossilRecord = 0;
    fossilNum = 0;

    if (common_data.save.sceneNo == SCENE_FG) {
        flowerTime = func_80AB09EC_jp(now);
        if (flowerTime == TRUE) {
            mAGrw_ClearGrass();
        } else {
            mAGrw_AllMeltSnowman();
        }
        if ((u16)common_data.unk_10A82 != TRUE) {
            equal = lbRTC_IsEqualTime(&mTM_rtcTime_clear_code, lastGrowTime, lbRTC_CHECK_ALL);
            over = lbRTC_IsOverTime(lastGrowTime, now);
            if (equal == TRUE || over == lbRTC_LESS) {
                if (equal == TRUE) {
                    procType = 0;
                    *depositHaniwa = TRUE;
                } else {
                    procType = 2;
                }
                lbRTC_TimeCopy(&growTime, &mTM_rtcTime_clear_code);
                mAGrw_SearchDump(&dump);
                func_80AB2FD8_jp(now, &growTime, flowerTime, FALSE, &fossilRecord, &fossilNum, procType);
                func_80AB3884_jp(B_80AB53A0_jp);
                func_800A4254_jp(fossilRecord, fossilNum, B_80AB53A0_jp, procType);
                func_80AB3F20_jp(depositHaniwa, B_80AB53A0_jp);
                func_80AB2D6C_jp(lastGrowTime);
                lbRTC_TimeCopy(lastGrowTime, now);
            } else {
                lbRTC_TimeCopy(&growTime, lastGrowTime);
                growTime.min = 0;
                growTime.sec = 0;
                if (growTime.hour >= 6) {
                    lbRTC_Add_DD(&growTime, 1);
                    growTime.weekday++;
                    if (growTime.weekday >= 7) {
                        growTime.weekday = 0;
                    }
                }
                growTime.hour = 6;
                if (lbRTC_IsOverTime(&growTime, now) == lbRTC_OVER) {
                    spoilKabu = func_80AB0970_jp(&growTime, now);
                    mAGrw_SearchDump(&dump);
                    func_80AB2FD8_jp(now, &growTime, flowerTime, spoilKabu, &fossilRecord, &fossilNum, 1);
                    func_80AB3884_jp(B_80AB53A0_jp);
                    func_800A4254_jp(fossilRecord, fossilNum, B_80AB53A0_jp, 1);
                    func_80AB3F20_jp(depositHaniwa, B_80AB53A0_jp);
                    func_80AB40F0_jp(spoilKabu);
                    func_80AB44A0_jp(&dump, &growTime, now);
                    if (flowerTime != TRUE) {
                        func_80AB4B90_jp(now, &growTime, B_80AB53A0_jp);
                    }
                    func_80AB2D6C_jp(lastGrowTime);
                    mPB_force_set_keep_item();
                    mAGrw_SetItemDump(&dump);
                    lbRTC_TimeCopy(lastGrowTime, now);
                }
            }
        }
    }
}
