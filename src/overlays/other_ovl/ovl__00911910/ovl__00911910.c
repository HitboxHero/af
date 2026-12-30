#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

typedef struct {
    FurnitureActor base;
    s16 unk_710;
    u8 unk_712[0x18];
    s16 state;
} AnimatedFurnitureActor;
typedef char AnimatedIndexOffsetCheck[(offsetof(AnimatedFurnitureActor, unk_710) == 0x710) ? 1 : -1];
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

extern u8 D_6000000[];
extern u8* D_80A4A2A0_jp[];
extern u8 D_80A4A2A8_jp[];

void func_80A4A020_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    SkeletonInfoR* skeleton;
    s32 frame = play->state.frameCounter & 1;
    Mtx* matrix;
    GraphicsContext* gfx;
    s32 index = ((AnimatedFurnitureActor*)furniture)->unk_710;
    OPEN_DISPS(play->state.gfxCtx);
    gfx = __gfxCtx;
    gSPMatrix(gfx->polyOpa.p++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPLoadTextureBlockS(gfx->polyOpa.p++, D_6000000 + 0x228,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(gfx->polyOpa.p++, 15,
                      D_6000000 + 8);

    gSPSegment(gfx->polyOpa.p++, 8,
        Lib_SegmentedToVirtual(
            D_80A4A2A0_jp[D_80A4A2A8_jp[index]]));

    CLOSE_DISPS(play->state.gfxCtx);

    skeleton = &furniture->skeletonInfo;
    matrix = furniture->matrix[frame];
    cKF_Si3_draw_R_SV(play, skeleton,
        matrix, NULL, NULL, NULL);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911910/ovl__00911910/func_80A4A288_jp.s")
