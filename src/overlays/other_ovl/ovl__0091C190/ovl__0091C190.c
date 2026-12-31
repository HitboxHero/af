#include "global.h"
#include "m_rcp.h"
#include "m_debug.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A546F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    if (arg0 != 1) {
        pos.x += -13.0f * sin_s(angle);
        pos.z += -13.0f * cos_s(angle);
        pos.y += 2.0f;
    } else {
        pos.x += 10.0f * sin_s(angle);
        pos.z += 10.0f * cos_s(angle);
        pos.y += 2.0f;
    }

    EC->make(0x3A, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A5483C_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 5;

    if (e->arg0 != 2) {
        e->offset.x = 0.0126f;
    } else {
        e->offset.x = (e->arg1 * 0.01f) * 0.02f + 0.01f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C190/ovl__0091C190/func_80A548A0_jp.s")

extern Gfx D_6009CB8[];

void func_80A54980_jp(EffectInstance* e, Game_Play* play) {
    u8 alpha = (s32)EC->calc_adjust_proc(
        e->timer, 0, 3, 50.0f, 155.0f);

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);
    Matrix_scale(e->scale.x, e->scale.y,
                 e->scale.z, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    0, 255, 255, alpha);
    gDPSetEnvColor(POLY_XLU_DISP++, 255, 255, 255, 255);
    gSPDisplayList(POLY_XLU_DISP++, D_6009CB8);

    CLOSE_DISPS(play->state.gfxCtx);
}
