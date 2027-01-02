#include "global.h"
#include "m_common_data.h"
#include "m_field_make.h"
#include "m_random_field.h"
#include "m_scene_table.h"
#include "m_house.h"
#include "game.h"
#include "m_std_dma.h"
#include "m_lib.h"
#include "m_malloc.h"
#include "sys_math.h"

/* Established GameCube names for equivalent native functions. */
#define mFM_SortBGData func_80084ED0_jp
#define mFM_SortFGData func_80084FAC_jp
#define mFM_BgUtDataSet func_800850E4_jp
#define mFM_FgUtDataSet func_80085178_jp
#define mFM_SetFgUtPtoSaveData func_800851C8_jp
#define mFM_SetFgUtPtoHomeInfo func_800853CC_jp
#define mFM_ChangeFGName func_80085490_jp
#define mFM_ChangeBGName func_8008557C_jp
#define mFM_SetSoundSource func_800855D0_jp
#define mFM_SetBG func_80085918_jp
#define mFM_SetFG func_800859F4_jp
#define mFM_KeepPolicePos func_80085D44_jp
#define mFM_GetPolicePos func_80085D64_jp
#define mFM_SetCombiTable func_80085FF0_jp
#define mFM_PoorTreeBlock func_80086DE0_jp
#define mFM_SetFruit_title_demo func_80086FA8_jp
#define mFM_AddIdx func_8008775C_jp
#define mFM_GetNextReseve func_80087788_jp
#define mFM_RenewalReserveBlock func_800877CC_jp

typedef struct FieldMakeBGSoundSourceData {
    s16 kind;
    u8 utX;
    u8 utZ;
} FieldMakeBGSoundSourceData;

typedef struct FieldMakeBGData {
    u16 id;
    Gfx* opaqueGfx;
    Gfx* translucentGfx;
    void* animation;
    u8 animationCount;
    RomOffset romStart;
    RomOffset romEnd;
    mCoBG_unkStructUnion collision[UT_Z_NUM][UT_X_NUM];
    FieldMakeBGSoundSourceData soundSource[mFM_SOUND_SOURCE_NUM];
} FieldMakeBGData;

typedef struct FieldMakePolicePos {
    s32 blockX;
    s32 blockZ;
    s32 unitX;
    s32 unitZ;
} FieldMakePolicePos;

typedef char FieldBGDataSizeCheck[(sizeof(FieldMakeBGData) == 0x434) ? 1 : -1];
typedef char FieldFGDataSizeCheck[(sizeof(FieldMakeFGData) == 0x206) ? 1 : -1];
typedef char FieldBGCollisionOffsetCheck[(offsetof(FieldMakeBGData, collision) == 0x1C) ? 1 : -1];
typedef char FieldBGSourceOffsetCheck[(offsetof(FieldMakeBGData, soundSource) == 0x41C) ? 1 : -1];
typedef char FieldBlockSizeCheck[(sizeof(FieldMakeBlockInfo) == 0x614) ? 1 : -1];

extern s32 D_80106200_jp;
extern s32 D_80106204_jp;
extern u16 D_80106208_jp[UT_TOTAL_NUM];
extern u16 D_80106408_jp[];
extern FieldMakePolicePos D_80106478_jp;

u16 func_800C2070_jp(void);
u16 func_800C1F90_jp(void);
void func_80074090_jp(mCoBG_unkStructUnion*);
void func_8008A74C_jp(u16, s32, s32, s32, s32);
void* func_80085CC0_jp(size_t, RomOffset, size_t, Game*);
void mFM_BgUtDataSet(mCoBG_unkStructUnion*, u8*, mCoBG_unkStructUnion*);
void mFM_FgUtDataSet(u16*, u16*);
void mFM_ChangeFGName(u16*, u16, u16, s32);
void mFM_ChangeBGName(u16*, u16, u16);
void mFM_SetSoundSource(FieldMakeBGSoundSource*, FieldMakeBGSoundSourceData*, s32, s32, s32);
void mFM_SetBG(FieldMakeBGInfo*, FieldMakeBGData*, u16, u8, u16, s32, s32);
void mFM_SetFG(FieldMakeFGInfo*, FieldMakeFGData*, u16);
void mFM_PoorTreeBlock(FieldMakeBGInfo*, s32);
s32 mFM_AddIdx(s32*, s32, s32);
u16 mFM_GetNextReseve(s32, s32, s32, u32, s32);
void mFM_RenewalReserveBlock(u16*, s32*, s32*, s32*, u32);


