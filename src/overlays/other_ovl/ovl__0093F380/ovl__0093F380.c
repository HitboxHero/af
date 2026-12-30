#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_600103C;
extern BaseAnimationR tol_keitai_1_shitaomote1_tex_txt;

void func_80A7F0E0_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_600103C),
        Lib_SegmentedToVirtual(
            &tol_keitai_1_shitaomote1_tex_txt),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(
            &tol_keitai_1_shitaomote1_tex_txt), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093F380/ovl__0093F380/func_80A7F178_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093F380/ovl__0093F380/func_80A7F230_jp.s")

typedef struct {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
} AnimatedFurnitureActor;
typedef char AnimatedStateOffsetCheck[(offsetof(AnimatedFurnitureActor, state) == 0x72A) ? 1 : -1];

void func_80A7F5F0_jp(FurnitureActor* furniture, Actor* room UNUSED, Game_Play* play UNUSED, u8* data UNUSED) {
    SkeletonInfoR* skeleton = &furniture->skeletonInfo;
    cKF_SkeletonInfo_R_play(skeleton);
    skeleton->frameControl.speed = 1.0f;
    ((AnimatedFurnitureActor*)furniture)->state++;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093F380/ovl__0093F380/func_80A7F648_jp.s")
