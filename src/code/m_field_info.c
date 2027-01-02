#include "global.h"
#include "m_field_info.h"
#include "m_field_loaded_block.h"
#include "m_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"
extern s32 func_80072990_jp(xyz_t wpos);
extern s32 func_80072B24_jp(xyz_t wpos);
extern s32 (*D_80106984_jp[6])(u16*, xyz_t);
#include "m_random_field.h"
#include "m_collision_bg.h"
#include "libc64/qrand.h"
#include "m_common_data.h"
#include "m_name_table.h"
#include "m_police_box.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"

#include "m_field_item_table.h"

#define mFI_UtNumtoFGSet_common func_8008A81C_jp
#define mFI_BlockUtNumtoFGSet func_8008A74C_jp
/* Shared source names; preserve the original N64 linker symbols. */
#define mFI_InitItemTable func_8008AC74_jp
#define mFI_GetOldItemTableIdx func_8008ACBC_jp
#define mFI_GetItemTable func_8008B1A0_jp
#define mFI_GetItemTable_NoReset func_8008AE70_jp
#define mFI_SetBlockTable func_8008ADCC_jp
#define mFI_MakeOldItemTableIdxTable func_8008ACD8_jp
#define mFI_SetOldItemTableIdx func_8008ACA0_jp
#define mFI_UtNum2BaseHeight func_8008907C_jp
#define mFI_BkNum2BaseHeight func_80089114_jp
#define mFI_GetItemNumInBlock func_8008B774_jp
#define mFI_InitRegisterBgInfo func_80088D30_jp
#define mFI_GetFreeRegisterBgInfo func_80088D9C_jp
#define mFI_BGDispMake func_80089D6C_jp
#define mFI_InitAreaInfo func_80089E84_jp
#define mFI_WhereisInBlock func_80089EF8_jp
#define mFI_BGDispMatch func_80089CA0_jp
#define mFI_SetFG2 func_8008AA98_jp
#define mFI_SetStructure11 func_8008CE38_jp
#define mFI_CheckLapPolice func_8008D884_jp
#define mFI_GetMoveActorBitData func_8008BAEC_jp
#define mFI_MakeMoveActorBitData func_8008BB64_jp
#define mFI_SetMoveActorBitData func_8008BBF0_jp
#define mFI_SetMoveActorBitData_OFF func_8008BCFC_jp
#define mFI_MyMoveActorBitData_OFF func_8008BDCC_jp
#define mFI_GetFreeMoveActorListIdx func_8008BE00_jp
s32 mFI_BlockCheck(s32 blockX, s32 blockZ);

// mCoBG_unkStructUnion l_edge_ut = { { 0, 31, 31, 31, 31, 31, mCoBG_ATTRIBUTE_GRASS0 } };
extern mCoBG_unkStructUnion l_edge_ut;

extern FieldMakeInfo* g_fdinfo;
s32 func_8008C764_jp(u16 item);
typedef char FieldPlayerEndPosCheck[(offsetof(Player, getEndPos) == 0x1244) ? 1 : -1];

typedef struct FieldLoadRequest {
    s32 pending;
    s32 slot;
    RomOffset romStart;
    s32 romSize;
} FieldLoadRequest;

typedef struct FieldBlockAreaInfo {
    s32 initialized;
    s32 unk_04;
    f32 area[6];
} FieldBlockAreaInfo;
extern FieldBlockAreaInfo B_FLT_8013A250_jp;
extern f32 D_FLT_801068A8_jp[6];
extern FieldLoadRequest B_8013A270_jp[4];
void func_80088CE4_jp(FieldLoadRequest* request);
s32 func_80088D78_jp(FieldLoadRequest* request);
void func_80088E74_jp(FieldLoadRequest* request);
s32 func_80088D9C_jp(void);
u16* func_8008A4F8_jp(s32 utX, s32 utZ);
void func_8008B29C_jp(void);

extern void func_80074174_jp(s32,s32);
extern void func_80085D64_jp(s32*,s32*,s32*,s32*);
s32 mFI_BlockCheck(s32 bx, s32 bz);
void mFI_InitRegisterBgInfo(void);
s32 mFI_GetFreeRegisterBgInfo(void);
s32 mFI_BGDispMatch(s32* idx, s32 bx, s32 bz);
s32 func_8008A960_jp(u16 item, s32 utX, s32 utZ);
s32 mFI_SetFG_common(u16 item, xyz_t wpos, s32 update);
s32 mFI_SetFG2(u16 item, xyz_t wpos);
void mFI_MyMoveActorBitData_ON(Actor* actor);
s32 mFI_GetPlayerWade(void);
s32 mFI_SetStructure11(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy);
s32 mFI_CheckLapPolice(s32 bx,s32 bz,s32 ux,s32 uz);

extern s32 mFI_GetBlockNum(s32,s32);
extern s32 mFI_GetUtNum(s32,s32);
extern s32 mFI_UtNum2BlockNum(s32*,s32*,s32,s32);
extern void func_8008B238_jp(void);
extern s32 func_8008C708_jp(xyz_t);
extern void func_8008CE00_jp(u16*,u16,s32);
extern void func_8008C524_jp(s32,s32,s32,s32);
extern s32 D_FLT_80106968_jp;
void mFI_ClearFieldData(void) {
    g_fdinfo = NULL;
}

s32 mFI_CheckFieldData(void) {
    s32 result = FALSE;

    if (g_fdinfo != 0) {
        result = TRUE;
    }

    return result;
}

FieldMakeBlockInfo* mFI_GetBlockTopP() {
    FieldMakeBlockInfo* blockInfo = NULL;

    if (g_fdinfo != NULL) {
        blockInfo = g_fdinfo->blockInfo;
    }

    return blockInfo;
}

u16 mFI_GetFieldId(void) {
    /* @BUG - check for null pointer omitted (fixed by AC at latest) */
    return g_fdinfo->fieldId;
}

extern f32 D_FLT_80106890_jp[], D_FLT_8010689C_jp[];
#define mFI_GetBlockWidth func_80087ED0_jp
#define mFI_GetBlockHeight func_80088018_jp
/* Native field block accessor; preserve original bounds and default. */
u16 func_80087C9C_jp(s32 bx, s32 bz) {
    s32 index;
    u16 id = 0x358;
    if (mFI_BlockCheck(bx, bz) == TRUE && mFI_CheckFieldData() == TRUE) {
        index = mFI_GetBlockNum(bx, bz);
        id = g_fdinfo->blockInfo[index].fgInfo.fgId;
    }
    return id;
}

/* Native field block accessor; preserve original bounds and default. */
u16 func_80087D30_jp(s32 bx, s32 bz) {
    s32 index;
    u16 id = 0xEA;
    if (mFI_BlockCheck(bx, bz) == TRUE && mFI_CheckFieldData() == TRUE) {
        index = mFI_GetBlockNum(bx, bz);
        id = g_fdinfo->blockInfo[index].bgInfo.bgId.combinationType;
    }
    return id;
}

s32 mFI_CheckShopFieldName(u16 fieldName) {
    s32 result = FALSE;

    if (FI_GET_TYPE(fieldName) == FI_FIELD_ROOM0) {
        switch (fieldName) {
            case FI_FIELD_ROOM_SHOP0:
            case FI_FIELD_ROOM_SHOP1:
            case FI_FIELD_ROOM_SHOP2:
            case FI_FIELD_ROOM_SHOP3_1:
            case FI_FIELD_ROOM_SHOP3_2:
                result = TRUE;
                break;
        }
    }

    return result;
}

s32 mFI_CheckShop(void) {
    s32 result = FALSE;

    if (mFI_CheckFieldData() == TRUE) {
        result = mFI_CheckShopFieldName(mFI_GetFieldId());
    }
    return result;
}

u8 mFI_GetBlockXMax() {
    u8 blockXMax = 0;

    if (mFI_CheckFieldData() == TRUE) {
        blockXMax = g_fdinfo->blockXMax;
    }

    return blockXMax;
}

u8 mFI_GetBlockZMax() {
    u8 blockZMax = 0;

    if (mFI_CheckFieldData() == TRUE) {
        blockZMax = g_fdinfo->blockZMax;
    }

    return blockZMax;
}

f32 mFI_GetBlockWidth(void) {
    u16 field = mFI_GetFieldId();
    u16 owner = common_data.houseOwnerName;
    f32 result;

    switch (field & 0xF000) {
        case 0x3000:
            switch (field) {
                case 0x3004:
                    result = 400.0f;
                    break;
                case 0x3001:
                    result = 320.0f;
                    break;
                case 0x3006:
                    result = 440.0f;
                    break;
                case 0x3007:
                    result = 440.0f;
                    break;
                case 0x3008:
                    result = 480.0f;
                    break;
                case 0x3009:
                    result = 480.0f;
                    break;
                default:
                    result = 320.0f;
                    break;
            }
            break;

        case 0x4000:
            result = 320.0f;
            break;

        case 0x6000:
            {
                u8 size = common_data.save.homes[owner].unk_022.unk_22_0;
                result = D_FLT_80106890_jp[size];
            }
            break;

        default:
            result = 640.0f;
            break;
    }

    return result;
}

f32 mFI_GetBlockHeight(void) {
    u16 field = mFI_GetFieldId();
    u16 owner = common_data.houseOwnerName;
    f32 result;

    switch (field & 0xF000) {
        case 0x3000:
            switch (field) {
                case 0x3004:
                    result = 400.0f;
                    break;
                case 0x3001:
                    result = 320.0f;
                    break;
                case 0x3006:
                    result = 320.0f;
                    break;
                case 0x3007:
                    result = 480.0f;
                    break;
                case 0x3008:
                    result = 560.0f;
                    break;
                case 0x3009:
                    result = 560.0f;
                    break;
                default:
                    result = 320.0f;
                    break;
            }
            break;

        case 0x4000:
            result = 320.0f;
            break;

        case 0x6000:
            {
                u8 size = common_data.save.homes[owner].unk_022.unk_22_0;
                result = D_FLT_8010689C_jp[size];
            }
            break;

        default:
            result = 640.0f;
            break;
    }

    return result;
}

s32 mFI_GetBlockNum(s32 blockX, s32 blockZ) {
    s32 blockNum = blockX + blockZ * mFI_GetBlockXMax();

    return blockNum;
}

s32 mFI_GetUtNum(s32 utX, s32 utZ) {
    return utX + utZ * UT_X_NUM;
}

s32 mFI_BlockCheck(s32 bx, s32 bz) {
    s32 index = mFI_GetBlockNum(bx, bz);
    if (bx < 0 || bx >= mFI_GetBlockXMax() || bz < 0 || bz >= mFI_GetBlockZMax() ||
        g_fdinfo->blockInfo[index].bgInfo.bgId.combinationType == 0xE9) {
        return FALSE;
    }
    return TRUE;
}