/* mFM_SortBGData */
void mFM_SortBGData(FieldMakeBGData** sorted, FieldMakeBGData* data, s32 count) {
    s32 i;
    FieldMakeBGData** entry = sorted;
    for (i = 0; i < 234; i++) {
        entry[0] = NULL;
        entry++;
    }
    for (i = 0; i < count; i++) {
        if (data->id <= 234) {
            sorted[data->id] = data;
        }
        data++;
    }
}

/* mFM_SortFGData */
void mFM_SortFGData(FieldMakeFGData** sorted, FieldMakeFGData* data, s32 count, s32 listSize, s32 nameStart) {
    s32 i;
    FieldMakeFGData** entry = sorted;
    for (i = 0; i < count; i++, entry++) {
        *entry = NULL;
    }
    for (i = 0; i < listSize; i++, data++) {
        s32 index = data->id - nameStart;
        if (index < 0) {
            index = 0;
        }
        sorted[index] = data;
    }
}

/* mFM_BgUtDataSet */
void mFM_BgUtDataSet(mCoBG_unkStructUnion* collision, u8* keep, mCoBG_unkStructUnion* data) {
    s32 x;
    s32 z;
    for (z = 0; z < UT_Z_NUM; z++) {
        for (x = 0; x < UT_X_NUM; x++) {
            collision->raw = data->raw;
            *keep = data->data.center;
            collision++;
            data++;
            keep++;
        }
    }
}

/* mFM_FgUtDataSet */
void mFM_FgUtDataSet(u16* dest, u16* data) {
    s32 x;
    s32 z;
    for (z = 0; z < UT_Z_NUM; z++) {
        for (x = 0; x < UT_X_NUM; x++, dest++, data++) {
            *dest = *data;
        }
    }
}

/* mFM_SetFgUtPtoSaveData */
void mFM_SetFgUtPtoSaveData(FieldMakeBlockInfo* block, u8 bxMax, u8 bzMax) {
    s32 x;
    s32 z;
    for (z = 0; z < bzMax; z++) {
        for (x = 0; x < bxMax; x++, block++) {
            if (z > 0 && z < bzMax - 1 && x > 0 && x < bxMax - 1) {
                block->fgInfo.itemsPtr = SAVE_GET(foreground[z - 1][x - 1].items[0]);
            } else {
                block->fgInfo.itemsPtr = D_80106208_jp;
            }
        }
    }
}

/* mFM_SetFgUtPtoHomeInfo */
void mFM_SetFgUtPtoHomeInfo(FieldMakeBlockInfo* block, u8 bxMax, u8 bzMax, u16 houseNo) {
    s32 x;
    s32 z;
    for (z = 0; z < bzMax; z++) {
        for (x = 0; x < bxMax; x++, block++) {
            block->fgInfo.itemsPtr = (u16*)SAVE_GET(homes[houseNo].unk_038);
        }
    }
}

/* mFM_ChangeFGName */
void mFM_ChangeFGName(u16* dest, u16 fgName, u16 fieldName, s32 block) {
    u16 ownerName = common_data.houseOwnerName;
    if (fieldName == 0x4000 && (ownerName & 0xF000) >> 12 == 0xE) {
        s32 idx = mNpc_SearchAnimalinfo(SAVE_GET(animals), ownerName, ANIMAL_NUM_MAX);
        *dest = common_data.npclist[idx].houseData.mainLayerId;
    } else if (mFI_CheckShopFieldName(fieldName)) {
        *dest = func_800C2070_jp();
    } else if (SAVE_GET(sceneNo) == SCENE_FIELD_TOOL || SAVE_GET(sceneNo) == SCENE_TITLE_DEMO) {
        *dest = D_80106408_jp[block];
    } else {
        *dest = fgName;
    }
}

/* mFM_ChangeBGName */
void mFM_ChangeBGName(u16* dest, u16 bgName, u16 fieldName) {
    if (mFI_CheckShopFieldName(fieldName)) {
        *dest = func_800C1F90_jp();
    } else {
        *dest = bgName;
    }
}

/* mFM_SetSoundSource: native acre-relative world position conversion. */
void mFM_SetSoundSource(FieldMakeBGSoundSource* dest, FieldMakeBGSoundSourceData* data, s32 count, s32 bx, s32 bz) {
    for (; count != 0; count--) {
        dest->kind = data->kind;
        dest->pos.x = (u32)data->utX * 40.0f;
        dest->pos.x += bx * 640.0f + 20.0f;
        dest->pos.y = 0.0f;
        dest->pos.z = (u32)data->utZ * 40.0f;
        dest->pos.z += bz * 640.0f + 20.0f;
        data++;
        dest++;
    }
}

