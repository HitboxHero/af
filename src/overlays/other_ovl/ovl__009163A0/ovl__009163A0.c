#include "global.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_matrix.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

/* Native callback has no lifecycle work for this static room object. */
void func_80A4E900_jp(FurnitureActor* furniture, u8* data) {
}

/* Native callback has no lifecycle work for this static room object. */
void func_80A4E910_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
}

extern u8 D_6000000[];
extern u8 D_6000420[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
extern Gfx int_sum_hal_chest02_base_model[];

void func_80A4E928_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    OPEN_DISPS(play->state.gfxCtx);

    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPLoadTextureBlockS(POLY_OPA_DISP++, D_6000420,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    if (furniture->unk_12C) {
        gSPSegment(POLY_OPA_DISP++, 8,
                   Lib_SegmentedToVirtual(D_6000000 + 0x220));
    } else {
        gSPSegment(POLY_OPA_DISP++, 8,
                   Lib_SegmentedToVirtual(
                       cKF_ds_tol_keitai_1_keitai_off1_tbl));
    }

    gSPDisplayList(POLY_OPA_DISP++, int_sum_hal_chest02_base_model);

    CLOSE_DISPS(play->state.gfxCtx);
}

/* Native callback has no lifecycle work for this static room object. */
void func_80A4EBA0_jp(FurnitureActor* furniture, u8* data) {
}
