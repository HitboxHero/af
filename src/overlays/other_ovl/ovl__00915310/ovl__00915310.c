#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

typedef struct {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
    s16 unk_72C;
} AnimatedFurnitureActor;
typedef char AnimatedStateOffsetCheck[(offsetof(AnimatedFurnitureActor, state) == 0x72A) ? 1 : -1];
// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000E14;
extern BaseAnimationR D_6000860;

void func_80A4D870_jp(FurnitureActor* furniture, u8* data UNUSED) {
    SkeletonInfoR* skeleton = &furniture->skeletonInfo;
    s_xyz* joint = furniture->jointTable;
    s_xyz* morph = furniture->morphTable;
    AnimatedFurnitureActor* animated = (AnimatedFurnitureActor*)furniture;
    cKF_SkeletonInfo_R_ct(skeleton, Lib_SegmentedToVirtual(&D_6000E14),
        Lib_SegmentedToVirtual(&D_6000860), joint, morph);
    cKF_SkeletonInfo_R_init_standard_repeat(skeleton, Lib_SegmentedToVirtual(&D_6000860), NULL);
    skeleton->frameControl.currentFrame = 16.0f;
    cKF_SkeletonInfo_R_play(skeleton);
    skeleton->frameControl.speed = 1.0f;
    animated->state = 0;
    if (furniture->unk_12C != 0) {
        animated->unk_72C = 0;
    } else {
        animated->unk_72C = 1;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00915310/ovl__00915310/func_80A4D934_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00915310/ovl__00915310/func_80A4DB24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00915310/ovl__00915310/func_80A4DD38_jp.s")