/* mFM_SetBG */
void mFM_SetBG(FieldMakeBGInfo* info, FieldMakeBGData* data, u16 height, u8 type, u16 name, s32 bx, s32 bz) {
    info->bgId.height = height;
    info->bgId.combinationType = name;
    info->unk_004 = data->opaqueGfx;
    info->unk_008 = data->translucentGfx;
    info->unk_00C = data->animation;
    info->animationCount = data->animationCount;
    info->romStartAddr = data->romStart;
    info->romSize = data->romEnd - data->romStart;
    info->blockType = type;
    info->blockKind = mRF_Type2BlockInfo(type);
    mFM_SetSoundSource(info->soundSource, data->soundSource, mFM_SOUND_SOURCE_NUM, bx, bz);
    mFM_BgUtDataSet(info->collision[0], info->keepHeight[0], data->collision[0]);
}

/* mFM_SetFG */
void mFM_SetFG(FieldMakeFGInfo* info, FieldMakeFGData* data, u16 name) {
    s32 scene;
    s32 i;
    info->fgId = name;
    info->moveActorBitData = 0;
    scene = SAVE_GET(sceneNo);
    if (scene != SCENE_FG && scene != SCENE_MY_ROOM_S && scene != SCENE_MY_ROOM_M && scene != SCENE_MY_ROOM_L) {
        mFM_FgUtDataSet(info->itemsPtr, data->items[0]);
    }
    for (i = 0; i < mFM_HANIWA_STEP_NUM; i++) {
        info->haniwaStep[i] = data->haniwaStep[i];
    }
}

