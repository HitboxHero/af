#include "global.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00908F30/ovl__00908F30/func_80A41490_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00908F30/ovl__00908F30/func_80A414A0_jp.s")

extern u8 D_6000000[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
extern u8* D_80A41860_jp[];
extern Gfx D_6000CE0[];
extern Gfx D_6000E18[];
typedef struct {
    FurnitureActor base;
    s16 unk_710;
} FurnitureActor710;
typedef char FurnitureActor710OffsetCheck[(offsetof(FurnitureActor710, unk_710) == 0x710) ? 1 : -1];

void func_80A41568_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    OPEN_DISPS(play->state.gfxCtx);

    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPLoadTextureBlockS(POLY_OPA_DISP++, D_6000000 + 0x220,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    if (furniture->unk_12C) {
        s32 index = ((FurnitureActor710*)furniture)->unk_710;
        u8* texture = D_80A41860_jp[index];

        gSPSegment(POLY_OPA_DISP++, 8,
                   SEGMENTED_TO_K0(texture));
    } else {
        gSPSegment(POLY_OPA_DISP++, 8,
                   SEGMENTED_TO_K0(
                       cKF_ds_tol_keitai_1_keitai_off1_tbl));
    }

    gSPDisplayList(POLY_OPA_DISP++, D_6000CE0);
    gSPDisplayList(POLY_OPA_DISP++, D_6000E18);

    CLOSE_DISPS(play->state.gfxCtx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00908F30/ovl__00908F30/func_80A41844_jp.s")
