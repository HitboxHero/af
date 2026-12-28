#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_rcp.h"
#include "sys_matrix.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000F5C;
extern BaseAnimationR D_60008AC;

void func_80AA8C60_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000F5C),
        Lib_SegmentedToVirtual(&D_60008AC),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60008AC), NULL);
    skeletonInfo->frameControl.speed = 0.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void func_80AA8CF4_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* game_play, u8* data UNUSED) {
    if (common_data.clip.myRoomClip != NULL) {
        common_data.clip.myRoomClip->unk_34(this, myRoomActor, game_play, 1.0f, 10.0f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00968DD0/ovl__00968DD0/func_80AA8D3C_jp.s")

void func_80AA8F50_jp(FurnitureActor* this UNUSED, u8* data UNUSED) {
}
