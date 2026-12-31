#include "global.h"
#include "m_rcp.h"
#include "m_debug.h"
#include "m_collision_bg.h"
#include "m_time.h"
typedef struct FootprintArgs {
    s16 attr;
    s16 angle;
} FootprintArgs;
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A3B9C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    FootprintArgs data;

    data.attr = arg0;
    data.angle = angle;

    EC->make(0x2C, pos, NULL, play, &data,
             item_name, prio, arg0, arg1);
}

extern xyz_t D_FLT_80A3C058_jp[3];
void func_80A3BA60_jp(xyz_t* pos, xyz_t effect_pos, s32 area) {
    pos->x = D_FLT_80A3C058_jp[area].x + effect_pos.x;
    pos->y = D_FLT_80A3C058_jp[area].y + effect_pos.y;
    pos->z = D_FLT_80A3C058_jp[area].z + effect_pos.z;
}

extern s_xyz D_80A3C07C_jp;

void func_80A3BAC0_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    FootprintArgs* data = ct_arg;

    if (common_data.time.season == mTM_SEASON_WINTER ||
        data->attr == mCoBG_ATTRIBUTE_SAND ||
        data->attr == mCoBG_ATTRIBUTE_WAVE) {
        if (data->attr == mCoBG_ATTRIBUTE_GRASS0 ||
            data->attr == mCoBG_ATTRIBUTE_GRASS1 ||
            data->attr == mCoBG_ATTRIBUTE_GRASS2 ||
            data->attr == mCoBG_ATTRIBUTE_GRASS3 ||
            data->attr == mCoBG_ATTRIBUTE_SAND ||
            data->attr == mCoBG_ATTRIBUTE_WAVE) {
            s32 i;
            s32 sum_angle_x = 0;
            s32 sum_angle_y = 0;
            s32 sum_angle_z = 0;

            e->position.y =
                mCoBG_GetShadowBgY_AngleS_FromWpos(
                    NULL, e->position, 0.0f) + 2.0f;
            e->specific[2] = data->angle;

            for (i = 0; i < 3; i++) {
                xyz_t pos;
                s_xyz ground_angle = D_80A3C07C_jp;

                func_80A3BA60_jp(&pos, e->position, i);
                mCoBG_GetBgY_AngleS_FromWpos(
                    &ground_angle, pos, 0.0f);

                sum_angle_x += ground_angle.x;
                sum_angle_y += ground_angle.y;
                sum_angle_z += ground_angle.z;
            }

            e->specific[0] = sum_angle_x / 3;
            e->specific[1] = sum_angle_z / 3;

            if (data->attr == mCoBG_ATTRIBUTE_SAND ||
                data->attr == mCoBG_ATTRIBUTE_WAVE) {
                e->specific[3] = 1;

                if (data->attr == mCoBG_ATTRIBUTE_WAVE) {
                    EC->spawn(0x45, e->position, e->prio, 0,
                              &play->state, e->item_name, 2, 0);
                }
            } else {
                e->specific[3] = 0;
            }

            e->timer = 80;
            return;
        }
    }

    e->timer = 0;
}

void func_80A3BDB8_jp(EffectInstance* e, Game_Play* play) {
    if (e->arg0 == 11 && e->timer == 75) {
        EC->spawn(0x45, e->position, e->prio, 0,
                  &play->state, e->item_name, 2, 0);
    }
}

extern Gfx D_600DA48[];

void func_80A3BE60_jp(EffectInstance* e, Game_Play* play) {
    s16 timer = 80 - e->timer;
    u8 alpha = (s32)EC->calc_adjust_proc(
        timer, 59, 79, 150.0f, 0.0f);

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);
    Matrix_RotateX(e->specific[0], MTXMODE_APPLY);
    Matrix_RotateY(e->specific[2], MTXMODE_APPLY);
    Matrix_RotateZ(e->specific[1], MTXMODE_APPLY);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * 0.005f, (MYKREG(20) * 0.01f + 1.0f) * 0.005f, 0.0075f, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (e->specific[3]) {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        70, 50, 50, alpha);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        0, 50, 100, alpha);
    }

    gDPSetEnvColor(POLY_XLU_DISP++, 255, 255, 255, 255);
    gSPDisplayList(POLY_XLU_DISP++, D_600DA48);

    CLOSE_DISPS(play->state.gfxCtx);
}
