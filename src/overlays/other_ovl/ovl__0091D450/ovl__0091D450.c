#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A559B0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    s16 count = arg0 > 66 ? 8 : 3;

    while (count--) {
        xyz_t sub_pos = pos;

        sub_pos.x += fqrand2() * 20.0f;
        sub_pos.y += fqrand2() * 20.0f;
        sub_pos.z += fqrand2() * 20.0f;

        EC->spawn(0x3C, sub_pos, prio, 0, &play->state,
                  item_name, 0, 0x4000 | count);
    }

    EC->make(0x64, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A55B80_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 10;

    e->offset.x = EC->calc_adjust_proc(
        e->arg0, 0, 100, 0.01f, 0.03f);

    e->scale.x = e->scale.y = e->scale.z = e->offset.x;
}

/* No per-frame movement is required for this effect. */
void func_80A55BF4_jp(EffectInstance* e, Game_Play* play) {
}

extern Gfx* D_80A55DF0_jp[];
extern void _texture_z_light_fog_prim_xlu(GraphicsContext* gfxCtx);

void func_80A55C04_jp(EffectInstance* e, Game_Play* play) {
    s32 frame = 10 - e->timer;
    s32 model = frame / 3;

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    if (model < 3) {
        Matrix_translate(e->position.x, e->position.y,
                         e->position.z, MTXMODE_NEW);
        Matrix_scale(e->offset.x, e->offset.x,
                     e->offset.x, MTXMODE_APPLY);

        gSPMatrix(POLY_XLU_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                        255, 255, 255, 255);
        gSPDisplayList(POLY_XLU_DISP++, D_80A55DF0_jp[model]);
    }

    if (frame == 3 || frame == 6 || frame == 9) {
        Matrix_translate(e->position.x, e->position.y,
                         e->position.z, MTXMODE_NEW);
        Matrix_scale(e->offset.x, e->offset.x,
                     e->offset.x, MTXMODE_APPLY);

        gSPMatrix(POLY_XLU_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                        255, 255, 255, 120);
        gSPDisplayList(POLY_XLU_DISP++,
                       D_80A55DF0_jp[model - 1]);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}
