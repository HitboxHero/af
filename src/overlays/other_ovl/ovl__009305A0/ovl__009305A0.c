#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_600118C;
extern BaseAnimationR D_6000914;

void func_80A70300_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_600118C),
        Lib_SegmentedToVirtual(&D_6000914),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000914), NULL);
    skeletonInfo->frameControl.speed = 0.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void func_80A70394_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* play, u8* data UNUSED) {
    MyRoomClip* clip = common_data.clip.myRoomClip;
    if (clip != NULL) {
        clip->unk_34(this, myRoomActor, play, 1.0f, 10.0f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009305A0/ovl__009305A0/func_80A703DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009305A0/ovl__009305A0/func_80A70750_jp.s")