s32 mFI_UtNumCheck(int utX, int utZ, int blockXMax, int blockZMax) {
    int result = TRUE;
    int maxUtX = (blockXMax * UT_X_NUM);
    int maxUtZ = (blockZMax * UT_Z_NUM);

    if ((utX < 0) || (utX >= maxUtX) || (utZ < 0) || (utZ >= maxUtZ)) {
        result = FALSE;
    }

    return result;
}

s32 mFI_WposCheck(xyz_t wpos) {
    s32 blockX UNUSED;
    s32 blockZ;

    // Passing &blockZ twice is required to match. Since only the return value
    // is used and not the block numbers, there is no practical difference.
    return mFI_Wpos2BlockNum(&blockZ, &blockZ, wpos);
}

s32 mFI_WposX2UtNumX(f32 wposX) {
    return (s32)(wposX / FI_UT_WORLDSIZE_X_F);
}

s32 mFI_WposZ2UtNumZ(f32 wposZ) {
    return (s32)(wposZ / FI_UT_WORLDSIZE_Z_F);
}

s32 mFI_Wpos2UtNum(s32* utX, s32* utZ, xyz_t wpos) {
    *utX = (s32)(wpos.x / FI_UT_WORLDSIZE_X_F);
    *utZ = (s32)(wpos.z / FI_UT_WORLDSIZE_Z_F);

    if ((wpos.x < 0.0f) || (wpos.x > (mFI_GetBlockXMax() * FI_BK_WORLDSIZE_X_F)) || (wpos.z < 0.0f) ||
        (wpos.z > (mFI_GetBlockZMax() * FI_BK_WORLDSIZE_Z_F))) {
        return FALSE;
    }

    return TRUE;
}

s32 mFI_UtNum2CenterWpos(xyz_t* wpos, int utX, int utZ) {
    s32 pad UNUSED;

    wpos->x = (f32)utX * FI_UT_WORLDSIZE_X_F;
    wpos->z = (f32)utZ * FI_UT_WORLDSIZE_Z_F;

    wpos->x += FI_UT_WORLDSIZE_HALF_X_F;
    wpos->z += FI_UT_WORLDSIZE_HALF_Z_F;

    return mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax());
}

s32 mFI_Wpos2UtCenterWpos(xyz_t* wpos, xyz_t sourcePos) {
    f32 x = (s32)(sourcePos.x / FI_UT_WORLDSIZE_X_F) * FI_UT_WORLDSIZE_X;
    f32 z = (s32)(sourcePos.z / FI_UT_WORLDSIZE_Z_F) * FI_UT_WORLDSIZE_Z;

    wpos->x = x + FI_UT_WORLDSIZE_HALF_Z_F;
    wpos->y = sourcePos.y;
    wpos->z = z + FI_UT_WORLDSIZE_HALF_Z_F;

    return mFI_WposCheck(sourcePos);
}

s32 mFI_Wpos2UtNum_inBlock(s32* utX, s32* utZ, xyz_t wpos) {
    s32 result = FALSE;

    if ((wpos.x >= 0.0f) && (wpos.x < ((f32)mFI_GetBlockXMax() * FI_BK_WORLDSIZE_X_F)) && (wpos.z >= 0.0f) &&
        (wpos.z < ((f32)mFI_GetBlockZMax() * FI_BK_WORLDSIZE_Z_F))) {
        *utX = (s32)(wpos.x / FI_UT_WORLDSIZE_X_F);
        *utZ = (s32)(wpos.z / FI_UT_WORLDSIZE_Z_F);

        *utX &= 0xF;
        *utZ &= 0xF;

        result = TRUE;
    } else {
        *utX = 0;
        *utZ = 0;
    }

    return result;
}

s32 mFI_Wpos2BlockNum(s32* blockX, s32* blockZ, xyz_t wpos) {
    *blockX = (s32)(wpos.x / FI_BK_WORLDSIZE_X_F);
    *blockZ = (s32)(wpos.z / FI_BK_WORLDSIZE_Z_F);

    return mFI_BlockCheck(*blockX, *blockZ);
}

s32 mFI_Wpos2BkandUtNuminBlock(s32* blockX, s32* blockZ, s32* utX, s32* utZ, xyz_t wpos) {
    *blockX = (s32)(wpos.x / FI_BK_WORLDSIZE_X_F);
    *blockZ = (s32)(wpos.z / FI_BK_WORLDSIZE_Z_F);
    *utX = (s32)(wpos.x / FI_UT_WORLDSIZE_X_F);
    *utZ = (s32)(wpos.z / FI_UT_WORLDSIZE_Z_F);

    *utX &= 0xF;
    *utZ &= 0xF;

    return mFI_BlockCheck(*blockX, *blockZ);
}

s32 mFI_UtNum2BlockNum(s32* blockX, s32* blockZ, s32 utX, s32 utZ) {
    if (utX < 0) {
        utX -= (UT_X_NUM - 1);
    }

    if (utZ < 0) {
        utZ -= (UT_Z_NUM - 1);
    }

    *blockX = utX / UT_X_NUM;
    *blockZ = utZ / UT_Z_NUM;

    return mFI_BlockCheck(*blockX, *blockZ);
}

s32 mFI_GetUtNumInBK(s32* blockUtX, s32* blockUtZ, s32 utX, s32 utZ) {
    s32 result = mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax());

    if (result) {
        *blockUtX = utX & 0xF;
        *blockUtZ = utZ & 0xF;
    } else {
        *blockUtX = 0;
        *blockUtZ = 0;
    }

    return result;
}

s32 mFI_WpostoLposInBK(xyz_t* lpos, xyz_t wpos) {
    s32 blockX;
    s32 blockZ;
    s32 result = mFI_Wpos2BlockNum(&blockX, &blockZ, wpos);

    lpos->x = wpos.x - ((f32)blockX * FI_BK_WORLDSIZE_X_F);
    lpos->y = wpos.y;
    lpos->z = wpos.z - ((f32)blockZ * FI_BK_WORLDSIZE_Z_F);

    return result;
}

s32 mFI_LposInBKtoWpos(xyz_t* wpos, xyz_t lpos, s32 blockX, s32 blockZ) {
    wpos->x = lpos.x + (f32)(blockX * FI_BK_WORLDSIZE_X);
    wpos->y = lpos.y;
    wpos->z = lpos.z + (f32)(blockZ * FI_BK_WORLDSIZE_Z);

    return mFI_BlockCheck(blockX, blockZ);
}

s32 mFI_ScrollCheck(xyz_t wpos, u8 dir) {
    s32 blockX;
    s32 blockZ;

    if (mFI_Wpos2BlockNum(&blockX, &blockZ, wpos) == FALSE) {
        return FALSE;
    }

    switch (dir) {
        case FI_MOVEDIR_RIGHT:
            blockX++;
            break;
        case FI_MOVEDIR_LEFT:
            blockX--;
            break;
        case FI_MOVEDIR_UP:
            blockZ--;
            break;
        case FI_MOVEDIR_DOWN:
            blockZ++;
            break;
        default:
            return FALSE;
    }

    return mFI_BlockCheck(blockX, blockZ);
}

s32 mFI_BkNum2WposXZ(f32* worldPosX, f32* worldPosZ, s32 blockX, s32 blockZ) {
    s32 result;

    *worldPosX = (f32)(blockX * FI_BK_WORLDSIZE_X);
    *worldPosZ = (f32)(blockZ * FI_BK_WORLDSIZE_Z);
    result = FALSE;

    if (mFI_CheckFieldData() == TRUE) {
        result = mFI_BlockCheck(blockX, blockZ);
    }

    return result;
}

void mFI_UtNum2PosXZInBk(f32* posX, f32* posZ, s32 utX, s32 utZ) {
    *posX = (f32)(utX * FI_UT_WORLDSIZE_X);
    *posZ = (f32)(utZ * FI_UT_WORLDSIZE_Z);
}

void mFI_BkandUtNum2Wpos(xyz_t* wpos, s32 blockX, s32 blockZ, s32 utX, s32 utZ) {
    f32 wposX;
    f32 wposZ;
    f32 bposX;
    f32 bposZ;

    mFI_BkNum2WposXZ(&wposX, &wposZ, blockX, blockZ);
    mFI_UtNum2PosXZInBk(&bposX, &bposZ, utX, utZ);

    wpos->x = wposX + bposX;
    wpos->y = 0.0f;
    wpos->z = wposZ + bposZ;
}

void mFI_BkandUtNum2CenterWpos(xyz_t* wpos, s32 blockX, s32 blockZ, s32 utX, s32 utZ) {
    mFI_BkandUtNum2Wpos(wpos, blockX, blockZ, utX, utZ);

    wpos->x += FI_UT_WORLDSIZE_HALF_X_F;
    wpos->z += FI_UT_WORLDSIZE_HALF_Z_F;
}

FieldLoadedBlock* func_80088CBC_jp(void) {
    return (FieldLoadedBlock*)((u8*)g_fdinfo + 8);
}

void* func_80088CD0_jp(void) {
    FieldMakeInfo* info = g_fdinfo;

    return (u8*)info + 0x48;
}

void func_80088CE4_jp(FieldLoadRequest* request) {
    request->pending = FALSE;
    request->slot = -1;
    request->romStart = 0;
    request->romSize = 0;
}

void func_80088D00_jp(s32 slot) {
    func_80088CE4_jp(&B_8013A270_jp[slot]);
}

void mFI_InitRegisterBgInfo(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_80088CE4_jp(&B_8013A270_jp[i]);
    }
}

s32 func_80088D78_jp(FieldLoadRequest* request) {
    s32 result = FALSE;

    if (request->slot == -1) {
        result = TRUE;
    }
    return result;
}

s32 mFI_GetFreeRegisterBgInfo(void) {
    FieldLoadRequest* request = B_8013A270_jp;
    s32 result = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_80088D78_jp(request)) {
            result = i;
            break;
        }
        request++;
    }
    return result;
}

void func_80088E08_jp(s32 slot, RomOffset romStart, s32 romSize) {
    FieldLoadRequest* request = &B_8013A270_jp[slot];

    request->pending = TRUE;
    request->slot = slot;
    request->romStart = romStart;
    request->romSize = romSize;
}

