#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095E750/ovl__0095E750/func_80A9E4E0_jp.s")

s32 func_80A9E684_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 2) {
        *dlist = NULL;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095E750/ovl__0095E750/func_80A9E6A4_jp.s")

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000E74;
extern BaseAnimationR D_60008A4;

void func_80A9E890_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000E74),
        Lib_SegmentedToVirtual(&D_60008A4),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60008A4), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

void func_80A9E928_jp(FurnitureActor* this,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play UNUSED,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;

    cKF_SkeletonInfo_R_play(skeletonInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095E750/ovl__0095E750/func_80A9E95C_jp.s")
