#include "global.h"
#include "m_random_field.h"
#include "sys_math.h"
#include "libc/stddef.h"

#ifndef CC_CHECK
typedef char field_combo_size[(sizeof(FieldMakeCombination) == 2) ? 1 : -1];
typedef char field_combo_info_size[(sizeof(FieldMakeComboInfo) == 6) ? 1 : -1];
typedef char field_combo_info_type[(offsetof(FieldMakeComboInfo, blockType) == 4) ? 1 : -1];
#endif

typedef struct {
    u8* types;
    s32 count;
} RandomFieldTraceData;
extern RandomFieldTraceData* l_cliff_start_table[];
s32 func_80922A08_jp(u8*, s32, s32);
void func_80922BF4_jp(u8*);
s32 func_80922D54_jp(u8*, s32, s32);

extern u8 keep_blocks[], challenge_flag[];
/* Native signed halfword region tables, named after the equivalent GC arrays. */
#define mRF_river_left_right_info B_80925350_jp
#define mRF_cliff_up_down_info B_809253C0_jp
extern s16 mRF_river_left_right_info[BLOCK_TOTAL_NUM];
extern s16 mRF_cliff_up_down_info[BLOCK_TOTAL_NUM];
s32 func_809246D4_jp(u8*, s32, s32);
s32 func_809247E0_jp(u8*, s32, u8, s32, s32);
s32 func_80924958_jp(u8*, u8, s32, s32);
extern s16 l_use_data[BLOCK_TOTAL_NUM];
extern FieldMakeCombination init_cmb;
s32 func_80922E48_jp(u8*);
s32 func_80923590_jp(u8*, s32, s32);
s32 func_80923684_jp(u8*, u8*);
s32 func_80922F8C_jp(u8*, u8*);
extern u8 l_base_blocks[];
void func_809233A0_jp(u8*, s32*, s32*);
s32 func_80923104_jp(u8*, u8*, s32, s32, u8*);
void func_80923774_jp(s32*, s32*, u8*);
s32 func_80923BC4_jp(u8*, s32);
void func_80923A14_jp(u8*, s32);
void func_80923D80_jp(u8*, u8*);

typedef enum RandomFieldBlockGroup {
    /* 0 */ mRF_BLOCK_GROUP_CLIFF,
    /* 1 */ mRF_BLOCK_GROUP_RIVER,
    /* 2 */ mRF_BLOCK_GROUP_BRIDGE,
    /* 3 */ mRF_BLOCK_GROUP_SLOPE,
    /* 4 */ mRF_BLOCK_GROUP_RIVER_CLIFF_ANY,
    /* 5 */ mRF_BLOCK_GROUP_RIVER_CLIFF_1,
    /* 6 */ mRF_BLOCK_GROUP_RIVER_CLIFF_2,
    /* 7 */ mRF_BLOCK_GROUP_RIVER_CLIFF_3,
    /* 8 */ mRF_BLOCK_GROUP_CLIFF_ANY,

    /* 9 */ mRF_BLOCK_GROUP_NUM
} RandomFieldBlockGroup;

typedef struct block_group_s {
    s32 min;
    s32 max;
} mRF_BlockGroup_c;

extern s32 x_offset[], z_offset[];
extern mRF_BlockGroup_c blockGroup[];

s32 mRF_GetRandom(s32 max) {
    return RANDOM(max);
}

/* GameCube mRF_D2ToD1 */
s32 func_80922840_jp(s32 blockX, s32 blockZ) {
    return blockZ * BLOCK_X_NUM + blockX;
}

/* GameCube mRF_Direct2BlockNo */
void func_80922854_jp(s32* blockX, s32* blockZ, s32 baseBlockX, s32 baseBlockZ, u8 direct) {
    blockX[0] = baseBlockX + x_offset[direct];
    blockZ[0] = baseBlockZ + z_offset[direct];
}

/* GameCube mRF_CheckCorrectBlockNo */
s32 func_8092288C_jp(s32 blockX, s32 blockZ, s32 blockXMin, s32 blockXMax, s32 blockZMin, s32 blockZMax) {
    if (blockX < blockXMin) {
        return FALSE;
    }

    if (blockX > blockXMax) {
        return FALSE;
    }

    if (blockZ < blockZMin) {
        return FALSE;
    }

    if (blockZ > blockZMax) {
        return FALSE;
    }

    return TRUE;
}

