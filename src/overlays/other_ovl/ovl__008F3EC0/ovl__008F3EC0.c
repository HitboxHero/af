#include "global.h"
#include "ef_effect_overlay.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "683030.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3EC0/ovl__008F3EC0/func_80A2C420_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3EC0/ovl__008F3EC0/func_80A2C524_jp.s")

/* Native movement callback is empty. */
void func_80A2C560_jp(EffectInstance* e, Game_Play* play) {
}

extern f32 D_FLT_80A2C704_jp[][2];
extern Gfx D_6008D38[];

/* GameCube eKT_dw, native 36-frame exclamation-mark renderer. */
void func_80A2C570_jp(EffectInstance* e, Game_Play* play) {
    s16 timer = 36 - e->timer;
    u8 alpha = (s32)EC->calc_adjust_proc(timer, 32, 36, 255.0f, 0.0f);

    if (timer > 25) {
        timer = 25;
    }

    e->scale.x = D_FLT_80A2C704_jp[timer][0] * 0.008f;
    e->scale.y = D_FLT_80A2C704_jp[timer][1] * 0.008f;
    e->scale.z = (f32)0.008;

    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    EC->auto_matrix_xlu_offset_proc(&play->state, &e->position, &e->scale, &e->offset);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128, 255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_6008D38);
    CLOSE_DISPS(play->state.gfxCtx);
}
