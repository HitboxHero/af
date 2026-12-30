#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_600118C;
extern BaseAnimationR D_6000914;

void func_80A70300_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_600118C),
        Lib_SegmentedToVirtual(&D_6000914),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_stop(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000914), NULL);
    skeletonInfo->frameControl.speed = 0.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void func_80A70394_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* play, u8* data UNUSED) {
    MyRoomClip* clip = common_data.clip.myRoomClip;
    if (clip != NULL) {
        clip->unk_34(this, myRoomActor, play, 1.0f, 10.0f);
    }
}

extern u8 D_6000000[];

void func_80A703DC_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    SkeletonInfoR* skeleton;
    s32 frame = play->state.frameCounter & 1;

    Mtx* matrix;

    OPEN_DISPS(play->state.gfxCtx);

    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPPipeSync(POLY_OPA_DISP++);
    gDPLoadTextureBlockS(POLY_OPA_DISP++, D_6000000 + 0x40,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    gDPPipeSync(POLY_XLU_DISP++);
    gDPLoadTextureBlockS(POLY_XLU_DISP++, D_6000000 + 0x40,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, D_6000000);

    CLOSE_DISPS(play->state.gfxCtx);

    skeleton = &furniture->skeletonInfo;
    matrix = furniture->matrix[frame];
    cKF_Si3_draw_R_SV(play, skeleton,
        matrix, NULL, NULL, NULL);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009305A0/ovl__009305A0/func_80A70750_jp.s")