s32 func_80088E34_jp(s32 slot) {
    FieldLoadRequest* request = &B_8013A270_jp[slot];
    s32 result = FALSE;

    if (request->pending == FALSE && request->slot != -1) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_80088E74_jp.s")

void func_80088F14_jp(void) {
    FieldLoadRequest* request = B_8013A270_jp;
    s32 slot;

    for (slot = 0; slot != 4; slot++, request++) {
        if (request->pending == TRUE) {
            func_80088E74_jp(request);
            func_8008B29C_jp();
            (*(u8*)&common_data.unk_107B4) |= 1 << request->slot;
            request->pending = FALSE;
            break;
        }
    }
}

s32 func_80088F94_jp(s32 bx, s32 bz) {
    FieldLoadedBlock* block;
    s32 i;
    s32 result = FALSE;
    if (mFI_CheckFieldData() == TRUE) {
        block = func_80088CBC_jp();
        for (i = 0; i < 4; i++, block++) {
            if (block->blockX == bx && block->blockZ == bz && block->loadedData != NULL) {
                result = TRUE;
                break;
            }
        }
    }
    return result;
}

s32 func_8008902C_jp(xyz_t wpos) {
    s32 blockX;
    s32 blockZ;

    return mFI_Wpos2BlockNum(&blockX, &blockZ, wpos);
}

f32 mFI_UtNum2BaseHeight(s32 utX, s32 utZ) {
    s32 bx;
    s32 bz;
    if (!mFI_UtNum2BlockNum(&bx, &bz, utX, utZ)) {
        return 10000.0f;
    } else {
        s32 num = mFI_GetBlockNum(bx, bz);
        f32 height = (s32)g_fdinfo->blockInfo[num].bgInfo.bgId.height * (3 * FI_UT_WORLDSIZE_X);
        return height;
    }
}

f32 mFI_BkNum2BaseHeight(s32 bx, s32 bz) {
    if (!mFI_BlockCheck(bx, bz)) {
        return 10000.0f;
    } else {
        s32 num = mFI_GetBlockNum(bx, bz);
        f32 height = (s32)g_fdinfo->blockInfo[num].bgInfo.bgId.height * (3 * FI_UT_WORLDSIZE_X);
        return height;
    }
}

/* Original world-position variant of the base-height lookup. */
f32 func_800891AC_jp(xyz_t wpos) {
    s32 bx;
    s32 bz;
    if (!mFI_Wpos2BlockNum(&bx, &bz, wpos)) {
        return 10000.0f;
    } else {
        s32 num = mFI_GetBlockNum(bx, bz);
        f32 height = (s32)g_fdinfo->blockInfo[num].bgInfo.bgId.height * (3 * FI_UT_WORLDSIZE_X);
        return height;
    }
}

u8 mFI_BkNum2BlockType(s32 blockX, s32 blockZ) {
    s32 blockNum;
    u8 type = 39;

    if (mFI_CheckFieldData() && mFI_BlockCheck(blockX, blockZ)) {
        blockNum = mFI_GetBlockNum(blockX, blockZ);
        type = g_block_type_p[blockNum];
    }

    return type;
}

s32 mFI_GetPuleTypeIdx(u8 type) {
    u32 kind = mRF_Type2BlockInfo(type);
    s32 idx = -1;

    if ((kind & mRF_BLOCKKIND_POOL) == mRF_BLOCKKIND_POOL) {
        idx = type - 69;
    }

    return idx;
}

s32 mFI_GetPuleIdx(void) {
    u32 kindPool = mRF_BLOCKKIND_POOL;
    s32 blockX;
    s32 blockZ;
    u8 type;
    s32 result;

    mFI_BlockKind2BkNum(&blockX, &blockZ, kindPool);
    type = mFI_BkNum2BlockType(blockX, blockZ);
    result = mFI_GetPuleTypeIdx(type);

    return result;
}

u32 mFI_BkNum2BlockKind(s32 blockX, s32 blockZ) {
    s32 blockNum;
    u32 kind = mRF_BLOCKKIND_NONE;

    if (mFI_CheckFieldData() && mFI_BlockCheck(blockX, blockZ)) {
        blockNum = mFI_GetBlockNum(blockX, blockZ);

        kind = g_fdinfo->blockInfo[blockNum].bgInfo.blockKind;
    }

    return kind;
}

s32 mFI_CheckBlockKind(s32 blockX, s32 blockZ, u32 blockKind) {
    s32 isBlockKind = FALSE;
    u32 kind = mFI_BkNum2BlockKind(blockX, blockZ);

    kind &= blockKind;

    if (blockKind == kind) {
        isBlockKind = TRUE;
    }

    return isBlockKind;
}

s32 mFI_CheckBlockKind_OR(s32 blockX, s32 blockZ, u32 blockKindOr) {
    s32 result = FALSE;
    u32 kind = mFI_BkNum2BlockKind(blockX, blockZ);

    kind &= blockKindOr;

    if (kind != mRF_BLOCKKIND_NONE) {
        result = TRUE;
    }

    return result;
}

s32 mFI_BlockKind2BkNum(s32* blockX, s32* blockZ, u32 kind) {
    s32 i;
    s32 succeeded = FALSE;
    u32* kindP = g_block_kind_p;

    *blockX = 0;
    *blockZ = 0;

    if (kindP != NULL) {
        for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
            if (kind == (*kindP & kind)) {
                *blockX = i % 7;
                *blockZ = i / 7;
                succeeded = TRUE;

                break;
            } else {
                kindP++;
            }
        }
    }

    return succeeded;
}

void mFI_GetSpecialBlockNum(s32* blockPos, u32* kinds, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        mFI_BlockKind2BkNum(blockPos + 0, blockPos + 1, *kinds);
        kinds++;
        blockPos += 2;
    }
}

mCoBG_unkStructUnion* mFI_GetBkNum2ColTop(s32 blockX, s32 blockZ) {
    mCoBG_unkStructUnion* col = NULL;

    if (mFI_CheckFieldData() && mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        col = (mCoBG_unkStructUnion*)g_fdinfo->blockInfo[blockNum].bgInfo.collision;
    }

    return col;
}

mCoBG_unkStructUnion* mFI_UtNum2UtCol(s32 utX, s32 utZ) {
    mCoBG_unkStructUnion* collision;
    s32 blockUtX;
    s32 blockUtZ;
    s32 blockX;
    s32 blockZ;

    if (mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax()) == FALSE) {
        return &l_edge_ut;
    } else if (mFI_UtNum2BlockNum(&blockX, &blockZ, utX, utZ) == FALSE) {
        return &l_edge_ut;
    } else {
        s32 blockNum;

        mFI_GetUtNumInBK(&blockUtX, &blockUtZ, utX, utZ);
        blockNum = mFI_GetBlockNum(blockX, blockZ);
        collision = (mCoBG_unkStructUnion*)g_fdinfo->blockInfo[blockNum].bgInfo.collision;
        collision += blockUtZ * UT_X_NUM + blockUtX;

        return collision;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_80089698_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_80089704_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_800897D0_jp.s")

mCoBG_unkStructUnion* mFI_GetUnitCol(xyz_t wpos) {
    s32 utX;
    s32 utZ;
    s32 validWpos = mFI_Wpos2UtNum(&utX, &utZ, wpos);

    if (!validWpos) {
        return &l_edge_ut;
    } else {
        return mFI_UtNum2UtCol(utX, utZ);
    }
}

u8 func_800898F4_jp(s32 utX, s32 utZ) {
    u8* keepHeight;
    s32 blockUtX;
    s32 blockUtZ;
    s32 blockX;
    s32 blockZ;

    if (mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax()) == FALSE) {
        return 31;
    } else if (mFI_UtNum2BlockNum(&blockX, &blockZ, utX, utZ) == FALSE) {
        return 31;
    } else {
        s32 blockNum;

        mFI_GetUtNumInBK(&blockUtX, &blockUtZ, utX, utZ);
        blockNum = mFI_GetBlockNum(blockX, blockZ);
        /* View the entire byte grid, rather than advancing beyond one row. */
        keepHeight = (u8*)&g_fdinfo->blockInfo[blockNum].bgInfo.keepHeight;
        keepHeight += blockUtZ * UT_X_NUM + blockUtX;
        return keepHeight[0];
    }
}

u8 func_800899CC_jp(xyz_t wpos) {
    s32 x;
    s32 z;

    s32 valid = mFI_Wpos2UtNum(&x, &z, wpos);

    if (valid == FALSE) {
        return 0;
    }
    return func_800898F4_jp(x, z);
}

FieldMakeBGSoundSource* mFI_GetSoundSourcePBlockNum(s32 blockX, s32 blockZ) {
    FieldMakeBGSoundSource* soundSource = NULL;

    if (mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        soundSource = g_fdinfo->blockInfo[blockNum].bgInfo.soundSource;
    }

    return soundSource;
}

FieldMakeBGSoundSource* func_80089AAC_jp(xyz_t wpos) {
    s32 blockX;
    s32 blockZ;
    FieldMakeBGSoundSource* sound = NULL;

    if (mFI_Wpos2BlockNum(&blockX, &blockZ, wpos)) {
        sound = mFI_GetSoundSourcePBlockNum(blockX, blockZ);
    }
    return sound;
}

Gfx* func_80089B1C_jp(s32 bx, s32 bz) {
    s32 num = mFI_GetBlockNum(bx, bz);

    if (mFI_BlockCheck(bx, bz) == FALSE) {
        return NULL;
    } else {
        return g_fdinfo->blockInfo[num].bgInfo.unk_004;
    }
}

Gfx* func_80089B94_jp(s32 bx, s32 bz) {
    s32 num = mFI_GetBlockNum(bx, bz);

    if (mFI_BlockCheck(bx, bz) == FALSE) {
        return NULL;
    } else {
        return g_fdinfo->blockInfo[num].bgInfo.unk_008;
    }
}

/* Native field block accessor; preserve original bounds and default. */
void* func_80089C0C_jp(u8* count, s32 bx, s32 bz) {
    s32 index = mFI_GetBlockNum(bx, bz);
    if (mFI_BlockCheck(bx, bz) == FALSE) {
        *count = 0;
        return NULL;
    } else {
        FieldMakeBGInfo* bg = &g_fdinfo->blockInfo[index].bgInfo;
        void* animation = bg->unk_00C;
        *count = bg->animationCount;
        return animation;
    }
}

s32 mFI_BGDispMatch(s32* idx, s32 bx, s32 bz) {
    s32 max = g_fdinfo->streamSlotCount;
    s32 result = FALSE;
    s32 i;
    for (i = 0; i < max; i++) {
        *idx = i;
        if (((FieldLoadedBlock*)((u8*)g_fdinfo + 8))[i].blockX == bx &&
            ((FieldLoadedBlock*)((u8*)g_fdinfo + 8))[i].blockZ == bz) {
            result = TRUE;
            break;
        }
    }
    return result;
}

