#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_rcp.h"
#include "sys_matrix.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_60011B0;
extern BaseAnimationR D_60009D0;

void func_80A7D460_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60011B0),
        Lib_SegmentedToVirtual(&D_60009D0),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60009D0), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093D700/ovl__0093D700/func_80A7D4F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093D700/ovl__0093D700/func_80A7D598_jp.s")
