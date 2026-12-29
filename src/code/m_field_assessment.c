#include "global.h"
#include "m_field_info.h"
#include "m_common_data.h"
#include "libc64/qrand.h"
#include "6A83A0.h"
#include "libu64/gfxprint.h"
extern const char RO_STR_80116D40_jp[], RO_STR_80116D50_jp[], RO_STR_80116D60_jp[];

/* Established GameCube names for equivalent native functions. */
#define mFAs_GetIdx func_80084700_jp
#define mFAs_CheckTreeLess func_800848AC_jp
#define mFAs_CheckTreeOver func_800848D8_jp
#define mFAs_CheckGrassOver func_80084904_jp
#define mFAs_CheckNoCase func_80084924_jp
#define mFAs_CheckCondition func_80084938_jp
#define mFAs_CheckBlockNum func_800849E0_jp
#define mFAs_GetFieldRankbyFGoodBlock func_80084CD8_jp

typedef s32 (*mFAs_CheckProc)(s32, s32);
extern s32 D_801061A0_jp;
extern u8 D_801061A4_jp[5], D_801061AC_jp[5], D_801061B8_jp[7];
extern s32 D_801061B4_jp, D_801061C0_jp[5];
extern mFAs_CheckProc D_801061D4_jp[4];
extern u32 D_801061E4_jp[4];
s32 mFAs_GetIdx(u8*, u8, s32);
s32 func_80084A40_jp(s32*, s32*, s32*, s32*);
s32 func_80084CA4_jp(void);
s32 mFAs_GetFieldRankbyFGoodBlock(u8);

s32 mFAs_GetIdx(u8* points_by_rank, u8 total_points,
                     s32 ranks_count) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < ranks_count; i++) {
        if (*points_by_rank >= total_points) {
            result = i;
            break;
        }

        points_by_rank++;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_assessment/func_80084748_jp.s")

s32 mFAs_CheckTreeLess(s32 tree_num, s32 grass_num) {
    (void)grass_num;

    if (tree_num <= D_801061A4_jp[0]) {
        return TRUE;
    }

    return FALSE;
}

s32 mFAs_CheckTreeOver(s32 tree_num, s32 grass_num) {
    (void)grass_num;

    if (tree_num >= D_801061A4_jp[3]) {
        return TRUE;
    }

    return FALSE;
}

/* Native threshold is five weeds after accounting for flowers. */
s32 mFAs_CheckGrassOver(s32 tree_num, s32 grass_num) {
    (void)tree_num;

    if (grass_num >= 5) {
        return TRUE;
    }

    return FALSE;
}

s32 mFAs_CheckNoCase(s32 tree_num, s32 grass_num) {
    (void)tree_num;
    (void)grass_num;

    return FALSE;
}

s32 mFAs_CheckCondition(s32* condition_num,
                     s32 tree_num,
                     s32 grass_num) {
    s32 check;

    for (check = 0; check <= *condition_num; check++) {
        if (D_801061D4_jp[check](tree_num, grass_num) == TRUE) {
            return check;
        }
    }

    return -1;
}

s32 mFAs_CheckBlockNum(s32* block_num,
                     s32 block_x,
                     s32 block_z,
                     s32 failed_condition) {
    s32 result = TRUE;

    if (block_num != NULL && failed_condition < 2) {
        if (block_z == 6) {
            result = FALSE;
        } else {
            s32 i;

            for (i = 0; i < 4; i++) {
                if (block_x == block_num[0] &&
                    block_z == block_num[1]) {
                    result = FALSE;
                    break;
                }

                block_num += 2;
            }
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_field_assessment/func_80084A40_jp.s")

s32 func_80084CA4_jp(void) {
    s32 result;
    s32 a = 0;
    s32 b = 0;
    result = func_80084A40_jp(NULL, &a, &b, NULL);
    return result;
}

s32 mFAs_GetFieldRankbyFGoodBlock(u8 good_block_num) {
    return mFAs_GetIdx(
        D_801061B8_jp,
        good_block_num,
        7
    );
}

/* GameCube mFAs_GetFieldRank_Condition; native four special block kinds. */
s32 func_80084D08_jp(
    s32* rank, s32* blockX, s32* blockZ) {
    s32 condition = 3;
    s32 blockPositions[8];

    *blockX = 0;
    *blockZ = 0;

    bzero(blockPositions, sizeof(blockPositions));
    mFI_GetSpecialBlockNum(
        blockPositions, D_801061E4_jp, 4);

    D_801061A0_jp = func_80084A40_jp(
        &condition, blockX, blockZ, blockPositions);

    D_801061B4_jp =
        mFAs_GetFieldRankbyFGoodBlock(D_801061A0_jp);

    *rank = D_801061B4_jp;

    return condition;
}

void func_80084DA4_jp(void) {
    D_801061A0_jp = func_80084CA4_jp();

    D_801061B4_jp = mFAs_GetFieldRankbyFGoodBlock(
        (u8)D_801061A0_jp
    );
}

s32 mFAs_GetFieldRank(void) {
    return D_801061B4_jp;
}

void mFAs_PrintFieldAssessment(gfxprint* printer) {
    gfxprint_color(printer, 240, 50, 150, 255);

    gfxprint_locate8x8(printer, 3, 14);
    gfxprint_printf(
        printer,
        RO_STR_80116D40_jp,
        D_801061C0_jp[2],
        D_801061C0_jp[3],
        D_801061C0_jp[4]
    );

    gfxprint_locate8x8(printer, 3, 15);
    gfxprint_printf(
        printer,
        RO_STR_80116D50_jp,
        D_801061A0_jp,
        D_801061C0_jp[0],
        D_801061C0_jp[1]
    );

    gfxprint_locate8x8(printer, 3, 16);
    gfxprint_printf(
        printer,
        RO_STR_80116D60_jp,
        D_801061B4_jp
    );
}
