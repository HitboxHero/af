#include "global.h"
#include "m_common_data.h"
#include "m_house.h"
#include "m_private.h"

extern void func_80094520_jp(s32);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_80094520_jp.s")

void mHm_ClearAllHomeInfo(void) {
    s32 i;
    for (i = 0; i < PLAYER_NUM; i++) {
        func_80094520_jp(i);
    }
}

void mHm_SetNowHome(void) {
    mHm_hs_c* home = NULL;
    if (common_data.playerNumber < PLAYER_NUM) {
        home = &common_data.save.homes[mHS_get_arrange_idx(common_data.playerNumber)];
    }
    common_data.nowHome = home;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_80094744_jp.s")

/* GameCube mHm_InitHomeInfo: native version only copies the owner ID. */
#define mHm_InitHomeInfo func_800947C0_jp
void mHm_InitHomeInfo(mHm_hs_c* home, s32 player) {
    mPr_CopyPersonalID(&home->ownerID, &common_data.save.saveFilePrivateInfo[player].playerId);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_8009480C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_800949B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_800949D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/func_80094A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_home/mHm_CheckRehouseOrder.s")
