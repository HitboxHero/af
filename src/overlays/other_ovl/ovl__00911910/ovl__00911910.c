#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

typedef struct {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
} AnimatedFurnitureActor;
typedef char AnimatedStateOffsetCheck[(offsetof(AnimatedFurnitureActor, state) == 0x72A) ? 1 : -1];
// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_600123C;
extern BaseAnimationR D_60011EC;

void func_80A49E70_jp(FurnitureActor* furniture, u8* data UNUSED) {
    SkeletonInfoR* skeleton = &furniture->skeletonInfo;
    s_xyz* joint = furniture->jointTable;
    s_xyz* morph = furniture->morphTable;
    cKF_SkeletonInfo_R_ct(skeleton, Lib_SegmentedToVirtual(&D_600123C),
        Lib_SegmentedToVirtual(&D_60011EC), joint, morph);
    cKF_SkeletonInfo_R_init_standard_stop(skeleton, Lib_SegmentedToVirtual(&D_60011EC), NULL);
    cKF_SkeletonInfo_R_play(skeleton);
    skeleton->frameControl.speed = 0.0f;
    ((AnimatedFurnitureActor*)furniture)->state = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911910/ovl__00911910/func_80A49F0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911910/ovl__00911910/func_80A4A020_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911910/ovl__00911910/func_80A4A288_jp.s")