s32 func_80089D18_jp(s32* slot) {
    s32 freeSlot;
    s32 result = FALSE;

    freeSlot = func_80088D9C_jp();

    if (freeSlot != -1) {
        *slot = freeSlot;
        result = TRUE;
    } else {
        *slot = g_fdinfo->streamSlotCount;
    }
    return result;
}

void mFI_BGDispMake(u8* display, s32 bx, s32 bz) {
    s32 idx;
    s32 num = mFI_GetBlockNum(bx, bz);

    if (mFI_BGDispMatch(&idx, bx, bz) == FALSE) {
        if (func_80089D18_jp(&idx)) {
            func_80088E08_jp(
                idx,
                g_fdinfo->blockInfo[num].bgInfo.romStartAddr,
                g_fdinfo->blockInfo[num].bgInfo.romSize);

            ((FieldLoadedBlock*)((u8*)g_fdinfo + 8))[idx].blockX = bx;
            ((FieldLoadedBlock*)((u8*)g_fdinfo + 8))[idx].blockZ = bz;
            *display |= 1 << idx;
        }
    } else {
        *display |= 1 << idx;
    }
}

void mFI_InitAreaInfo(void) {
    s32 i;

    B_FLT_8013A250_jp.initialized = TRUE;
    B_FLT_8013A250_jp.unk_04 = 0;

    for (i = 0; i < 6; i++) {
        B_FLT_8013A250_jp.area[i] = D_FLT_801068A8_jp[i];
    }
}

