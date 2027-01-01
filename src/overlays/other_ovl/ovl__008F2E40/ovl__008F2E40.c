#include "global.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

extern xyz_t D_80A2B698_jp;

void func_80A2B3A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset = D_80A2B698_jp;

    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;

    EC->make(0x06, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_gimonhu.c:constructor. Native values retained. */
void func_80A2B494_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 36;
    e->offset.x = e->offset.y = e->offset.z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2E40/ovl__008F2E40/func_80A2B4BC_jp.s")

/* GameCube visual-effect counterpart; native timing and graphics retained. */
extern f32 D_FLT_80A2B6A4_jp[][2];
extern Gfx D_6004E28[];

void func_80A2B504_jp(EffectInstance* e, Game_Play* play) {
    s16 frame = 36 - e->timer;
    u8 alpha = (u8)(s32)EC->calc_adjust_proc(frame, 32, 36, 255.0f, 0.0f);

    if (frame >= 26) {
        frame = 25;
    }
    e->scale.x = D_FLT_80A2B6A4_jp[frame][0] * 0.008f;
    e->scale.y = D_FLT_80A2B6A4_jp[frame][1] * 0.008f;
    e->scale.z = (f32)0.008;

    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    EC->auto_matrix_xlu_offset_proc(&play->state, &e->position, &e->scale, &e->offset);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128, 255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_6004E28);
    CLOSE_DISPS(play->state.gfxCtx);
}
