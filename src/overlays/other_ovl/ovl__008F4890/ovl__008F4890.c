#include "global.h"
#include "683030.h"
#include "sys_matrix.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "m_actor.h"
#include "m_player_lib.h"
#include "gfx.h"
#include "m_field_info.h"
#include "m_lib.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"

void func_80A2CDF0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x51, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

extern xyz_t ZeroVec;

void func_80A2CE80_jp(EffectInstance* e,
                      Game_Play* play, void* data) {
    xyz_t* position;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    position = &e->position;

    e->offset = *position;
    *position = player->world.pos;

    e->position.y += 20.0f;
    e->position.x += 10.0f * sin_s(player->world.rot.y);
    e->position.z += 10.0f * cos_s(player->world.rot.y);

    e->acceleration = *position;
    e->scale = ZeroVec;
    e->timer = 18;
    e->specific[0] = 0;
}

void func_80A2CF88_jp(EffectInstance* e, Game_Play* play) {
    e->position.x = EC->calc_adjust_proc(
        e->timer, 4, 18, e->offset.x, e->acceleration.x);
    e->position.y = EC->calc_adjust_proc(
        e->timer, 4, 18, e->offset.y, e->acceleration.y);
    e->position.z = EC->calc_adjust_proc(
        e->timer, 4, 14, e->offset.z, e->acceleration.z);

    add_calc(&e->scale.x, 0.01f, 0.25f, 0.003f, 0.0001f);
    e->scale.y = e->scale.z = e->scale.x;

    if (e->timer >= 6) {
        f32 height = ((f32)e->timer - 7.0f - 4.0f) * -0.4081632793f * ((f32)e->timer - 7.0f - 4.0f) + 20.0f;

        e->position.y += height;
        e->specific[0] += 0x1249;
    } else if (e->timer == 1) {
        e->position.y += 5.0f;
        EC->spawn(1, e->position, e->prio, 0,
                  &play->state, e->item_name, 0, 3);
    }
}

extern Gfx D_4007640[], D_40076E0[];
void func_80A2D158_jp(EffectInstance* e, Game_Play* play) {
    GraphicsContext* __gfxCtx;
    s16 angle = (s16)(sin_s(e->specific[0]) * 5120.0f);

    __gfxCtx = play->state.gfxCtx;

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_RotateZ(angle, MTXMODE_APPLY);
    Matrix_mult(&play->billboardMtxF, MTXMODE_APPLY);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_OPA_DISP++, D_4007640);
    gSPDisplayList(POLY_OPA_DISP++, D_40076E0);

}