void mFI_WhereisInBlock(u8* position, xyz_t wpos) {
    xyz_t local;
    s32 i;

    mFI_WpostoLposInBK(&local, wpos);

    if (local.x >= 0.0f) {
        for (i = 0; i < 3; i++) {
            if (local.x < B_FLT_8013A250_jp.area[i]) {
                *position |= 1 << i;
                break;
            }
        }
    }

    if (local.z >= 0.0f) {
        for (i = 3; i < 6; i++) {
            if (local.z < B_FLT_8013A250_jp.area[i]) {
                *position |= 1 << i;
                break;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008A000_jp.s")

u16* mFI_BkNumtoUtFGTop(s32 blockX, s32 blockZ) {
    u16* fgTop = NULL;

    if (mFI_CheckFieldData() && mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        fgTop = g_fdinfo->blockInfo[blockNum].fgInfo.itemsPtr;
    }

    return fgTop;
}

u16* func_8008A3BC_jp(s32 blockX, s32 blockZ) {
    u16* items = NULL;

    if (mFI_CheckFieldData() && blockX == 0 && blockZ == 0) {
        items = g_fdinfo->roomItems;
    }
    return items;
}

u16* func_8008A410_jp(s32 utX, s32 utZ) {
    s32 blockX;
    s32 blockZ;

    if (mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax()) == FALSE) {
        return NULL;
    } else if (mFI_UtNum2BlockNum(&blockX, &blockZ, utX, utZ) == FALSE) {
        return NULL;
    } else {
        s32 blockNum;
        s32 blockUtX;
        s32 blockUtZ;
        u16* fg;

        mFI_GetUtNumInBK(&blockUtX, &blockUtZ, utX, utZ);
        blockNum = mFI_GetBlockNum(blockX, blockZ);
        fg = g_fdinfo->blockInfo[blockNum].fgInfo.itemsPtr;

        if (fg == NULL) {
            return NULL;
        } else {
            fg += blockUtZ * UT_X_NUM + blockUtX;
            return fg;
        }
    }
}

u16* func_8008A4F8_jp(s32 utX, s32 utZ) {
    s32 blockX;
    s32 blockZ;
    s32 localX;
    s32 localZ;
    u16* items = NULL;

    if (mFI_UtNumCheck(utX, utZ, mFI_GetBlockXMax(), mFI_GetBlockZMax()) &&
        mFI_UtNum2BlockNum(&blockX, &blockZ, utX, utZ)) {
        mFI_GetUtNumInBK(&localX, &localZ, utX, utZ);
        items = func_8008A3BC_jp(blockX, blockZ);
        if (items != NULL) {
            items += (localZ * UT_X_NUM) + localX;
        }
    }
    return items;
}

u16* mFI_GetUnitFG(xyz_t wpos) {
    s32 utX;
    s32 utZ;
    s32 validWpos = mFI_Wpos2UtNum(&utX, &utZ, wpos);

    if (!validWpos) {
        return NULL;
    } else {
        return func_8008A410_jp(utX, utZ);
    }
}

u16* func_8008A608_jp(xyz_t wpos) {
    s32 x;
    s32 z;

    s32 valid = mFI_Wpos2UtNum(&x, &z, wpos);

    if (valid == FALSE) {
        return NULL;
    }
    return func_8008A4F8_jp(x, z);
}

/* Native field block accessor; preserve original bounds and default. */
s32 func_8008A670_jp(u16* item, s32 bx, s32 bz, s32 ux, s32 uz) {
    s32 result = FALSE;
    s32 block;
    s32 unit;
    if (mFI_BlockCheck(bx, bz) && ux >= 0 && ux < UT_X_NUM && uz >= 0 && uz < UT_Z_NUM) {
        block = mFI_GetBlockNum(bx, bz);
        unit = mFI_GetUtNum(ux, uz);
        *item = g_fdinfo->blockInfo[block].fgInfo.itemsPtr[unit];
        result = TRUE;
    } else {
        *item = 0xFFFF;
    }
    return result;
}

s32 mFI_BlockUtNumtoFGSet(u16 item, s32 bx, s32 bz,
                     s32 ux, s32 uz) {
    s32 blockNum;
    s32 utNum;
    s32 result = FALSE;

    blockNum = mFI_GetBlockNum(bx, bz);

    if (g_fdinfo->blockInfo[blockNum].fgInfo.fgId != 0xCB) {
        result = TRUE;
    }
    // The original still writes the item when this block reports failure.
    utNum = mFI_GetUtNum(ux, uz);
    g_fdinfo->blockInfo[blockNum].fgInfo.itemsPtr[utNum] = item;

    return result;
}

s32 mFI_UtNumtoFGSet_common(u16 item, s32 utX, s32 utZ,
                     s32 update) {
    s32 bx;
    s32 bz;
    s32 localX;
    s32 localZ;
    s32 utNum;
    s32 blockNum;

    if (mFI_UtNumCheck(utX, utZ,
                       mFI_GetBlockXMax(),
                       mFI_GetBlockZMax()) == FALSE) {
        return FALSE;
    }

    if (mFI_UtNum2BlockNum(&bx, &bz, utX, utZ) == FALSE) {
        return FALSE;
    }

    blockNum = mFI_GetBlockNum(bx, bz);

    if (g_fdinfo->blockInfo[blockNum].fgInfo.fgId == 0xCB) {
        return FALSE;
    }

    mFI_GetUtNumInBK(&localX, &localZ, utX, utZ);
    utNum = mFI_GetUtNum(localX, localZ);

    g_fdinfo->blockInfo[blockNum].fgInfo.itemsPtr[utNum] = item;

    if (update) {
        func_8008B238_jp();
    }

    return TRUE;
}

s32 func_8008A960_jp(u16 item, s32 utX, s32 utZ) {
    s32 bx;
    s32 bz;
    s32 localX;
    s32 localZ;
    s32 utNum;
    u16* items;
    s32 result = FALSE;

    if (mFI_UtNumCheck(utX, utZ,
                       mFI_GetBlockXMax(),
                       mFI_GetBlockZMax()) == TRUE &&
        mFI_UtNum2BlockNum(&bx, &bz, utX, utZ) == TRUE) {
        items = func_8008A3BC_jp(bx, bz);

        if (items != NULL) {
            mFI_GetUtNumInBK(&localX, &localZ, utX, utZ);
            utNum = mFI_GetUtNum(localX, localZ);
            items += utNum;
            *items = item;
            func_8008B238_jp();
            result = TRUE;
        }
    }

    return result;
}

s32 mFI_SetFG_common(u16 item, xyz_t wpos, s32 update) {
    s32 utX;
    s32 utZ;
    s32 result;
    result = mFI_Wpos2UtNum(&utX, &utZ, wpos);
    if (result == FALSE) {
        return FALSE;
    }
    return mFI_UtNumtoFGSet_common(item, utX, utZ, update);
}

s32 mFI_SetFG2(u16 item, xyz_t wpos) {
    s32 utX;
    s32 utZ;
    s32 result = FALSE;
    if (mFI_Wpos2UtNum(&utX, &utZ, wpos) == TRUE) {
        func_8008A960_jp(item, utX, utZ);
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008AB14_jp.s")

void mFI_InitItemTable(mFIItemTable* table) {
    mFIBlockTable* block = table->blocks;
    s32 i;
    table->count = 0;
    /* The original loop repeatedly initializes only the first block. */
    for (i = 0; i < 4; i++) {
        block->blockX = -1;
        block->blockZ = -1;
        block->posX = 0.0f;
        block->posZ = 0.0f;
        block->items = NULL;
    }
}

void mFI_SetOldItemTableIdx(s32 slot, s32 index) {
    g_fdinfo->oldItemTableIndex[slot] = index;
}

s32 mFI_GetOldItemTableIdx(s32 slot) {
    return g_fdinfo->oldItemTableIndex[slot];
}

void mFI_MakeOldItemTableIdxTable(mFIBlockTable* blocks, s32 count, s32* blockX, s32* blockZ, s32 num) {
    s32 i;
    s32 missing = -1;
    s32 j;
    for (i = 0; i < count; i++) {
        if ((s32)blocks->blockX != missing && (s32)blocks->blockZ != missing) {
            s32* bx = blockX;
            s32* bz = blockZ;
            for (j = 0; j < num; j++) {
                if (*bx == blocks->blockX && *bz == blocks->blockZ) {
                    mFI_SetOldItemTableIdx(i, j);
                    break;
                }
                bx++;
                bz++;
            }
            if (j == num) {
                mFI_SetOldItemTableIdx(i, missing);
            }
        }
        blocks++;
    }
}

void mFI_SetBlockTable(mFIBlockTable* block, s32 bx, s32 bz) {
    f32 x = 0.0f;
    f32 z = 0.0f;
    s32 num = mFI_GetBlockNum(bx, bz);
    block->items = g_fdinfo->blockInfo[num].fgInfo.itemsPtr;
    block->blockX = bx;
    block->blockZ = bz;
    mFI_BkNum2WposXZ(&x, &z, bx, bz);
    block->posX = x;
    block->posZ = z;
}

s32 mFI_GetItemTable_NoReset(mFIItemTable* table, xyz_t wpos) {
    extern s32 D_801068C0_jp[3];
    extern s32 D_801068CC_jp[3];
    FieldLoadedBlock* bg = func_80088CBC_jp();
    s32 bx;
    s32 bz;
    s32 t_no;
    u8 count = 0;
    u8 used = 0;
    u8 clear = 0;
    s32 oldX[4];
    s32 oldZ[4];
    s32 i;
    s32 j;

    if (mFI_Wpos2BlockNum(&bx, &bz, wpos) == FALSE) {
        return FALSE;
    }

    for (i = 0; i < 4; i++) {
        oldX[i] = table->blocks[i].blockX;
        oldZ[i] = table->blocks[i].blockZ;
    }

    for (i = 0; i < 4; i++) {
        if (func_80088E34_jp(i) == TRUE && bg->blockZ == bz) {
            for (j = 0; j < 3; j++) {
                s32 nearX = bx + D_801068CC_jp[j];
                t_no = D_801068C0_jp[j];
                if (bg->blockX == nearX) {
                    mFI_SetBlockTable(&table->blocks[t_no], nearX, bz);
                    count++;
                    used |= 1 << i;
                    if ((((u8)common_data.unk_107B4 >> i) & 1) != 0) {
                        clear |= 1 << t_no;
                    }
                    break;
                }
            }
        }
        if (count >= 2) {
            break;
        }
        bg++;
    }

    bg = func_80088CBC_jp();
    for (i = 0; i < 4; i++) {
        if (((used >> i) & 1) == 0 && func_80088E34_jp(i) == TRUE &&
            bg->blockX != 0xFF && bg->blockZ != 0xFF) {
            mFI_SetBlockTable(&table->blocks[count], bg->blockX, bg->blockZ);
            if ((((u8)common_data.unk_107B4 >> i) & 1) != 0) {
                clear |= 1 << count;
            }
            count++;
        }
        if (count >= 4) {
            break;
        }
        bg++;
    }

    common_data.unk_107B4 = clear;
    for (i = count; i < 4; i++) {
        table->blocks[i].blockX = -1;
        table->blocks[i].blockZ = -1;
    }
    mFI_MakeOldItemTableIdxTable(table->blocks, count, oldX, oldZ, table->count);
    table->count = count;
    return TRUE;
}

s32 mFI_GetItemTable(mFIItemTable* table, xyz_t wpos, const char* file, s32 line) {
    g_fdinfo->foregroundDirty = FALSE;
    g_fdinfo->blockLoadDirty = FALSE;
    return mFI_GetItemTable_NoReset(table, wpos);
}

s32 func_8008B200_jp(void) {
    if (mFI_CheckFieldData()) {
        return g_fdinfo->foregroundDirty & 1;
    }
    return FALSE;
}

void func_8008B238_jp(void) {
    if (mFI_CheckFieldData()) {
        g_fdinfo->foregroundDirty = TRUE;
    }
}

void func_8008B26C_jp(void) {
    if (mFI_CheckFieldData()) {
        g_fdinfo->foregroundDirty = FALSE;
    }
}

void func_8008B29C_jp(void) {
    if (mFI_CheckFieldData()) {
        g_fdinfo->blockLoadDirty = TRUE;
    }
}

void func_8008B2D0_jp(void) {
    if (mFI_CheckFieldData()) {
        g_fdinfo->blockLoadDirty = FALSE;
    }
}

s32 func_8008B300_jp(void) {
    return g_fdinfo->blockLoadDirty & 1;
}

s32 func_8008B318_jp(void) {
    return g_fdinfo->unk_165 & 1;
}

void mFI_SetBearActor(Game_Play* play, xyz_t wpos, s32 setFlag) {
    s32 bx;
    s32 bz;
    xyz_t* pos = &wpos;

    g_fdinfo->unk_165 = TRUE;
    mFI_Wpos2BlockNum(&bx, &bz, *pos);

    if (setFlag == FALSE) {
        ((mFIBlockTable*)((u8*)play + 0xF4))->blockX = -1;
        ((mFIBlockTable*)((u8*)play + 0xF4))->blockZ = -1;
        ((mFIBlockTable*)((u8*)play + 0xF4))->items = NULL;
    } else {
        mem_copy((u8*)play + 0xF4, (u8*)play + 0xE4, sizeof(mFIBlockTable));
    }

    mFI_SetBlockTable((mFIBlockTable*)((u8*)play + 0xE4), bx, bz);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008B3E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008B4C0_jp.s")

s32 func_8008B598_jp(s32 blockX, s32 blockZ, u16 minItem, u16 maxItem) {
    u16* fg = mFI_BkNumtoUtFGTop(blockX, blockZ);
    s32 count = 0;
    s32 i;

    if (fg != NULL) {
        for (i = 0; i < UT_TOTAL_NUM; i++) {
            if (fg[0] >= minItem && fg[0] <= maxItem) {
                count++;
            }

            fg++;
        }
    }

    return count;
}

/* GameCube mFI_GetItemNumOnBlockInField; retain native OR bounds test. */
s32 func_8008B66C_jp(
    s32 blockX, s32 blockZ, u16 minItem, u16 maxItem) {
    u16* fg = NULL;
    s32 count = 0;
    s32 i;

    if ((blockX > 0 && blockX <= FG_BLOCK_X_NUM) ||
        (blockZ > 0 && blockZ <= FG_BLOCK_Z_NUM)) {
        fg = common_data.save
                 .foreground[blockZ - 1][blockX - 1]
                 .items[0];
    }

    if (fg != NULL) {
        for (i = 0; i < UT_TOTAL_NUM; i++) {
            if (fg[0] >= minItem && fg[0] <= maxItem) {
                count++;
            }

            fg++;
        }
    }

    return count;
}

s32 mFI_GetItemNumInBlock(u16 item, u16* fg) {
    s32 count = 0;
    s32 i;
    if (fg != NULL) {
        for (i = 0; i != UT_TOTAL_NUM; i++, fg++) {
            if (item == *fg) {
                count++;
            }
        }
    }
    return count;
}

s32 func_8008B7F4_jp(s32* utX, s32* utZ, u16 item, s32 blockX, s32 blockZ) {
    u16* fg = mFI_BkNumtoUtFGTop(blockX, blockZ);
    s32 result = FALSE;

    if (fg != NULL) {
        s32 i;

        for (i = 0; i < UT_TOTAL_NUM; i++) {
            if (fg[0] == item) {
                utX[0] = i & 15;
                utZ[0] = i >> 4;
                result = TRUE;
                break;
            }

            fg++;
        }
    }

    return result;
}

s32 func_8008B878_jp(u16* checkItems, s32 checkItemCount) {
    u16* checkStart = checkItems;

    if (mFI_CheckFieldData() == TRUE) {
        s32 blockXMax = mFI_GetBlockXMax();
        s32 blockZMax = mFI_GetBlockZMax();
        u16* fg;
        s32 blockZ;

        for (blockZ = 0; blockZ < blockZMax; blockZ++) {
            s32 blockX;

            for (blockX = 0; blockX < blockXMax; blockX++) {
                fg = mFI_BkNumtoUtFGTop(blockX, blockZ);

                if (fg != NULL) {
                    s32 unit;

                    for (unit = 0; unit < UT_TOTAL_NUM; unit++, fg++) {
                        s32 i;

                        checkItems = checkStart;
                        for (i = 0; i < checkItemCount; i++) {
                            if (checkItems[0] == fg[0]) {
                                return TRUE;
                            }

                            checkItems++;
                        }

                    }
                }
            }
        }
    }

    return FALSE;
}

u8* func_8008B9F8_jp(s32 blockX, s32 blockZ) {
    u8* haniwaStep = NULL;

    if (mFI_BlockCheck(blockX, blockZ) == TRUE) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        haniwaStep = g_fdinfo->blockInfo[blockNum].fgInfo.haniwaStep;
    }

    return haniwaStep;
}

s16* func_8008BA74_jp(s32 blockX, s32 blockZ) {
    s16* bitData = NULL;

    if (mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);
        bitData = &g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData;
    }
    return bitData;
}

u16 mFI_GetMoveActorBitData(s32 blockX, s32 blockZ) {
    u16 bitData = 0;

    if (mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        bitData = g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData;
    }

    return bitData;
}

void mFI_MakeMoveActorBitData(s32 blockX, s32 blockZ, FieldMakeMoveActor* moveActor) {
    s32 blockNum = mFI_GetBlockNum(blockX, blockZ);
    s16* bitData = &g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData;
    s32 i;

    if (bitData != NULL) {
        for (i = 0; i < mFM_MOVE_ACTOR_NUM; i++) {
            if (moveActor->nameId == EMPTY_NO) {
                break;
            }

            /* The signed storage holds an unsigned 16-bit occupancy mask. */
            bitData[0] = (u16)bitData[0] | (1U << i);
            moveActor++;
        }
    }
}

void mFI_SetMoveActorBitData(s32 blockX, s32 blockZ, u16 bitData) {
    if (mFI_BlockCheck(blockX, blockZ)) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);

        g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData = bitData;
    }
}

void mFI_SetMoveActorBitData_ON(s16 moveActorIndex, s32 blockX, s32 blockZ) {
    if (mFI_BlockCheck(blockX, blockZ) && moveActorIndex >= 0 && moveActorIndex < mFM_MOVE_ACTOR_NUM) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);
        s16* bitData = &g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData;
        /* The signed storage holds an unsigned 16-bit occupancy mask. */
        bitData[0] = (u16)bitData[0] | (1U << moveActorIndex);
    }
}

void mFI_SetMoveActorBitData_OFF(s16 moveActorIndex, s32 blockX, s32 blockZ) {
    if (mFI_BlockCheck(blockX, blockZ) && moveActorIndex >= 0 && moveActorIndex < mFM_MOVE_ACTOR_NUM) {
        s32 blockNum = mFI_GetBlockNum(blockX, blockZ);
        s16* bitData = &g_fdinfo->blockInfo[blockNum].fgInfo.moveActorBitData;
        /* The signed storage holds an unsigned 16-bit occupancy mask. */
        bitData[0] = (u16)bitData[0] & ~(1U << moveActorIndex);
    }
}

void mFI_MyMoveActorBitData_ON(Actor* actor) {
    if (actor != NULL) {
        mFI_SetMoveActorBitData_ON(actor->unk_00A, actor->blockX, actor->blockZ);
    }
}

void mFI_MyMoveActorBitData_OFF(Actor* actor) {
    if (actor != NULL) {
        mFI_SetMoveActorBitData_OFF(actor->unk_00A, actor->blockX, actor->blockZ);
    }
}

s32 mFI_GetFreeMoveActorListIdx(FieldMakeMoveActor* moveActorList, s32 listSize) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < listSize; i++) {
        if (moveActorList->nameId == EMPTY_NO) {
            index = i;
            break;
        }

        moveActorList++;
    }

    return index;
}

