#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6001044;
extern BaseAnimationR tol_umb_03_tuka_tex_txt;

void func_80AA2DE0_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6001044),
        Lib_SegmentedToVirtual(&tol_umb_03_tuka_tex_txt),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&tol_umb_03_tuka_tex_txt),
        NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00963030/ovl__00963030/func_80AA2E78_jp.s")

extern u8 D_6000000[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
extern u8* D_80AA31E0_jp[];
extern u8 int_sum_clchest03_hikiura_txt[];

void func_80AA2EE4_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    SkeletonInfoR* skeleton;
    s32 frame = play->state.frameCounter & 1;

    Mtx* matrix;

    OPEN_DISPS(play->state.gfxCtx);
    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPLoadTextureBlockS(POLY_OPA_DISP++,
        int_sum_clchest03_hikiura_txt,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    if (furniture->unk_12C) {
        s32 index = ((u32)play->state.frameCounter / 12) & 1;
        gSPSegment(POLY_OPA_DISP++, 8,
                   SEGMENTED_TO_K0(D_80AA31E0_jp[index]));
    } else {
        gSPSegment(POLY_OPA_DISP++, 8,
                   SEGMENTED_TO_K0(
                       cKF_ds_tol_keitai_1_keitai_off1_tbl));
    }

    CLOSE_DISPS(play->state.gfxCtx);

    skeleton = &furniture->skeletonInfo;
    matrix = furniture->matrix[frame];
    cKF_Si3_draw_R_SV(play, skeleton,
        matrix, NULL, NULL, NULL);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00963030/ovl__00963030/func_80AA31D0_jp.s")
