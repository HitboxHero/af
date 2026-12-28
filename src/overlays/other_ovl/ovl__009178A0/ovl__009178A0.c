#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_rcp.h"
#include "sys_matrix.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000D6C;
extern BaseAnimationR D_6000878;

void func_80A4FE00_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000D6C),
        Lib_SegmentedToVirtual(&D_6000878),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000878), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 0.0f;
}

void func_80A4FE94_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* game_play, u8* data UNUSED) {
    if (common_data.clip.myRoomClip != NULL) {
        common_data.clip.myRoomClip->unk_34(this, myRoomActor, game_play, 1.0f, 16.0f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009178A0/ovl__009178A0/func_80A4FEDC_jp.s")

void func_80A500F0_jp(FurnitureActor* this UNUSED, u8* data UNUSED) {
}
