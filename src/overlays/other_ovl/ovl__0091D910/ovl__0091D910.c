#include "global.h"
#include "m_collision_bg.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A55E70_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x3D, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

void func_80A55F04_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    f32 z = fqrand() * 3.5f + 1.0f;
    f32 y = fqrand() * 8.0f + 3.0f;
    s16* angle_p = ct_arg;
    s16 angle = *angle_p + 0x8000 + (s32)(fqrand() * 14563.0f);

    e->timer = (s32)(fqrand() * 10.0f) + 30;

    e->scale.x = e->scale.y = e->scale.z =
        fqrand2() * 0.002f + 0.004f;

    e->position.x += fqrand2() * 10.0f;
    e->position.y += fqrand2() * 10.0f;
    e->position.z += fqrand2() * 10.0f;

    e->offset.x = e->position.y;
    e->offset.y =
        mCoBG_GetBgY_AngleS_FromWpos(NULL, e->position, 0.0f);
    e->offset.y += 3.0f;

    e->velocity.x = sin_s(angle) * z;
    e->velocity.z = cos_s(angle) * z;
    e->velocity.y = y;
    e->acceleration.y = -1.0f;

    e->specific[0] = qrand();
    e->specific[2] = qrand();
    e->specific[1] = qrand() & 0x1FFF;
    e->specific[3] = qrand() & 0x1FFF;
}

void func_80A560F8_jp(EffectInstance* e, Game_Play* play) {
    e->offset.x = e->position.y;
    e->offset.z = e->offset.y;
    e->offset.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, e->position, 0.0f);
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
    e->specific[0] += e->specific[1];
    e->specific[2] += e->specific[3];
    if (e->position.y < e->offset.y && e->offset.y <= e->offset.x && e->velocity.y < 0.0f) {
        e->position.y = e->offset.y;
        e->velocity.x *= 0.6f;
        e->velocity.y *= -0.6f;
        e->velocity.z *= 0.6f;
        e->specific[1] >>= 1;
        e->specific[3] >>= 1;
    }
    if (e->position.y < e->offset.y && e->offset.z <= e->position.y) {
        e->position.x -= e->velocity.x;
        e->position.y -= e->velocity.y;
        e->position.z -= e->velocity.z;
        e->velocity.x *= -0.6f;
        e->velocity.z *= -0.6f;
    }
}

extern Gfx D_60097F8[];
extern void _texture_z_light_fog_prim_xlu(GraphicsContext* gfxCtx);

void func_80A56298_jp(EffectInstance* e, Game_Play* play) {
    u8 alpha =
        (s32)EC->calc_adjust_proc(e->timer, 0, 8, 0.0f, 255.0f);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    OPEN_DISPS(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);
    Matrix_RotateX(e->specific[0], MTXMODE_APPLY);
    Matrix_RotateZ(e->specific[2], MTXMODE_APPLY);
    Matrix_scale(e->scale.x, e->scale.y,
                 e->scale.z, MTXMODE_APPLY);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    255, 255, 200, alpha);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_XLU_DISP++, D_60097F8);

    CLOSE_DISPS(play->state.gfxCtx);
}
