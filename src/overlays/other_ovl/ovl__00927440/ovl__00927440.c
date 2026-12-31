#include "global.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A671A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x45, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

void func_80A67234_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    s16 angle = *(s16*)ct_arg;
    e->specific[2] = angle;

    switch (e->arg0) {
        case 0:
            e->velocity.x = 0.036f;
            break;
        case 1:
            e->velocity.x = 0.032f;
            break;
        case 2:
            e->velocity.x = 0.024f;
            break;
        case 3:
            e->velocity.x = 0.020f;
            break;
        case 4:
            e->velocity.x = 0.014f;
            break;
        default:
            e->velocity.x =
                (e->arg1 / 100.0f) * 0.06f + 0.02f;
            break;
    }

    if (e->velocity.x > 0.03f) {
        e->specific[0] = 200;
    } else {
        e->specific[0] = 150;
    }

    if (e->arg0 != 4) {
        e->timer = 16;
        e->scale.x = 0.001f;
        e->velocity.y = 0.25f;
        e->velocity.z = 0.0625f;
        e->specific[1] = e->specific[0] / 15;
    } else {
        e->timer = 26;
        e->scale.x = 0.003f;
        e->velocity.y = 0.7f;
        e->velocity.z = 1.0f / 26.0f;
        e->specific[1] = e->specific[0] / 25;
    }

    e->scale.y = e->scale.x;
    e->scale.z = e->scale.x;
}

void func_80A673BC_jp(EffectInstance* e, Game_Play* play) {
    add_calc2(&e->scale.x, e->velocity.x,
              e->velocity.z, 0.01f);

    chase_s(&e->specific[0], 0, e->specific[1]);

    e->scale.y = e->scale.x;
    e->scale.z = e->scale.x;

    e->position.x += e->velocity.y * sin_s(e->specific[2]);
    e->position.z += e->velocity.y * cos_s(e->specific[2]);
}

extern Gfx D_6012748[];

void func_80A6744C_jp(EffectInstance* e, Game_Play* play) {
    xyz_t scale = e->scale;

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x,
                     e->position.y,
                     e->position.z,
                     MTXMODE_NEW);

    Matrix_scale(scale.x, scale.y, scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    255, 255, 255, e->specific[0]);

    gSPDisplayList(POLY_XLU_DISP++, D_6012748);

    CLOSE_DISPS(play->state.gfxCtx);
}