#define mFI_AddMoveActorList func_8008BE38_jp

s32 mFI_AddMoveActorList(u16 actorName, s32 blockX, s32 blockZ, s32 utX, s32 utZ, s16 arg) {
    enum { NAME_TYPE_ITEM2 = 8 };
    s32 result = FALSE;

    if (GET_NAME_ITEM_TYPE(actorName) == NAME_TYPE_ITEM2 && mFI_BlockCheck(blockX, blockZ)) {
        s32 num = mFI_GetBlockNum(blockX, blockZ);
        FieldMakeMoveActor* moveActorList = g_fdinfo->blockInfo[num].fgInfo.moveActors;

        if (moveActorList != NULL) {
            s32 index = mFI_GetFreeMoveActorListIdx(moveActorList, mFM_MOVE_ACTOR_NUM);

            if (index != -1) {
                moveActorList[index].nameId = actorName;
                moveActorList[index].utX = utX;
                moveActorList[index].utZ = utZ;
                moveActorList[index].npcId = -1;
                moveActorList[index].arg = arg;
                mFI_SetMoveActorBitData_ON(index, blockX, blockZ);
                result = TRUE;
            }
        }
    }
    return result;
}

extern FieldMakeMoveActor B_8013A2D0_jp[16];

FieldMakeMoveActor* func_8008BF34_jp(s32 bx, s32 bz) {
    FieldMakeMoveActor* moveActorList = NULL;
    s32 num = mFI_GetBlockNum(bx, bz);

    if (mFI_BlockCheck(bx, bz)) {
        moveActorList = B_8013A2D0_jp;
        bcopy(g_fdinfo->blockInfo[num].fgInfo.moveActors, moveActorList, sizeof(B_8013A2D0_jp));
    }

    return moveActorList;
}

void func_8008BFC4_jp(void) {
    extern FieldMakeMoveActor* func_8008BF34_jp(s32 bx, s32 bz);
    s32 bxMax = mFI_GetBlockXMax();
    s32 bzMax = mFI_GetBlockZMax();
    s32 bz;

    for (bz = 0; bz < bzMax; bz++) {
        s32 bx;

        for (bx = 0; bx < bxMax; bx++) {
            FieldMakeMoveActor* moveActorList = func_8008BF34_jp(bx, bz);

            if (moveActorList != NULL) {
                mFI_MakeMoveActorBitData(bx, bz, moveActorList);
            }
        }
    }
}

typedef enum FieldWadeState {
    FIELD_WADE_NONE,
    FIELD_WADE_START,
    FIELD_WADE_IN_PROGRESS,
    FIELD_WADE_END,
    FIELD_WADE_ERROR
} FieldWadeState;

// This stock symbol is an integer wade state despite its autogenerated name.
extern s32 D_FLT_80106968_jp;
extern s32 func_800B6074_jp(struct Game_Play* play);

void mFI_SetPlayerWade(struct Game* game) {
    struct Player* player = get_player_actor_withoutCheck((struct Game_Play*)game);

    if (player != NULL) {
        if (func_800B6074_jp((struct Game_Play*)game) == TRUE) {
            if (D_FLT_80106968_jp == FIELD_WADE_NONE || D_FLT_80106968_jp == FIELD_WADE_END) {
                D_FLT_80106968_jp = FIELD_WADE_START;
            } else {
                D_FLT_80106968_jp = FIELD_WADE_IN_PROGRESS;
            }
        } else if (D_FLT_80106968_jp == FIELD_WADE_IN_PROGRESS) {
            D_FLT_80106968_jp = FIELD_WADE_END;
        } else {
            D_FLT_80106968_jp = FIELD_WADE_NONE;
        }
    } else {
        D_FLT_80106968_jp = FIELD_WADE_ERROR;
    }
}

s32 mFI_CheckPlayerWade(s32 wade) {
    s32 result = FALSE;

    if (wade == D_FLT_80106968_jp) {
        result = TRUE;
    }
    return result;
}

s32 mFI_GetPlayerWade(void) {
    s32 wade = D_FLT_80106968_jp;
    return wade;
}

s32 mFI_GetNextBlockNum(s32* bx, s32* bz) {
    extern xyz_t D_8010696C_jp;
    xyz_t endPos = D_8010696C_jp;
    s32 result = FALSE;
    s32 valid;

    if ((s8)common_data.unk_107B8[0x26]) {
        struct Player* player =
            get_player_actor_withoutCheck((struct Game_Play*)gamePT);
        result = player->getEndPos(gamePT, &endPos);
    }

    valid = mFI_Wpos2BlockNum(bx, bz, endPos);
    valid &= result;
    return valid;
}

u16* mFI_GetDepositP(s32 bx, s32 bz) {
    u16* deposit = NULL;

    if (!mFI_CheckFieldData() || (mFI_GetFieldId() & 0xF000) != 0) {
        bx--;
        bz--;
        if (bx >= 0 && bx < FG_BLOCK_X_NUM && bz >= 0 && bz < FG_BLOCK_Z_NUM) {
            deposit = common_data.save.deposit[bx + bz * FG_BLOCK_X_NUM];
        }
        // The original repeats the lookup for strictly positive coordinates.
        if (bx > 0 && bx < FG_BLOCK_X_NUM && bz > 0 && bz < FG_BLOCK_Z_NUM) {
            deposit = common_data.save.deposit[bx + bz * FG_BLOCK_X_NUM];
        }
    } else if (mFI_BlockCheck(bx, bz) == TRUE) {
        deposit = g_fdinfo->blockInfo[bz * mFI_GetBlockXMax() + bx].fgInfo.depositFlags;
    }
    return deposit;
}

void mFI_ClearDeposit(s32 blockX, s32 blockZ) {
    u16* deposit = mFI_GetDepositP(blockX, blockZ);

    if (deposit != NULL) {
        s32 i;

        for (i = 0; i < UT_Z_NUM; i++) {
            deposit[0] = 0;
            deposit++;
        }
    }
}

s32 func_8008C390_jp(u16* deposit, s32 utX) {
    deposit[0] |= 1U << utX;
    return TRUE;
}

s32 func_8008C3B0_jp(u16* deposit, s32 utX) {
    deposit[0] &= ~(1U << utX);
    return FALSE;
}

s32 mFI_GetLineDeposit(u16* deposit, s32 utX) {
    return (deposit[0] >> utX) & 1;
}

extern s32 (*D_80106978_jp[3])(u16*, s32);

s32 func_8008C3E8_jp(u16* deposit, s32 utX, s32 utZ, s32 type) {
    s32 res = FALSE;

    if (deposit != NULL && utX >= 0 && utX < UT_X_NUM && utZ >= 0 && utZ < UT_Z_NUM) {
        res = (*D_80106978_jp[type])(deposit + utZ, utX);
    }

    return res;
}

void func_8008C458_jp(u16* deposit, s32 utX, s32 utZ) {
    func_8008C3E8_jp(deposit, utX, utZ, 0);
}

void mFI_BlockDepositOFF(u16* deposit, s32 utX, s32 utZ) {
    func_8008C3E8_jp(deposit, utX, utZ, 1);
}

s32 func_8008C498_jp(u16* deposit, s32 utX, s32 utZ) {
    return func_8008C3E8_jp(deposit, utX, utZ, 2);
}

s32 func_8008C4B8_jp(s32 bx, s32 bz, s32 utX, s32 utZ, s32 type) {
    u16* deposit;
    s32 res = FALSE;

    deposit = mFI_GetDepositP(bx, bz);

    if (deposit != NULL) {
        res = func_8008C3E8_jp(deposit, utX, utZ, type);
    }

    return res;
}

void func_8008C504_jp(s32 blockX, s32 blockZ, s32 utX, s32 utZ) {
    func_8008C4B8_jp(blockX, blockZ, utX, utZ, 0);
}

void func_8008C524_jp(s32 blockX, s32 blockZ, s32 utX, s32 utZ) {
    func_8008C4B8_jp(blockX, blockZ, utX, utZ, 1);
}

s32 func_8008C548_jp(s32 blockX, s32 blockZ, s32 utX, s32 utZ) {
    return func_8008C4B8_jp(blockX, blockZ, utX, utZ, 2);
}

s32 func_8008C56C_jp(s32 utX, s32 utZ, s32 type) {
    extern s32 func_8008C4B8_jp(s32 bx, s32 bz, s32 utX, s32 utZ, s32 type);
    s32 bx;
    s32 bz;
    s32 blockUtX;
    s32 blockUtZ;
    s32 res = FALSE;

    if (mFI_UtNum2BlockNum(&bx, &bz, utX, utZ) == TRUE &&
        mFI_GetUtNumInBK(&blockUtX, &blockUtZ, utX, utZ) == TRUE) {
        res = func_8008C4B8_jp(bx, bz, blockUtX, blockUtZ, type);
    }

    return res;
}

void func_8008C5F0_jp(s32 utX, s32 utZ) {
    func_8008C56C_jp(utX, utZ, 0);
}

void func_8008C610_jp(s32 utX, s32 utZ) {
    func_8008C56C_jp(utX, utZ, 1);
}

s32 func_8008C630_jp(s32 utX, s32 utZ) {
    return func_8008C56C_jp(utX, utZ, 2);
}

void func_8008C650_jp(xyz_t wpos) {
    s32 utX;
    s32 utZ;

    mFI_Wpos2UtNum(&utX, &utZ, wpos);
    func_8008C5F0_jp(utX, utZ);
}

void mFI_Wpos2DepositOFF(xyz_t wpos) {
    s32 utX;
    s32 utZ;

    mFI_Wpos2UtNum(&utX, &utZ, wpos);
    func_8008C610_jp(utX, utZ);
}

