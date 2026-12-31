#include "global.h"
#include "m_collision_bg.h"
#include "m_time.h"
#include "m_rcp.h"

typedef struct FootprintArgs {
    s16 attr;
    s16 angle;
} FootprintArgs;
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A58C40_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    FootprintArgs data;

    data.attr = arg0;
    data.angle = angle;

    pos.x += 6.0f * sin_s(angle);
    pos.z += 6.0f * cos_s(angle);

    EC->make(0x43, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

extern xyz_t D_FLT_80A591E8_jp[3];

void func_80A58D1C_jp(xyz_t* pos, xyz_t effect_pos,
                      s32 area) {
    pos->x = D_FLT_80A591E8_jp[area].x + effect_pos.x;
    pos->y = D_FLT_80A591E8_jp[area].y + effect_pos.y;
    pos->z = D_FLT_80A591E8_jp[area].z + effect_pos.z;
}

extern s_xyz D_80A5920C_jp;

void func_80A58D7C_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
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
            e->position.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, e->position, 0.0f) + 2.0f;
            e->specific[2] = data->angle;

            for (i = 0; i < 3; i++) {
                xyz_t pos;
                s_xyz ground_angle = D_80A5920C_jp;
                func_80A58D1C_jp(&pos, e->position, i);
                mCoBG_GetBgY_AngleS_FromWpos(&ground_angle, pos, 0.0f);
                sum_angle_x += ground_angle.x;
                sum_angle_y += ground_angle.y;
                sum_angle_z += ground_angle.z;
            }
            e->specific[0] = sum_angle_x / 3;
            e->specific[1] = sum_angle_z / 3;
            if (data->attr == mCoBG_ATTRIBUTE_SAND || data->attr == mCoBG_ATTRIBUTE_WAVE) {
                e->specific[3] = 1;
            } else {
                e->specific[3] = 0;
            }
            e->timer = 80;
            return;
        }
    }
    e->timer = 0;
}

/* This native footprint has no per-frame movement callback. */
void func_80A58FF8_jp(EffectInstance* e, Game_Play* play) {
}

extern Gfx D_600DD68[];
void func_80A59008_jp(EffectInstance* e, Game_Play* play) {
    s16 timer = 80 - e->timer;
    f32 scale = EC->calc_adjust_proc(timer, 1, 4, 0.006000000052f, 0.008f);
    u8 alpha = (s32)EC->calc_adjust_proc(timer, 59, 79, 150.0f, 0.0f);
    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y, e->position.z, MTXMODE_NEW);
    Matrix_RotateX(e->specific[0], MTXMODE_APPLY);
    Matrix_RotateY(e->specific[2], MTXMODE_APPLY);
    Matrix_RotateZ(e->specific[1], MTXMODE_APPLY);
    Matrix_scale(scale, 0.008f, scale, MTXMODE_APPLY);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx),
        G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    if (e->specific[3]) {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255, 70, 50, 50, alpha);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255, 0, 50, 100, alpha);
    }
    gSPDisplayList(POLY_XLU_DISP++, D_600DD68);
    CLOSE_DISPS(play->state.gfxCtx);
}
