#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "gfx.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009066F0/ovl__009066F0/func_80A3EC50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009066F0/ovl__009066F0/func_80A3EC98_jp.s")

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
extern BaseSkeletonR D_600108C;
extern BaseAnimationR D_6001054;

void func_80A3ECC4_jp(FurnitureActor* this,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_600108C),
        Lib_SegmentedToVirtual(&D_6001054),
        jointTable, morphTable);

    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6001054), NULL);

    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
    ((FurnitureAnimationActor*)this)->state = 0;

    if (this->unk_12C != 0) {
        ((FurnitureAnimationActor*)this)->unk_730 = 1.0f;
    } else {
        ((FurnitureAnimationActor*)this)->unk_730 = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009066F0/ovl__009066F0/func_80A3ED84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009066F0/ovl__009066F0/func_80A3EEE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009066F0/ovl__009066F0/func_80A3EFC8_jp.s")
