#include "global.h"
#include "m_house.h"
#include "m_common_data.h"
#include "m_private.h"

extern void func_800947C0_jp(mHm_hs_c*, s32);

void mHS_house_init(void) {
    common_data.save.houseArrangement = 0xE4;
}

s32 mHS_get_arrange_idx(s32 player) {
    u32 arrangement = common_data.save.houseArrangement;
    return (arrangement >> (player * 2)) & 3;
}

/* Established GameCube name; native linker symbol retained. */
#define mHS_get_pl_no func_80094C10_jp
s32 mHS_get_pl_no(s32 house) {
    s32 player;
    u32 arrangement = common_data.save.houseArrangement;
    for (player = 0; player < PLAYER_NUM; player++) {
        if ((arrangement & 3) == house) {
            break;
        }
        arrangement >>= 2;
    }
    return player;
}

s32 func_80094C44_jp(s32 player) {
    s32 result = FALSE;
    s32 house = mHS_get_arrange_idx(player);
    if (!mPr_NullCheckPersonalID(&common_data.save.homes[house].ownerID)) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_house/func_80094CAC_jp.s")
