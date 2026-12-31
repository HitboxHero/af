#include "global.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "gfx.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F710_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3F758_jp.s")

typedef struct {
    FurnitureActor base;
    s16 textureIndex;
    u8 unk_712[0x18];
    s16 state;
    u8 unk_72C[4];
    f32 unk_730;
} FurnitureAnimationActor;
typedef char FurnitureTextureIndexOffsetCheck[(offsetof(FurnitureAnimationActor, textureIndex) == 0x710) ? 1 : -1];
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

extern void* D_80A3FAA0_jp[3];

void func_80A3F9A0_jp(FurnitureActor* this, Actor* myRoomActor,
                      Game_Play* play, u8* data) {
    FurnitureAnimationActor* animation = (FurnitureAnimationActor*)this;
    s32 frame = play->state.frameCounter & 1;
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    Mtx* matrix;
    s32 textureIndex = animation->textureIndex;

    OPEN_DISPS(play->state.gfxCtx);

    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPSegment(POLY_OPA_DISP++, 8,
               Lib_SegmentedToVirtual(D_80A3FAA0_jp[textureIndex]));

    CLOSE_DISPS(play->state.gfxCtx);

    matrix = this->matrix[frame];
    cKF_Si3_draw_R_SV(play, skeletonInfo, matrix, NULL, NULL, NULL);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009071B0/ovl__009071B0/func_80A3FA88_jp.s")
