#include "global.h"
#include "m_random_field.h"
#include "sys_math.h"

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922E48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922F24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80922F8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_8092308C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923104_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809233A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923544_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923590_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923684_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923734_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923774_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923A14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923BC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923D80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923EA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923ED4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923F08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80923F8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924050_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924148_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924384_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924404_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809244A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809244F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924528_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809246D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809247E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924958_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_809249D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924B98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924C9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924DB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924DF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/func_80924E6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl/mRF_MakeRandomField_ovl.s")
