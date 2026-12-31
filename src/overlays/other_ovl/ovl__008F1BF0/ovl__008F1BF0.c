#include "global.h"
#include "683030.h"
#include "sys_matrix.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

void func_80A2A150_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x50, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A2A1E0_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 10;
    e->scale = ZeroVec;
    e->specific[0] = qrand();
    e->specific[1] = qrand();
    e->position.y += 50.0f;
}

void func_80A2A254_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 10, 60);

    e->specific[0] += 2700;
    e->specific[1] += 3800;

    if (e->state == 0) {
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 10,
                                 0.015f, 0.0f);
    } else if (e->state == 2) {
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 10,
                                 0.0f, 0.015f);
    } else {
        e->scale.x = e->scale.y = e->scale.z = 0.015f;
    }
}

extern s16 D_80A2A508_jp;
extern Gfx D_6014B58[];
void func_80A2A354_jp(EffectInstance* e, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.z,
                 MTXMODE_APPLY);

    Matrix_push();

    Matrix_rotateXYZ(0, e->specific[0],
                     D_80A2A508_jp, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_XLU_DISP++, D_6014B58);

    Matrix_pull();

    Matrix_rotateXYZ(0, e->specific[1],
                     -D_80A2A508_jp, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_XLU_DISP++, D_6014B58);

    CLOSE_DISPS(play->state.gfxCtx);
}
