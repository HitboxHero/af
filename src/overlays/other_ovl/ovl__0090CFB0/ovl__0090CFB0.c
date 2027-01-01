#include "global.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "overlays/actors/ovl_My_Room/ac_my_room.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct AnimatedProp {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 frame;
} AnimatedProp;
typedef char AnimatedPropFrameOffset[(offsetof(AnimatedProp, frame) == 0x72A) ? 1 : -1];

extern u8 int_sum_clchest03_hikiura_txt[];
extern u8 D_6000000[];
extern u8 D_60000A0[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
extern u8 cKF_ds_tol_keitai_1_keitai_on1_tbl[];
extern Gfx int_sum_hal_chest02_base_model[];
extern Gfx D_6000FA8[];
extern Gfx D_6001040[];


void func_80A45510_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
    RoomFurnitureEntry* entry = (RoomFurnitureEntry*)furniture;
    xyz_t pos;
    s16 angle;
    s16 frame;
    xyz_t scale;

    frame = (s16)(((AnimatedProp*)furniture)->frame & 1);
    pos = entry->position;
    angle = (s16)(entry->angleY * 0.01745329238f * 10430.37793f);
    scale = entry->scale;

    OPEN_DISPS(play->state.gfxCtx);
    gDPLoadTextureBlockS(POLY_XLU_DISP++, int_sum_clchest03_hikiura_txt,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0, G_TX_MIRROR, G_TX_MIRROR,
        7, 7, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, D_6000000);

    if (frame == 0) {
        gSPSegment(POLY_XLU_DISP++, 8, Lib_SegmentedToVirtual(D_6000000 + 0x60));
        gSPSegment(POLY_XLU_DISP++, 9, Lib_SegmentedToVirtual(D_60000A0));
    } else {
        gSPSegment(POLY_XLU_DISP++, 8, Lib_SegmentedToVirtual(cKF_ds_tol_keitai_1_keitai_off1_tbl));
        gSPSegment(POLY_XLU_DISP++, 9, Lib_SegmentedToVirtual(cKF_ds_tol_keitai_1_keitai_on1_tbl));
    }

    Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
    Matrix_RotateY(angle, MTXMODE_APPLY);
    Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
    Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(POLY_XLU_DISP++, int_sum_hal_chest02_base_model);
    gSPDisplayList(POLY_XLU_DISP++, D_6000FA8);
    gSPDisplayList(POLY_XLU_DISP++, D_6001040);
    CLOSE_DISPS(play->state.gfxCtx);
}

void func_80A458F8_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
    ((AnimatedProp*)furniture)->frame++;
}

void func_80A45918_jp(FurnitureActor* furniture, u8* data) {
    ((AnimatedProp*)furniture)->frame = 0;
}
