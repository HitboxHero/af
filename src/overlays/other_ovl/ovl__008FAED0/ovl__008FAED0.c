#include "global.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A33430_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5E, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

void func_80A334C4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 8;

    if (e->arg0 == 1) {
        e->scale.x = e->scale.y = e->scale.z = 0.01f;
    } else {
        e->scale = ZeroVec;
    }

    e->specific[0] = *(s16*)ct_arg;
}

extern s16 D_80A33918_jp[3];
extern s16 D_80A33920_jp[3];

void func_80A33524_jp(EffectInstance* e, Game_Play* play) {
    s32 i;

    EC->set_continious_env_proc(e, 8, 60);

    if (e->state == 0 && e->arg0 != 1) {
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 8,
                                 0.01f, 0.0f);

        if ((s16)(e->timer & 3) == 0) {
            for (i = 0; i < 3; i++) {
                xyz_t pos = e->position;
                s16 angle = D_80A33918_jp[i];

                if ((e->timer & 7) == 0) {
                    angle += 0x8000;
                }

                EC->spawn(0x55, pos, e->prio, angle,
                          &play->state, e->item_name,
                          e->arg0, -0x7FF9);
            }
        }
    } else if (e->state == 2) {
        f32 scale = 0.01f;
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 12,
                                 0.0f, scale);

        if ((s16)(e->timer & 3) == 0 && e->timer > 4) {
            for (i = 0; i < 3; i++) {
                xyz_t pos = e->position;
                s16 angle = D_80A33920_jp[i];

                if ((e->timer & 7) == 0) {
                    angle += 0x8000;
                }

                EC->spawn(0x55, pos, e->prio, angle,
                          &play->state, e->item_name,
                          e->arg0, -0x7FF9);
            }
        }
    } else {
        e->scale.x = e->scale.y = e->scale.z = 0.01f;
    }
}

extern Gfx D_600F2D8[];
void func_80A337FC_jp(EffectInstance* e, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_XLU_DISP++, D_600F2D8);

    CLOSE_DISPS(play->state.gfxCtx);
}
