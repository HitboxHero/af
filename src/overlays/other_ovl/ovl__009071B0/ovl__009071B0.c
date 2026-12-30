#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "gfx.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F710_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F758_jp.s")

typedef struct {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
    u8 unk_72C[4];
    f32 unk_730;
} FurnitureAnimationActor;
typedef char FurnitureStateOffsetCheck[(offsetof(FurnitureAnimationActor, state) == 0x72A) ? 1 : -1];
typedef char FurnitureValueOffsetCheck[(offsetof(FurnitureAnimationActor, unk_730) == 0x730) ? 1 : -1];
// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_60010B4;
extern BaseAnimationR D_6001064;

void func_80A3F784_jp(FurnitureActor* this,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60010B4),
        Lib_SegmentedToVirtual(&D_6001064),
        jointTable, morphTable);

    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6001064), NULL);

    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
    ((FurnitureAnimationActor*)this)->state = 0;

    if (this->unk_12C != 0) {
        ((FurnitureAnimationActor*)this)->unk_730 = 1.0f;
    } else {
        ((FurnitureAnimationActor*)this)->unk_730 = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F844_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F9A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3FA88_jp.s")