/* GameCube mRF_CheckBlockGroup */
s32 func_809228E4_jp(u8 type, s32 group) {
    mRF_BlockGroup_c block_group;

    if (group == mRF_BLOCK_GROUP_CLIFF_ANY) {
          /* Check any acre with a cliff in it, even if it has rivers or slopes */
        if (
            (type >= blockGroup[mRF_BLOCK_GROUP_CLIFF].min && type <= blockGroup[mRF_BLOCK_GROUP_CLIFF].max) ||
            (type >= blockGroup[mRF_BLOCK_GROUP_SLOPE].min && type <= blockGroup[mRF_BLOCK_GROUP_SLOPE].max) ||
            (type >= blockGroup[mRF_BLOCK_GROUP_RIVER_CLIFF_ANY].min && type <= blockGroup[mRF_BLOCK_GROUP_RIVER_CLIFF_ANY].max)
        ) {
            return TRUE;
        }
        return FALSE;
    } else {
        block_group = blockGroup[group];

        if (type >= block_group.min && type <= block_group.max) {
            return TRUE;
        }
    }

    return FALSE;
}

/* GameCube mRF_CpyBlockData */
void func_809229C8_jp(u8* dst, u8* src) {
    s32 i;

    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        *dst++ = *src++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922A08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922BF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922D54_jp.s")

s32 func_80922E48_jp(u8* blocks) {
    s32 z;
    s32 start;
    s32 idx;
    start = mRF_GetRandom(3);
    z = start + 3;
    idx = mRF_GetRandom(l_cliff_start_table[start]->count);

    blocks[func_80922840_jp(1, z)] =
        l_cliff_start_table[start]->types[idx];
    blocks[func_80922840_jp(0, z)] = 0x3D;
    func_80922A08_jp(blocks, 1, z);
    func_80922BF4_jp(blocks);
    if (func_80922D54_jp(blocks, 1, z)) {
        return TRUE;
    }
    return FALSE;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922F24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922F8C_jp.s")

/* GameCube mRF_GetCenterCrossZoneRiverCount */
s32 func_8092308C_jp(u8* blocks) {
    s32 z;
    s32 count = 0;
    for (z = 3; z < 6; z++) {
        if (func_809228E4_jp(blocks[func_80922840_jp(3, z)], mRF_BLOCK_GROUP_RIVER)) {
            count++;
        }
    }
    return count;
}

extern u8 l_river_next_direct[7];
extern RandomFieldTraceData* l_river_next_data[7];
extern u8 func_80922F24_jp(u8, u8);

/* GameCube mRF_TraceRiverPart2. The initial generator and the seven transition records
 * supply only native river types 0x28 through 0x2E. */
s32 func_80923104_jp(u8* river_data, u8* cliff_data, s32 bx, s32 bz, u8* challenge_flag) {
    u8 type = river_data[func_80922840_jp(bx, bz)];
    u8 river_type = type - mFM_BLOCK_TYPE_RIVER_SOUTH;
    u8 next_direct = l_river_next_direct[river_type];
    s32 n_bx0;
    s32 n_bz0;
    s32 n_bx1;
    s32 n_bz1;
    s32 res = 0;

    while (res == 0) {
        u8* next_river_types = l_river_next_data[river_type]->types;
        s32 ri = mRF_GetRandom(l_river_next_data[river_type]->count);
        u8 next_type = *(next_river_types + ri);
        s32 next_next_direct = l_river_next_direct[(u8)(next_type - mFM_BLOCK_TYPE_RIVER_SOUTH)];

        func_80922854_jp(&n_bx0, &n_bz0, bx, bz, next_direct);
        if (n_bz0 == 6) {
            next_type = mFM_BLOCK_TYPE_RIVER_SOUTH;
            next_next_direct = l_river_next_direct[0];
        }
        func_80922854_jp(&n_bx1, &n_bz1, n_bx0, n_bz0, next_next_direct);
        if (func_8092288C_jp(n_bx0, n_bz0, 1, 5, 1, 6)) {
            if (func_8092288C_jp(n_bx1, n_bz1, 1, 5, 1, 7)) {
                s32 next_bnum = func_80922840_jp(n_bx0, n_bz0);
                s32 next_next_bnum = func_80922840_jp(n_bx1, n_bz1);
                if (cliff_data[next_next_bnum] != mFM_BLOCK_TYPE_PLAYER_HOUSE) {
                    s32 wrote = FALSE;
                    if (func_809228E4_jp(cliff_data[next_bnum], mRF_BLOCK_GROUP_CLIFF)) {
                        if (func_80922F24_jp(cliff_data[next_bnum], next_river_types[0]) != mFM_BLOCK_TYPE_NONE) {
                            river_data[next_bnum] = next_river_types[0];
                            wrote = TRUE;
                        } else {
                            return FALSE;
                        }
                    } else {
                        river_data[next_bnum] = next_type;
                        wrote = TRUE;
                    }
                    if (wrote) {
                        if (n_bz1 == 7) {
                            res = 2;
                        } else {
                            res = 1;
                        }
                    }
                }
            }
        } else {
            return FALSE;
        }
    }

    if (res == 1) {
        if (func_80923104_jp(river_data, cliff_data, n_bx0, n_bz0, challenge_flag) == TRUE) {
            return TRUE;
        }
    } else if (res == 2) {
        if (func_8092308C_jp(river_data) == 0) {
            return FALSE;
        }
        if (n_bx0 == 1 || n_bx0 == 5) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809233A0_jp.s")

/* GameCube mRF_InitFlag */
void func_80923544_jp(u8* flags, s32 num) {
    s32 i;

    for (i = 0; i < num; i++) {
        *flags++ = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923590_jp.s")

/* GameCube mRF_DecideBaseRiver */
s32 func_80923684_jp(u8* riverBlocks, u8* cliffBlocks) {
    s32 startX;
    s32 startZ;

    func_809229C8_jp(keep_blocks, cliffBlocks);
    func_809229C8_jp(riverBlocks, keep_blocks);
    func_809229C8_jp(cliffBlocks, keep_blocks);
    func_809233A0_jp(riverBlocks, &startX, &startZ);
    func_80923544_jp(challenge_flag, BLOCK_TOTAL_NUM);
    if (func_80923104_jp(riverBlocks, cliffBlocks, startX, startZ, challenge_flag)) {
        return func_80923590_jp(riverBlocks, startX, startZ);
    }
    return FALSE;
}

/* GameCube mRF_SetRandomBlockData */
s32 func_80923734_jp(u8* riverBlocks, u8* cliffBlocks) {
    if (func_80922E48_jp(cliffBlocks) == FALSE) {
        return FALSE;
    }
    return func_80923684_jp(riverBlocks, cliffBlocks);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923774_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923A14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923BC4_jp.s")

/* GameCube mRF_GetBlockBase */
void func_80923D80_jp(u8* baseHeight, u8* blocks) {
    s32 bx;
    s32 bz;
    /* The original keeps the previous threshold if a column contains no cliff. */
    s32 cliffZ = 0;

    for (bx = 0; bx < BLOCK_X_NUM; bx++) {
        for (bz = 1; bz < BLOCK_Z_NUM - 1; bz++) {
            if (func_809228E4_jp(
                    blocks[func_80922840_jp(bx, bz)],
                    mRF_BLOCK_GROUP_CLIFF_ANY) ||
                blocks[func_80922840_jp(bx, bz)] ==
                    mFM_BLOCK_TYPE_BORDER_CLIFF_TRANSITION_LEFT ||
                blocks[func_80922840_jp(bx, bz)] ==
                    mFM_BLOCK_TYPE_BORDER_CLIFF_TRANSITION_RIGHT) {
                cliffZ = bz;
                break;
            }
        }

        for (bz = 0; bz < BLOCK_Z_NUM - 1; bz++) {
            if (bz < cliffZ) {
                baseHeight[func_80922840_jp(bx, bz)] = 1;
            }
        }
    }
}

/* GameCube mRF_InitBlockBase */
void func_80923EA8_jp(u8* baseTable) {
    s32 i;
    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        *baseTable++ = 0;
    }
}

/* GameCube mRF_SetShortData */
void func_80923ED4_jp(s16* data, s16 value, s32 num) {
    while (num--) {
        *data++ = value;
    }
}

/* GameCube mRF_SearchAlreadyUse */
s32 func_80923F08_jp(s16 value) {
    s32 i;

    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        if (value == l_use_data[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

/* GameCube mRF_TypeCombCount */
s32 func_80923F8C_jp(FieldMakeComboInfo* comboInfo, s32 comboCount, u8 type, s16 reuse) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < comboCount; i++) {
        if (type == comboInfo[i].blockType) {
            if (reuse == FALSE) {
                if (func_80923F08_jp(i) == FALSE) {
                    count++;
                }
            } else if (reuse == TRUE) {
                count++;
            }
        }
    }

    return count;
}

/* GameCube mRF_IndexInType2BlockNo */
s16 func_80924050_jp(FieldMakeComboInfo* comboInfo, s32 comboCount, u8 type, s32 idx, s16 reuse) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < comboCount; i++) {
        if (type == comboInfo[i].blockType) {
            if (reuse == FALSE) {
                if (func_80923F08_jp(i) == FALSE) {
                    if (count == idx) {
                        return i;
                    }

                    count++;
                }
            } else if (reuse == TRUE) {
                if (count == idx) {
                    return i;
                }

                count++;
            }
        }
    }

    return -1;
}

/* GameCube mRF_SelectBlock */
void func_80924148_jp(FieldMakeCombination* table,
                      FieldMakeComboInfo* comboInfo,
                      s32 comboCount, u8* blocks) {
    s32 bx;
    s32 bz;
    s32 bnum;
    u8 type;
    s32 count;
    s32 idx;
    s16 blockNo;

    func_80923ED4_jp(l_use_data, -1, BLOCK_TOTAL_NUM);

    for (bz = 0; bz < BLOCK_Z_NUM; bz++) {
        for (bx = 0; bx < BLOCK_X_NUM; bx++) {
            bnum = func_80922840_jp(bx, bz);
            type = blocks[func_80922840_jp(bx, bz)];

            count = func_80923F8C_jp(comboInfo, comboCount,
                                     type, FALSE);

            if (count != 0) {
                idx = mRF_GetRandom(count);

                blockNo = func_80924050_jp(comboInfo, comboCount,
                                           type, idx, FALSE);

                if (blockNo != -1) {
                    table[bnum].combinationType = blockNo;
                    l_use_data[bnum] = blockNo;
                } else {
                    count = func_80923F8C_jp(comboInfo, comboCount,
                                             type, TRUE);
                    idx = mRF_GetRandom(count);

                    blockNo = func_80924050_jp(comboInfo, comboCount,
                                               type, idx, TRUE);

                    if (blockNo != -1) {
                        table[bnum].combinationType = blockNo;
                        l_use_data[bnum] = blockNo;
                    } else {
                        table[bnum].combinationType = 161; /* Original default combination. */
                    }
                }
            } else {
                count = func_80923F8C_jp(comboInfo, comboCount,
                                         type, TRUE);
                idx = mRF_GetRandom(count);

                blockNo = func_80924050_jp(comboInfo, comboCount,
                                           type, idx, TRUE);

                if (blockNo != -1) {
                    table[bnum].combinationType = blockNo;
                    l_use_data[bnum] = blockNo;
                } else {
                    table[bnum].combinationType = 161; /* Original default combination. */
                }
            }
        }
    }
}

/* GameCube mRF_CopyBlockBaseHeightData: copy the two-bit acre height. */

#define mRF_CopyBlockBaseHeightData func_80924384_jp
void mRF_CopyBlockBaseHeightData(FieldMakeCombination* combi, u8* height) {
    s32 i;

    for (i = 0; i < 56; i++) {
        combi->height = *height;
        combi++;
        height++;
    }
}

/* GameCube mRF_MakeBaseLandformStep2 */
void func_80924404_jp(u8* cliffBlocks, u8* riverBlocks) {
    func_809229C8_jp(cliffBlocks, l_base_blocks);
    func_809229C8_jp(riverBlocks, l_base_blocks);

    while (func_80923734_jp(riverBlocks, cliffBlocks) == FALSE) {
        func_809229C8_jp(cliffBlocks, l_base_blocks);
        func_809229C8_jp(riverBlocks, l_base_blocks);
    }

    func_80922F8C_jp(cliffBlocks, riverBlocks);
}

/* Native bridge setup uses two river-cross coordinates and returns the second setup result. */
s32 func_809244A0_jp(u8* blocks) {
    s32 x = 0;
    s32 z = 0;
    s32 result;

    func_80923774_jp(&x, &z, blocks);
    result = func_80923BC4_jp(blocks, z);
    func_80923A14_jp(blocks, x);
    return result;
}

/* GameCube mRF_MakeBaseHeightTable */
void func_809244F4_jp(u8* baseHeight, u8* blocks) {
    func_80923EA8_jp(baseHeight);
    func_80923D80_jp(baseHeight, blocks);
}

/* GameCube mRF_MakeFlatPlaceInfomation. Native crossing acres retain marker 2. */
void func_80924528_jp(u8* blocks) {
    s32 bnum;
    s32 cliff_bnum;
    s32 bx;
    s32 bz;
    s32 side;
    s32 crossed;
    s32 cliff_crossed;
    s32 cliff_side;
    s32 i;

    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        mRF_river_left_right_info[i] = 2;
        mRF_cliff_up_down_info[i] = 2;
    }
    for (bx = 1; bx < BLOCK_X_NUM - 1; bx++) {
        cliff_side = 0;
        cliff_crossed = FALSE;
        for (bz = 1; bz < BLOCK_Z_NUM - 1; bz++) {
            cliff_bnum = func_80922840_jp(bx, bz);
            if (func_809228E4_jp(blocks[cliff_bnum], mRF_BLOCK_GROUP_CLIFF_ANY) && !cliff_crossed) {
                cliff_side = 1;
                cliff_crossed = TRUE;
            } else {
                mRF_cliff_up_down_info[cliff_bnum] = cliff_side;
            }
        }
    }
    for (bz = 1; bz < BLOCK_Z_NUM - 1; bz++) {
        side = 0;
        crossed = FALSE;
        for (bx = 1; bx < BLOCK_X_NUM - 1; bx++) {
            bnum = func_80922840_jp(bx, bz);
            if (!crossed && (func_809228E4_jp(blocks[bnum], mRF_BLOCK_GROUP_RIVER) ||
                             func_809228E4_jp(blocks[bnum], mRF_BLOCK_GROUP_RIVER_CLIFF_ANY))) {
                side = 1;
                crossed = TRUE;
            } else {
                mRF_river_left_right_info[bnum] = side;
            }
        }
    }
}

/* GameCube mRF_CountFlatBlock */
s32 func_809246D4_jp(u8* blocks, s32 side, s32 height) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        if (blocks[i] == mFM_BLOCK_TYPE_FLAT && mRF_river_left_right_info[i] == side && mRF_cliff_up_down_info[i] == height) {
            count++;
        }
    }
    return count;
}

/* GameCube mRF_RewriteFlatType */
s32 func_809247E0_jp(u8* blocks, s32 index, u8 type, s32 side, s32 height) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        if (blocks[i] == mFM_BLOCK_TYPE_FLAT && mRF_river_left_right_info[i] == side && mRF_cliff_up_down_info[i] == height) {
            if (count == index) {
                blocks[i] = type;
                return i;
            }
            count++;
        }
    }
    return -1;
}

