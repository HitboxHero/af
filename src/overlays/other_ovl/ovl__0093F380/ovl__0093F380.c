#include "global.h"
#include "gfx.h"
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

Gfx* func_80A7F178_jp(Game_Play* play,
                      u8 r, u8 g, u8 b, u8 a,
                      u8 lod,
                      u8 envR, u8 envG,
                      u8 envB, u8 envA) {
    Gfx* gfx = GRAPH_ALLOC_NO_ALIGN(
        play->state.gfxCtx, sizeof(Gfx) * 4);

    gDPPipeSync(gfx);
    gDPSetPrimColor(gfx + 1, 0, lod, r, g, b, a);
    gDPSetEnvColor(gfx + 2, envR, envG, envB, envA);
    gSPEndDisplayList(gfx + 3);

    return gfx;
}

typedef struct {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
} AnimatedFurnitureActor;
typedef char AnimatedStateOffsetCheck[(offsetof(AnimatedFurnitureActor, state) == 0x72A) ? 1 : -1];

/* Native 68-frame animated alpha table. */
extern u8 D_80A7F660_jp[68];
extern u8 D_6000040[];
extern u8 D_6000000[];

void func_80A7F230_jp(FurnitureActor* furniture,
                      Actor* room UNUSED,
                      Game_Play* play,
                      u8* data UNUSED) {
    Gfx* colors;
    s32 frame = play->state.frameCounter & 1;
    s32 index = ((AnimatedFurnitureActor*)furniture)->state % 68;

    colors = func_80A7F178_jp(
        play, 255, 180, 0,
        D_80A7F660_jp[ABS(index)],
        255, 0, 255, 0, 255);

    OPEN_DISPS(play->state.gfxCtx);

    gDPLoadTextureBlockS(
        POLY_OPA_DISP++, D_6000040,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR | G_TX_WRAP,
        G_TX_MIRROR | G_TX_WRAP,
        7, 7, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    gDPLoadTextureBlockS(
        POLY_XLU_DISP++, D_6000040,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR | G_TX_WRAP,
        G_TX_MIRROR | G_TX_WRAP,
        7, 7, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, D_6000000);

    gSPSegment(POLY_OPA_DISP++, 8, colors);
    gSPSegment(POLY_XLU_DISP++, 8, colors);

    CLOSE_DISPS(play->state.gfxCtx);

    cKF_Si3_draw_R_SV(play, &furniture->skeletonInfo,
                      furniture->matrix[frame],
                      NULL, NULL, NULL);
}

void func_80A7F5F0_jp(FurnitureActor* furniture, Actor* room UNUSED, Game_Play* play UNUSED, u8* data UNUSED) {
    SkeletonInfoR* skeleton = &furniture->skeletonInfo;
    cKF_SkeletonInfo_R_play(skeleton);
    skeleton->frameControl.speed = 1.0f;
    ((AnimatedFurnitureActor*)furniture)->state++;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0093F380/ovl__0093F380/func_80A7F648_jp.s")