/* GameCube mFM_SetFG2; original N64 field layout and behavior. */
void func_80085A84_jp(u16* items,
                FieldMakeFGData** data,
                u16 fieldName,
                s32 nameStart) {
    u16 ownerName = common_data.houseOwnerName;

    if (items != NULL &&
        fieldName == 0x4000 &&
        (ownerName & 0xF000) >> 12 == 0xE) {
        s32 animalIdx = mNpc_SearchAnimalinfo(
            SAVE_GET(animals), ownerName, ANIMAL_NUM_MAX);
        s32 secondaryIdx = common_data.npclist[animalIdx].houseData.secondaryLayerId;
        secondaryIdx -= nameStart;

        if (secondaryIdx < 0) {
            secondaryIdx = 0;
        }

        if (data[secondaryIdx] != NULL) {
            mFM_FgUtDataSet(
                items, data[secondaryIdx]->items[0]);
        }
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_80085B40_jp.s")

/* Allocate and load a native field data resource. */
void* func_80085CC0_jp(size_t size, RomOffset vrom, size_t length, Game* game) {
    void* data;
    if (game != NULL) {
        data = gamealloc_malloc(&game->alloc, size);
    } else {
        data = zelda_malloc(size);
    }
    if (data == NULL) {
        return NULL;
    }
    bzero(data, size);
    DmaMgr_RequestSyncDebug(data, vrom, length, "../m_field_make.c", 0x746);
    return data;
}

/* mFM_KeepPolicePos */
void mFM_KeepPolicePos(s32 bx, s32 bz, s32 utX, s32 utZ) {
    D_80106478_jp.blockX = bx;
    D_80106478_jp.blockZ = bz;
    D_80106478_jp.unitX = utX;
    D_80106478_jp.unitZ = utZ;
}

/* mFM_GetPolicePos */
void mFM_GetPolicePos(s32* bx, s32* bz, s32* utX, s32* utZ) {
    *bx = D_80106478_jp.blockX;
    *bz = D_80106478_jp.blockZ;
    *utX = D_80106478_jp.unitX;
    *utZ = D_80106478_jp.unitZ;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_80085D94_jp.s")

/* mFM_SetCombiTable */
void mFM_SetCombiTable(FieldMakeCombination* dest, FieldMakeCombination* src, u8 bxMax, u8 bzMax) {
    u8 x;
    u8 z;
    for (z = 0; z < bzMax; z++) {
        for (x = 0; x < bxMax; x++) {
            dest[0].combinationType = src[0].combinationType;
            dest[0].height = src[0].height;
            dest++;
            src++;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_8008609C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_800862DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_8008640C_jp.s")

/* GameCube mFM_SetFgDepositP; original N64 field layout and behavior. */
void func_800865D0_jp(FieldMakeBlockInfo* blockInfo,
                       u16 fieldId, s32 bxMax, s32 bzMax) {
    s32 totalBlock;
    s32 scene;
    s32 bz;
    s32 bx;
    s32 fgBlocks;

    scene = SAVE_GET(sceneNo);
    totalBlock = bxMax * bzMax;

    for (bz = 0; bz < totalBlock; bz++) {
        blockInfo[bz].fgInfo.depositFlags = NULL;
    }

    if ((fieldId & 0xF000) == 0) {
        fgBlocks = 0;

        if (scene == SCENE_FG) {
            for (bz = 0; bz < bzMax; bz++) {
                for (bx = 0; bx < bxMax; bx++) {
                    if (bx > 0 && bx < bxMax - 1 &&
                        bz > 0 && bz < bzMax - 1) {
                        blockInfo->fgInfo.depositFlags =
                            SAVE_GET(deposit[fgBlocks++]);
                    }

                    blockInfo++;
                }
            }
        } else {
            for (bz = 0; bz < bzMax; bz++) {
                for (bx = 0; bx < bxMax; bx++) {
                    if (fgBlocks >= FG_BLOCK_X_NUM * FG_BLOCK_Z_NUM) {
                        break;
                    }

                    blockInfo->fgInfo.depositFlags =
                        SAVE_GET(deposit[fgBlocks]);
                    blockInfo++;
                    fgBlocks++;
                }
            }
        }
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_800867F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_80086BD0_jp.s")

/* GameCube mFM_LoadBGCommonTex; native unconditional seasonal transfer. */
typedef struct NativeFieldTexture {
    void* data;
    size_t size;
} NativeFieldTexture;
extern NativeFieldTexture D_80106560_jp[];
extern RomOffset* D_80106794_jp[];
extern void func_80086BD0_jp(void);
void func_80086CA4_jp(void) {
    u32 season = common_data.time.season;
    RomOffset* rom = D_80106794_jp[season];
    s32 i;
    for (i = 0; i < 27; i++) {
        DmaMgr_RequestSyncDebug(D_80106560_jp[i].data, rom[i], D_80106560_jp[i].size,
                                "../m_field_make.c", 0xC1F);
    }
    func_80086BD0_jp();
}

/* set_field_type */
void func_80086D44_jp(void) {
    s32 field = mFI_GetFieldId();
    s32 home;
    s32 result;
    if (mLd_PlayerManKindCheck() == FALSE) {
        home = mHS_get_arrange_idx(common_data.playerNumber) + 0x6000;
    } else {
        home = 0xFFFF;
    }
    if (field == 0) {
        result = 0;
    } else if (field == home && mEv_CheckFirstIntro() == FALSE) {
        result = 1;
    } else if (field == 0x4000) {
        result = 2;
    } else {
        result = 3;
    }
    common_data.unk_10001 = result;
}

/* mFM_PoorTreeBlock */
void mFM_PoorTreeBlock(FieldMakeBGInfo* info, s32 ut) {
    for (; ut < UT_TOTAL_NUM; ut += UT_X_NUM) {
        func_80074090_jp(ut + info->collision[0]);
    }
}

extern FieldMakeInfo* g_fdinfo;

void func_80086E30_jp(void) {
    FieldMakeBlockInfo* block = g_fdinfo->blockInfo;
    s32 bxMax;
    s32 bzMax;
    s32 blockTotal;
    s32 i;

    bxMax = g_fdinfo->blockXMax;
    bzMax = g_fdinfo->blockZMax;
    blockTotal = (bzMax - 1) * bxMax;

    if ((g_fdinfo->fieldId & 0xF000) == 0 &&
        common_data.save.sceneNo == SCENE_FG) {
        for (i = bxMax; i < blockTotal; i += bxMax) {
            mFM_PoorTreeBlock(&block[i + 1].bgInfo, 0);
            mFM_PoorTreeBlock(&block[i + bxMax - 2].bgInfo,
                              UT_X_NUM - 1);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_80086F08_jp.s")

/* mFM_SetFruit_title_demo */
void mFM_SetFruit_title_demo(s32 scene) {
    if (scene == SCENE_FIELD_TOOL || scene == SCENE_TITLE_DEMO) {
        func_8008A74C_jp(0x80C, 5, 5, 14, 8);
    }
}

void mFM_SetFieldInitData(s32 count, s32 size) {
    D_80106200_jp = count;
    D_80106204_jp = size;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/func_80087004_jp.s")

extern FieldMakeInfo* g_fdinfo;
extern void func_80088D30_jp(void);

typedef char FieldDisplayListsOffsetCheck[(offsetof(FieldMakeInfo, bgDisplayLists) == 0x38) ? 1 : -1];

/* GameCube counterpart: mFM_Field_dt; native allocation layout differs. */
void func_80087280_jp(void) {
    FieldMakeInfo* fieldInfo = g_fdinfo;
    FieldMakeBlockInfo* blockInfo;
    s32 max;
    s32 i;

    common_data.lastFieldId = fieldInfo->fieldId;

    if (fieldInfo->fieldId == 0) {
        /* No per-block allocation in the outdoor field. */
    } else if ((fieldInfo->fieldId & 0xF000) == 0x6000) {
        /* Player rooms use their resident item data. */
    } else if ((fieldInfo->fieldId & 0xF000) == 0x4000) {
        zelda_free(fieldInfo->roomItems);
    } else {
        blockInfo = fieldInfo->blockInfo;
        max = fieldInfo->blockXMax * fieldInfo->blockZMax;
        for (i = max; i != 0; i--) {
            zelda_free(blockInfo->fgInfo.itemsPtr);
            blockInfo++;
        }
    }

    zelda_free(fieldInfo->blockInfo);
    for (i = 0; i < 4; i++) {
        zelda_free(fieldInfo->bgDisplayLists[i]);
    }
    zelda_free(fieldInfo);
    g_fdinfo = NULL;
    func_80088D30_jp();
}

/* GameCube counterpart: mFM_SetBlockKind. */
void func_80087380_jp(u8* types, u32* kinds, FieldMakeCombination* combinations,
                        FieldMakeComboInfo* info, s32 count) {
    for (; count != 0; types++, kinds++, combinations++) {
        u16 index = combinations->combinationType;
        FieldMakeComboInfo* entry = info;
        u32 kind;

        entry += index;

        *types = entry->blockType;
        kind = mRF_Type2BlockInfo(entry->blockType);
        count--;
        *kinds = kind;
    }
}

extern u8 D_11E2000[];
extern u8 D_11E2690[];

void mFM_SetBlockKindLoadCombi(Game* game) {
    GameAlloc* alloc = NULL;
    FieldMakeComboInfo* info;

    if (game != NULL) {
        alloc = &game->alloc;
    }
    info =
        func_80085CC0_jp(ALIGN8((uintptr_t)D_11E2690 - (uintptr_t)D_11E2000), (RomOffset)D_11E2000,
                         ALIGN8((uintptr_t)D_11E2690 - (uintptr_t)D_11E2000), game);

    func_80087380_jp(g_block_type_p,
                     g_block_kind_p,
                     common_data.save.combinationTable[0],
                     info,
                     BLOCK_TOTAL_NUM);

    if (game != NULL) {
        gamealloc_free(alloc, info);
    } else {
        zelda_free(info);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/mFM_InitFgCombiSaveData.s")

/* Original no-op hook; no arguments consumed by the native body. */
void func_80087754_jp(void) {
}

/* mFM_AddIdx */
s32 mFM_AddIdx(s32* idx, s32 min, s32 max) {
    s32 result = FALSE;
    (*idx)++;
    if (*idx >= max) {
        *idx = min;
        result = TRUE;
    }
    return result;
}

/* mFM_GetNextReseve */
u16 mFM_GetNextReseve(s32 set, s32 setIdx, s32 riverIdx, u32 kind, s32 force) {
    s32 group = set;
    s32 idx = setIdx;
    u16 reserve = 0x5810;
    if (force == FALSE && (kind & mRF_BLOCKKIND_RIVER) == mRF_BLOCKKIND_RIVER) {
        group = 0;
        idx = riverIdx;
    }
    reserve += (u16)(group * 3 + idx);
    return reserve;
}

/* mFM_RenewalReserveBlock */
void mFM_RenewalReserveBlock(u16* items, s32* set, s32* setIdx, s32* riverIdx, u32 kind) {
    s32 force = FALSE;
    s32 i;
    for (i = 0; i < UT_TOTAL_NUM; i++, items++) {
        if (*items == 0x5810) {
            *items = mFM_GetNextReseve(*set, *setIdx, *riverIdx, kind, force);
            if (force == FALSE && (kind & mRF_BLOCKKIND_RIVER) == mRF_BLOCKKIND_RIVER) {
                mFM_AddIdx(riverIdx, 0, 3);
                force = TRUE;
            } else if (mFM_AddIdx(set, 1, 7) == TRUE) {
                mFM_AddIdx(setIdx, 0, 3);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/mFM_RenewalReserve.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_make/mFM_GetReseveName.s")
