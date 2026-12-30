#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000BB4;
extern BaseAnimationR cKF_ds_int_sum_hal_chest02_tbl;

void func_80AA94C0_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000BB4),
        Lib_SegmentedToVirtual(
            &cKF_ds_int_sum_hal_chest02_tbl),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(
            &cKF_ds_int_sum_hal_chest02_tbl), NULL);
    skeletonInfo->frameControl.speed = 1.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void func_80AA9558_jp(FurnitureActor* this,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play UNUSED,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;

    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00969630/ovl__00969630/func_80AA95A0_jp.s")

s32 func_80AA96E8_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 1) {
        *dlist = NULL;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00969630/ovl__00969630/func_80AA9708_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00969630/ovl__00969630/func_80AA9928_jp.s")
