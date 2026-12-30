#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6001084;
extern BaseAnimationR D_600086C;

void func_80A45040_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6001084),
        Lib_SegmentedToVirtual(&D_600086C),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_600086C), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0090CAE0/ovl__0090CAE0/func_80A450D4_jp.s")

extern u8 D_6000000[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];

void func_80A45178_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    s32 frame = play->state.frameCounter & 1;

    OPEN_DISPS(play->state.gfxCtx);
    gDPLoadTextureBlockS(POLY_OPA_DISP++,
        cKF_ds_tol_keitai_1_keitai_off1_tbl,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);
    CLOSE_DISPS(play->state.gfxCtx);

    cKF_Si3_draw_R_SV(play, &furniture->skeletonInfo,
        furniture->matrix[frame], NULL, NULL, furniture);
}
