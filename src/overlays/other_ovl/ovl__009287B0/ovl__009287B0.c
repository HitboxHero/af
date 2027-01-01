#include "global.h"
#include "m_collision_bg.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"

void func_80A68510_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x49, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A685A0_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    f32 speed = 10.0f;
    e->scale.x = 0.0015f;
    e->scale.y = 0.0015f;
    e->scale.z = 0.0015f;

    e->specific[0] =
        (s16)(sin_s(0x3500) * (speed + speed) / 3.0f + 2.0f);

    e->acceleration.x = fqrand() * speed;
    e->acceleration.z = fqrand() * speed;

    e->timer = e->specific[0];
}

extern u32 func_80070D28_jp(xyz_t pos, s8* cantDig);
extern s32 func_8007620C_jp(u32 attribute);

void func_80A6864C_jp(EffectInstance* e, Game_Play* play) {
    u32 attribute = func_80070D28_jp(e->velocity, NULL);
    f32 height;

    if (func_8007620C_jp(attribute)) {
        height = mCoBG_GetWaterHeight_File(
            e->velocity, "../ef_turi_suiteki.c", 126);

        if (e->velocity.y <= height &&
            height < e->position.y + 10.0f) {
            if (e->timer == 1) {
                EC->spawn(0x45, e->velocity, 1, 0,
                          &play->state, 0, 3, 0);
            }
        }
    }
}

extern Gfx D_6014378[];

/* GameCube eTS_dw; native trajectory uses speed 10 and gravity 3. */
void func_80A68780_jp(EffectInstance* e, Game_Play* play) {
    xyz_t scale = e->scale;
    f32 remain = e->specific[0] - e->timer;
    s32 angle;
    f32 gravity = 3.0f;
    f32 angleF;
    f32 speed = 10.0f;

    if (e->arg1 != 0) {
        angleF = (f32)e->arg0 * 360.0f / (f32)e->arg1;
    } else {
        angleF = 0.0f;
    }

    angle = (s16)(angleF * 182.0444489f);
    e->velocity.x = e->acceleration.x * remain * cos_s(0x3500) * sin_s(angle) + e->position.x;
    e->velocity.z = e->acceleration.z * remain * cos_s(0x3500) * cos_s(angle) + e->position.z;
    e->velocity.y = sin_s(0x3500) * (speed * remain) + e->position.y - (0.5f * gravity) * remain * remain;

    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->velocity.x, e->velocity.y, e->velocity.z, MTXMODE_NEW);
    Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(POLY_XLU_DISP++, D_6014378);
    CLOSE_DISPS(play->state.gfxCtx);
}
