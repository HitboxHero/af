#include "global.h"
#include "m_time.h"
#include "m_collision_bg.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A52830_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x36, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

void func_80A528C4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    s16 angle = *(s16*)ct_arg;
    s_xyz ground_angle;

    if ((common_data.time.season == mTM_SEASON_WINTER &&
         (e->arg0 == mCoBG_ATTRIBUTE_GRASS0 ||
          e->arg0 == mCoBG_ATTRIBUTE_GRASS1 ||
          e->arg0 == mCoBG_ATTRIBUTE_GRASS2 ||
          e->arg0 == mCoBG_ATTRIBUTE_GRASS3)) ||
        e->arg0 == mCoBG_ATTRIBUTE_SAND ||
        e->arg0 == mCoBG_ATTRIBUTE_WAVE) {
        e->scale.x = e->scale.y = e->scale.z = 0.016f;

        e->position.y = mCoBG_GetBgY_AngleS_FromWpos(
            &ground_angle, e->position, 0.0f);
        e->position.y += 0.6f;

        e->position.x += sin_s(angle) * 7.0f;
        e->position.z += cos_s(angle) * 7.0f;

        if (ground_angle.x != 0 || ground_angle.z != 0) {
            e->position.y +=
                7.0f *
                    (-(sin_s(ground_angle.x) /
                       cos_s(ground_angle.x)) *
                         cos_s(angle) +
                     (sin_s(ground_angle.z) /
                      cos_s(ground_angle.z)) *
                         sin_s(angle)) +
                1.4f;
        }

        e->specific[1] = angle;
        e->specific[0] = ground_angle.x;
        e->specific[2] = ground_angle.z;
        e->specific[4] = 0;

        if (e->arg0 == mCoBG_ATTRIBUTE_SAND ||
            e->arg0 == mCoBG_ATTRIBUTE_WAVE) {
            e->timer = 300;
            e->specific[3] = 1;
        } else {
            e->timer = 400;
            e->specific[3] = 0;
        }
    } else {
        e->timer = 0;
    }
}

void func_80A52AD4_jp(EffectInstance* e, Game_Play* play) {
    u16* fg = mFI_GetUnitFG(e->position);

    if (e->scale.x < 0.021f) {
        e->scale.x += 0.001f;
        e->scale.z = e->scale.x;
    }

    if (e->specific[4] != 1 && fg != NULL &&
        ((*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D)) {
        e->specific[4] = 1;
    }

    if (e->specific[4] == 1 && e->timer >= 35) {
        e->timer -= 35;
    }
}

extern Gfx D_600D878[];

void func_80A52BAC_jp(EffectInstance* e, Game_Play* play) {
    s16 counter = 400 - e->timer;
    u8 alpha;

    if (e->specific[3] != 0) {
        alpha = (s32)EC->calc_adjust_proc(
            counter, 180, 300, 150.0f, 0.0f);
    } else {
        alpha = (s32)EC->calc_adjust_proc(
            counter, 250, 399, 150.0f, 0.0f);
    }

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_scale(e->scale.x, e->scale.y, e->scale.z,
                 MTXMODE_APPLY);

    Matrix_RotateZ(e->specific[2], MTXMODE_APPLY);
    Matrix_RotateX(e->specific[0], MTXMODE_APPLY);
    Matrix_RotateY(e->specific[1], MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (e->specific[3] != 0) {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        70, 50, 50, alpha);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        0, 50, 100, alpha);
    }

    gSPDisplayList(POLY_XLU_DISP++, D_600D878);

    CLOSE_DISPS(play->state.gfxCtx);
}