s32 func_8008C708_jp(xyz_t wpos) {
    s32 utX;
    s32 utZ;

    mFI_Wpos2UtNum(&utX, &utZ, wpos);
    return func_8008C630_jp(utX, utZ);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008C764_jp.s")

s32 func_8008C798_jp(xyz_t wpos) {
    u16* item;
    s32 result = FALSE;

    if (func_8008C708_jp(wpos) == FALSE) {
        item = mFI_GetUnitFG(wpos);

        if (item != NULL &&
            func_8008C764_jp(*item) == TRUE) {
            result = TRUE;
        }
    }

    return result;
}

s32 func_8008C830_jp(u16* item UNUSED, xyz_t wpos UNUSED) {
    return FALSE;
}

s32 func_8008C84C_jp(u16* item, xyz_t wpos) {
    extern s32 func_8008C764_jp(u16 item);
    extern s32 func_8008C708_jp(xyz_t wpos);
    s32 res = FALSE;

    if (func_8008C764_jp(*item) == TRUE && func_8008C708_jp(wpos) == TRUE) {
        res = TRUE;
    }

    return res;
}

s32 func_8008C8C4_jp(u16* item, xyz_t wpos) {
    extern s32 func_8008C764_jp(u16 item);
    extern s32 func_8008C708_jp(xyz_t wpos);
    s32 res = FALSE;

    if (func_8008C764_jp(*item) == TRUE && func_8008C708_jp(wpos) == FALSE) {
        res = TRUE;
    }

    return res;
}

s32 func_8008C938_jp(u16* item, xyz_t wpos UNUSED) {
    s32 result = FALSE;

    if (*item == EMPTY_NO) {
        result = TRUE;
    }

    return result;
}

s32 func_8008C964_jp(u16* item, xyz_t wpos UNUSED) {
    s32 res = FALSE;

    if ((*item >= FLOWER_LEAVES_PANSIES0 && *item <= FLOWER_TULIP2) ||
        (*item >= 1 && *item <= 4) || (*item >= 8 && *item <= 10) ||
        (*item == TREE_SAPLING) || (*item == TREE_APPLE_SAPLING) || (*item == TREE_ORANGE_SAPLING) ||
        (*item == TREE_PEACH_SAPLING) || (*item == TREE_PEAR_SAPLING) || (*item == TREE_CHERRY_SAPLING) ||
        (*item == DEAD_SAPLING) || (*item == TREE_1000BELLS_SAPLING) || (*item == TREE_10000BELLS_SAPLING) ||
        (*item == TREE_30000BELLS_SAPLING) || (*item == TREE_100BELLS_SAPLING)) {
        res = TRUE;
    }

    return res;
}

s32 func_8008CA14_jp(u16* item, xyz_t wpos) {
    extern s32 func_8008C764_jp(u16 item);
    extern s32 func_8008C708_jp(xyz_t wpos);
    s32 res = FALSE;

    if (func_8008C708_jp(wpos) == TRUE) {
        if (func_8008C764_jp(*item) == FALSE) {
            res = TRUE;
        }
    } else {
        /* Buried pitfall holes and the shining spot. */
        s32 valid = (*item >= 0x2A && *item <= 0x42) || *item == 0x5C;

        if (valid == TRUE) {
            item[0] = bg_item_fg_sub_dig2take_conv(*item);
            res = TRUE;
        }
    }

    return res;
}

#define mFI_GetDigStatus func_8008CAD8_jp
s32 mFI_GetDigStatus(u16* item, xyz_t wpos) {
    u16* fg;
    s32 status = 1;
    fg = mFI_GetUnitFG(wpos);

    *item = EMPTY_NO;

    if (fg != NULL) {
        *item = *fg;

        if (func_80072990_jp(wpos) == TRUE) {
            s32 i;

            for (i = 0; i < 6; i++) {
                if (D_80106984_jp[i](item, wpos) == TRUE) {
                    status = i;
                    break;
                }
            }
        } else if (func_80072B24_jp(wpos) == TRUE) {
            status = 0;
        }
    }

    return status;
}

void func_8008CC1C_jp(u16* items) {
    s32 i;

    if (items == NULL) {
        return;
    }

    for (i = 0; i < UT_TOTAL_NUM; i++) {
        /* Ordinary holes and the glowing-hole item. */
        if (*items >= 0x11 && *items <= 0x29) {
            items[0] = EMPTY_NO;
        } else if (*items == 0x5D) {
            items[0] = EMPTY_NO;
        }

        items++;
    }
}

void func_8008CCFC_jp(s32 bx, s32 bz) {
    func_8008CC1C_jp(mFI_BkNumtoUtFGTop(bx, bz));
}

void func_8008CD24_jp(void) {
    Foreground* fg = &common_data.save.foreground[0][0];
    s32 i;

    for (i = 0; i != FG_BLOCK_TOTAL_NUM; i++, fg++) {
        func_8008CC1C_jp(&fg->items[0][0]);
    }
}

void func_8008CD74_jp(s32 blockX, s32 blockZ) {
    u16* items = mFI_BkNumtoUtFGTop(blockX, blockZ);
    s32 i;

    if (items != NULL) {
        for (i = 0; i < UT_TOTAL_NUM; i++) {
            if (*items == 0x62) { /* Honeycomb. */
                items[0] = EMPTY_NO;
            }

            items++;
        }
    }
}

void func_8008CE00_jp(u16* item, u16 replacement, s32 keep) {
    if (keep == FALSE) {
        mPB_keep_item(*item);
    }
    *item = replacement;
}

s32 mFI_SetStructure11(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy) {
    fg += mFI_GetUtNum(ux, uz);
    func_8008CE00_jp(fg, replaceItem, destroy);
    func_8008C524_jp(bx, bz, ux, uz);
    func_80074174_jp(ux + bx * UT_X_NUM, uz + bz * UT_Z_NUM);
    return TRUE;
}

#define mFI_SetStructure22 func_8008CEC0_jp
#define l_set_fg_table B_8013A368_jp
extern u16 l_set_fg_table[9];

s32 mFI_SetStructure22(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy) {
    u16* setFgTable = l_set_fg_table;
    s32 result = FALSE;

    if (ux >= 0 && ux < UT_X_NUM - 1 && uz >= 0 && uz < UT_Z_NUM - 1) {
        s32 i;
        s32 j;
        for (i = 0; i < 2 * 2; i++) {
            setFgTable[i] = fillItem;
        }
        setFgTable[0] = replaceItem;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                mFI_SetStructure11(fg, *setFgTable, fillItem, bx, bz, ux + j, uz + i, destroy);
                setFgTable++;
            }
        }
        result = TRUE;
    }
    return result;
}

#define mFI_SetStructure23 func_8008CFF4_jp

s32 mFI_SetStructure23(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy) {
    u16* setFgTable = l_set_fg_table;
    s32 result = FALSE;

    if (ux >= 0 && ux < UT_X_NUM - 1 && uz > 0 && uz < UT_Z_NUM - 1) {
        s32 i;
        s32 j;
        for (i = 0; i < 2 * 3; i++) {
            setFgTable[i] = fillItem;
        }
        setFgTable[2] = replaceItem;
        for (i = -1; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                mFI_SetStructure11(fg, *setFgTable, fillItem, bx, bz, ux + j, uz + i, destroy);
                setFgTable++;
            }
        }
        result = TRUE;
    }
    return result;
}

#define mFI_SetStructure33 func_8008D12C_jp

s32 mFI_SetStructure33(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy) {
    u16* setFgTable = l_set_fg_table;
    s32 result = FALSE;

    if (ux > 0 && ux < UT_X_NUM - 1 && uz > 0 && uz < UT_Z_NUM - 1) {
        s32 i;
        s32 j;
        for (i = 0; i < 3 * 3; i++) {
            setFgTable[i] = fillItem;
        }
        setFgTable[4] = replaceItem;
        for (i = -1; i < 2; i++) {
            for (j = -1; j < 2; j++) {
                mFI_SetStructure11(fg, *setFgTable, fillItem, bx, bz, ux + j, uz + i, destroy);
                setFgTable++;
            }
        }
        result = TRUE;
    }
    return result;
}

#define mFI_SetStructure33_main_back func_8008D268_jp

s32 mFI_SetStructure33_main_back(u16* fg, u16 replaceItem, u16 fillItem, s32 bx, s32 bz, s32 ux, s32 uz, s32 destroy) {
    u16* setFgTable = l_set_fg_table;
    s32 result = FALSE;

    if (ux > 0 && ux < UT_X_NUM - 1 && uz > 0 && uz < UT_Z_NUM - 1) {
        s32 i;
        s32 j;
        for (i = 0; i < 3 * 3; i++) {
            setFgTable[i] = fillItem;
        }
        setFgTable[1] = replaceItem;
        for (i = -1; i < 2; i++) {
            for (j = -1; j < 2; j++) {
                mFI_SetStructure11(fg, *setFgTable, fillItem, bx, bz, ux + j, uz + i, destroy);
                setFgTable++;
            }
        }
        result = TRUE;
    }
    return result;
}

typedef s32 (*mFI_SetStructureProc)(u16*, u16, u16, s32, s32, s32, s32, s32);
extern mFI_SetStructureProc D_801069E0_jp[10];
extern u16 D_80106A08_jp[2];
extern s32 D_80106A0C_jp[2];
/* Native structure-type table follows the six dig callbacks. */
extern u8 l_structure_set_type[0x44];
extern u16 mFM_GetReseveName(s32, s32);
#define mFI_SetFGStructure_common func_8008D3A4_jp
s32 mFI_SetFGStructure_common(u16 structure_name, s32 bx, s32 bz, s32 ut_x, s32 ut_z, s32 set_type) {
    u16* fg_p = NULL;
    u16 fill_name;
    s32 keep_status;
    u8 structure_type;
    s32 field_type;
    s32 fg_bx;
    s32 res = FALSE;
    s32 fg_bz;
    s32* keep_status_p;

    keep_status_p = &D_80106A0C_jp[set_type];
    keep_status = *keep_status_p;
    if (mFI_CheckFieldData() == TRUE) {
        field_type = mFI_GetFieldId() & 0xF000;
        if (field_type == 0) {
            if (mFI_BlockCheck(bx, bz) == TRUE && ((structure_name & 0xF000) >> 12) == 5) {
                fg_p = mFI_BkNumtoUtFGTop(bx, bz);
            }
        } else {
            fg_bx = bx - 1;
            fg_bz = bz - 1;
            if (fg_bx >= 0 && fg_bx < 5 && fg_bz >= 0 && fg_bz < 6) {
                fg_p = &common_data.save.foreground[fg_bz][fg_bx].items[0][0];
            }
        }
        if (fg_p != NULL) {
            structure_type = l_structure_set_type[structure_name - 0x5800];
            if (structure_type < 10) {
                fill_name = D_80106A08_jp[set_type];
                if (set_type == 1) {
                    if (structure_type >= 5) {
                        structure_name = mFM_GetReseveName(bx, bz);
                    } else {
                        structure_name = fill_name;
                    }
                }
                res = (*D_801069E0_jp[structure_type])(fg_p, structure_name, fill_name, bx, bz, ut_x, ut_z, keep_status);
                if (res == TRUE) {
                    func_8008B238_jp();
                }
            }
        }
    }
    return res;
}


extern s8 D_80106A14_jp[10][4];