/* GameCube mRF_FlatBlock2Unique */
s32 func_80924958_jp(u8* blocks, u8 type, s32 side, s32 height) {
    s32 count = func_809246D4_jp(blocks, side, height);
    if (count != 0) {
        s32 selected = mRF_GetRandom(count);
        if (func_809247E0_jp(blocks, selected, type, side, height) != -1) {
            return TRUE;
        }
    }
    return FALSE;
}

/* GameCube mRF_SetUniqueFlatBlock */
s32 func_809249D4_jp(u8* blocks) {
    s32 side0 = mRF_GetRandom(100) & 1;
    s32 side1 = (side0 ^ 1) & 1;

    if (!func_80924958_jp(blocks, mFM_BLOCK_TYPE_SHRINE, side0, 1)) {
        if (!func_80924958_jp(blocks, mFM_BLOCK_TYPE_SHRINE, side1, 1)) {
            return FALSE;
        }
    }
    if (!func_80924958_jp(blocks, mFM_BLOCK_TYPE_POLICE_BOX, side1, 1)) {
        if (!func_80924958_jp(blocks, mFM_BLOCK_TYPE_POLICE_BOX, side0, 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* Native counterpart of GameCube mRF_SetUniqueRailBlock. */
void func_80924A84_jp(u8* blocks) {
    u8 t0;
    u8 t1;
    s32 set_t0;
    s32 set_t1;

    if (RANDOM(1000) & 1) {
        t0 = mFM_BLOCK_TYPE_SHOP;
        t1 = mFM_BLOCK_TYPE_POST_OFFICE;
    } else {
        t0 = mFM_BLOCK_TYPE_POST_OFFICE;
        t1 = mFM_BLOCK_TYPE_SHOP;
    }
    set_t0 = FALSE;
    set_t1 = FALSE;
    while (set_t0 == FALSE) {
        f32 r = fqrand();
        s32 bx = 1 + (s32)(r + r);
        s32 bnum = func_80922840_jp(bx, 1);
        if (blocks[bnum] == mFM_BLOCK_TYPE_TRACKS_DUMP) {
            blocks[bnum] = t0;
            set_t0 = TRUE;
        }
    }
    while (set_t1 == FALSE) {
        f32 r = fqrand();
        s32 bx = 4 + (s32)(r + r);
        s32 bnum = func_80922840_jp(bx, 1);
        if (blocks[bnum] == mFM_BLOCK_TYPE_TRACKS_DUMP) {
            blocks[bnum] = t1;
            set_t1 = TRUE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924B98_jp.s")

/* GameCube mRF_SetMarinBlock */
void func_80924C9C_jp(u8* blocks) {
    s32 i;
    for (i = 1; i < BLOCK_X_NUM - 1; i++) {
        s32 bnum = 6 * BLOCK_X_NUM + i;
        if (blocks[bnum] == mFM_BLOCK_TYPE_FLAT) {
            blocks[bnum] = mFM_BLOCK_TYPE_BEACH;
        } else if (blocks[bnum] == mFM_BLOCK_TYPE_RIVER_SOUTH) {
            blocks[bnum] = mFM_BLOCK_TYPE_BEACH_RIVER;
        }
    }
    blocks[6 * BLOCK_X_NUM] = mFM_BLOCK_TYPE_BORDER_CLIFF_OCEAN_LEFT;
    blocks[7 * BLOCK_X_NUM - 1] = mFM_BLOCK_TYPE_BORDER_CLIFF_OCEAN_RIGHT;
}

/* GameCube mRF_InitCombTable */
void func_80924DB0_jp(FieldMakeCombination* table) {
    s32 i;
    for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
        *table++ = init_cmb;
    }
}

/* GameCube mRF_SetSeaBlockWithBridgeRiver */
void func_80924DF4_jp(u8* blocks, s32 flags) {
    s32 i;
    if (flags == 0) {
        for (i = 0; i < BLOCK_TOTAL_NUM; i++) {
            if (blocks[i] == mFM_BLOCK_TYPE_BEACH_RIVER) {
                blocks[i] = mFM_BLOCK_TYPE_BEACH_RIVER_BRIDGE;
                return;
            }
        }
    }
}

s32 func_80924E6C_jp(u8* blocks, s32 enabled) {
    s32 count = 0;
    s32 i;
    if (enabled) {
        for (i = 0; i < BLOCK_TOTAL_NUM; i++, blocks++) {
            if (mRF_Type2BlockInfo(*blocks) & 0x4000) {
                count++;
            }
        }
        if (count == 2) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/mRF_MakeRandomField_ovl.s")
