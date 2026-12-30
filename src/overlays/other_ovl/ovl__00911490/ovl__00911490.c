#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000DD0;
extern BaseAnimationR D_60008D4;

void func_80A499F0_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000DD0),
        Lib_SegmentedToVirtual(&D_60008D4),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60008D4), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911490/ovl__00911490/func_80A49A88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911490/ovl__00911490/func_80A49B50_jp.s")