#define mFI_CheckStructureArea func_8008D574_jp
s32 mFI_CheckStructureArea(s32 ut_x, s32 ut_z, u16 name,
                      s32 structure_x, s32 structure_z) {
    s32 start_x = structure_x;
    s32 end_x = structure_x;
    s32 start_z = structure_z;
    s32 end_z = structure_z;
    u8 type;
    s8* area;
    s32 x;
    s32 z;

    if (((name & 0xF000) >> 12) == 5) {
        type = l_structure_set_type[name - 0x5800];

        if (type < 10) {
            area = D_80106A14_jp[type];
            start_x += area[0];
            end_x += area[1];
            start_z += area[2];
            end_z += area[3];
        }
    }

    for (z = start_z; z < end_z + 1; z++) {
        for (x = start_x; x < end_x + 1; x++) {
            if (ut_x == x && ut_z == z) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

u16 mFI_GetOtherFruit(void) {
    u16 otherFruit = ITM_FOOD_START | (u32)(fqrand() * 4.0f);

    if (otherFruit == common_data.save.fruit) {
        otherFruit++;
    }

    return otherFruit;
}

#define mFI_CheckFGNpcOn func_8008D7B0_jp

s32 mFI_CheckFGNpcOn(u16 item) {
    s32 result = FALSE;
    if (item == EMPTY_NO) {
        result = TRUE;
    } else {
        switch ((u16)GET_NAME_ITEM_TYPE(item)) {
            case 0:
                // Original N64 saplings, flowers, and grass; later GC item IDs differ.
                if (item == TREE_SAPLING || item == TREE_APPLE_SAPLING || item == TREE_ORANGE_SAPLING ||
                    item == TREE_PEACH_SAPLING || item == TREE_PEAR_SAPLING || item == TREE_CHERRY_SAPLING ||
                    item == TREE_1000BELLS_SAPLING || item == TREE_10000BELLS_SAPLING || item == TREE_30000BELLS_SAPLING ||
                    item == TREE_100BELLS_SAPLING || (item >= FLOWER_LEAVES_PANSIES0 && item <= FLOWER_TULIP2) ||
                    (item >= 8 && item < 11)) {
                    result = TRUE;
                }
                break;
            case 1:
            case 2:
            case 4:
            case 8:
                result = TRUE;
                break;
        }
    }
    return result;
}

s32 mFI_CheckLapPolice(s32 bx,s32 bz,s32 ux,s32 uz) {
    s32 px;
    s32 pz;
    s32 pu;
    s32 pv;
    s32 result = FALSE;
    if (mFI_CheckFieldData() == TRUE && FI_GET_TYPE(mFI_GetFieldId()) == 0) {
        func_80085D64_jp(&px,&pz,&pu,&pv);
        if (bx == px && bz == pz && ux == pu && uz == pv) {
            result = TRUE;
        }
    }
    return result;
}

s32 mFI_GetWaveUtinBlock(s32* arg0, s32* arg1, s32 arg2, s32 arg3) {
    UNUSED s32 pad[4];
    s32 i;
    s32 ret = 0;
    s32 var_s2;
    s32 var_s3 = 0;
    mCoBG_unkStructUnion* temp_v0;
    mCoBG_unkStructUnion* var_s1;

    arg0[0] = 0;
    arg1[0] = 0;

    temp_v0 = var_s1 = mFI_GetBkNum2ColTop(arg2, arg3);

    if (temp_v0 != NULL) {

        for (i = 0; i < 0x100; i++) {

            if (func_80076358_jp(var_s1->data.unitAttribute) == 1) {
                var_s3 += 1;
            }

            var_s1++;
        }

        if (var_s3 > 0) {
            var_s1 = temp_v0;
            var_s2 = fqrand() * var_s3;

            for (i = 0; i < 0x100; i++) {

                if (func_80076358_jp(var_s1->data.unitAttribute) == 1) {

                    if (var_s2 <= 0) {
                        arg0[0] = i & 0xF;
                        arg1[0] = i >> 4;
                        ret = 1;
                        break;
                    }

                    var_s2 -= 1;
                }

                var_s1++;
            }
        }
    }

    return ret;
}

extern u16 B_8013A2B0_jp[UT_Z_NUM];

/* The only native caller supplies a full save.deposit row array. */
#define mFI_ClearBlockItemRandom_common func_8008DA4C_jp
s32 mFI_ClearBlockItemRandom_common(u16 item, s32 clear_num,
                     u16* fg, u16* deposit,
                     s32 delete_buried) {
    u16* candidate = B_8013A2B0_jp;
    u16* fg_start = fg;
    u16* deposit_start = deposit;
    s32 num = 0;
    s32 selected;
    s32 cleared = 0;
    s32 z;
    s32 x;

    if (clear_num > 0 && clear_num <= UT_TOTAL_NUM) {
        if (fg != NULL) {
            bzero(B_8013A2B0_jp, sizeof(B_8013A2B0_jp));

            for (z = 0; z < UT_Z_NUM; z++) {
                for (x = 0; x < UT_X_NUM; x++) {
                    if (*fg == item &&
                        (delete_buried == TRUE ||
                         (deposit != NULL &&
                          mFI_GetLineDeposit(deposit, x) == FALSE))) {
                        *candidate |= 1 << x;
                        num++;
                    }
                    fg++;
                }

                deposit++;
                candidate++;
            }
        }

        if (num > 0) {
            fg = fg_start;
            deposit = deposit_start;

            if (num <= clear_num) {
                candidate = B_8013A2B0_jp;

                for (z = 0; z < UT_Z_NUM; z++) {
                    for (x = 0; x < UT_X_NUM; x++) {
                        if (((*candidate >> x) & 1) == 1) {
                            *fg = 0;

                            if (delete_buried == TRUE &&
                                deposit != NULL) {
                                func_8008C3B0_jp(deposit, x);
                            }
                        }
                        fg++;
                    }

                    deposit++;
                    candidate++;
                }

                cleared = num;
            } else {
                while (clear_num != 0 && num != 0) {
                    fg = fg_start;
                    deposit = deposit_start;
                    candidate = B_8013A2B0_jp;
                    selected = (s32)(fqrand() * num);

                    for (z = 0; z < UT_Z_NUM; z++) {
                        for (x = 0; x < UT_X_NUM; x++) {
                            if (((*candidate >> x) & 1) == 1) {
                                if (selected <= 0) {
                                    *fg = 0;

                                    if (delete_buried == TRUE &&
                                        deposit != NULL) {
                                        func_8008C3B0_jp(deposit, x);
                                    }

                                    num--;
                                    z = UT_Z_NUM;
                                    break;
                                }

                                selected--;
                            }

                            fg++;
                        }

                        deposit++;
                        candidate++;
                    }

                    clear_num--;
                    cleared++;
                }
            }
        }
    }

    return cleared;
}

void func_8008DCF8_jp(void) {
    extern s32 D_80106A3C_jp;

    D_80106A3C_jp = 20;
}

s32 func_8008DD0C_jp(void) {
    if (common_data.time.rtcTime.min % 10 == 0) {
        return TRUE;
    }
    return FALSE;
}

u16 func_8008DD3C_jp(void) {
    extern u16* D_80106A50_jp[2];
    extern f32 D_FLT_80106A58_jp[2];
    UNUSED s32 pad[3];
    s32 group = 0;
    s32 index;
    u16* shells;

    if ((s32)(fqrand() * 4.0f) == 3) {
        group = 1;
    }
    index = (s32)(D_FLT_80106A58_jp[group] * fqrand());
    shells = D_80106A50_jp[group];
    return shells[index];
}

s32 func_8008DDC8_jp(u8* shellCount, s32 bx) {
    u16* items;
    mCoBG_unkStructUnion* collision;
    u16* deposit;
    u8 freeTiles = 0;
    s32 z;
    s32 x;

    items = mFI_BkNumtoUtFGTop(bx, 6);
    collision = mFI_GetBkNum2ColTop(bx, 6);
    deposit = mFI_GetDepositP(bx, 6);
    if (items != NULL && collision != NULL && deposit != NULL) {
        for (z = 0; z < UT_Z_NUM; z++) {
            for (x = 0; x < UT_X_NUM; x++) {
                if (*items == EMPTY_NO && func_80076358_jp(collision->data.unitAttribute) == TRUE) {
                    freeTiles++;
                } else if (*items >= 0x2514 && *items < 0x251C && func_8008C498_jp(deposit, x, z) == FALSE) {
                    (*shellCount)++;
                }
                items++;
                collision++;
            }
        }
    }
    return freeTiles;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008DF04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008E058_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008E514_jp.s")

void func_8008E5F4_jp(xyz_t playerPos) {
    extern void func_8008A000_jp(xyz_t playerPos);
    extern void func_8008E514_jp(xyz_t playerPos);
    extern void func_800A5460_jp(xyz_t playerPos);
    extern s32 D_80106A64_jp;

    func_8008A000_jp(playerPos);
    func_80088F14_jp();
    func_8008E514_jp(playerPos);
    func_800A5460_jp(playerPos);

    if (mFI_CheckFieldData() == TRUE) {
        s32 bx;
        s32 bz;
        UNUSED s32 pad[1];

        if (mFI_Wpos2BlockNum(&bx, &bz, playerPos) == TRUE) {
            s32 index = mFI_GetBlockNum(bx, bz);
            FieldMakeBlockInfo* block = g_fdinfo->blockInfo + index;

            if (block != NULL) {
                D_80106A64_jp = block->bgInfo.bgId.combinationType;
            }
        }
    }
}

#include "libu64/gfxprint.h"
extern s32 D_80106A64_jp;
void mFI_PrintNowBGNum(gfxprint* print) {
    gfxprint_color(print, 200, 200, 250, 255);
    gfxprint_locate8x8(print, 3, 7);
    gfxprint_printf(print, "%d", D_80106A64_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/mFI_PrintFgAttr.s")

/* Shrine marker position: original output order is X, Z, Y. */
s32 func_8008E8E0_jp(s16* pos) {
    xyz_t center;
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;
    if (mFI_BlockKind2BkNum(&bx, &bz, 4) == TRUE) {
        if (!func_8008B7F4_jp(&ux, &uz, 0x5825, bx, bz)) {
            if (!func_8008B7F4_jp(&ux, &uz, 0xF0EF, bx, bz)) {
                return FALSE;
            }
        }
        mFI_BkandUtNum2CenterWpos(&center, bx, bz, ux, uz);
        pos[0] = center.x;
        pos[1] = center.z;
        pos[2] = center.y;
        return TRUE;
    }
    return FALSE;
}

/* Exclude any of the four reserved block coordinates. */
s32 func_8008E9C4_jp(s32 (*blocks)[2], s32 bx, s32 bz) {
    s32 i;
    for (i = 0; i < 4; i++, blocks++) {
        if (bx == (*blocks)[0] && bz == (*blocks)[1]) return FALSE;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_info/func_8008EA5C_jp.s")
