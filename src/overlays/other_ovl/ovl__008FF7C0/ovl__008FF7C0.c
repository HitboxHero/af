#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register visual effect with signed angle, using the native effect ID. */
void func_80A37D20_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x42, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

extern xyz_t D_80A38148_jp;

void func_80A37DB4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    xyz_t offset = D_80A38148_jp;
    f32 x = fqrand2() * 3.0f;
    f32 y = fqrand2() * 3.0f;
    f32 z = fqrand2() * 3.0f;
    xyz_t* velocity;

    e->timer = 40;
    e->specific[0] = *(s16*)ct_arg;
    e->specific[1] = qrand();

    sMath_RotateY(&offset,
                  e->specific[0] * 9.587380191e-05f);

    e->position.x += offset.x + x;
    e->position.y += offset.y + y;
    e->position.z += offset.z + z;

    velocity = &e->velocity;

    EC->random_first_speed_proc(velocity, 0.3f, 30.0f, 0.0f);
    sMath_RotateX(velocity, 0.34906584f);
    sMath_RotateY(velocity,
                  e->specific[0] * 9.587380191e-05f);

    e->acceleration.x = 0.0f;
    e->acceleration.y = 0.0137f;
    e->acceleration.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_neboke_akubi.c:move. Native values retained. */
void func_80A37F4C_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
    e->specific[1] += 0x1000;
}

extern f32 D_FLT_80A38154_jp[];
extern Gfx D_600B1B8[];

void func_80A37FA4_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed = 40 - e->timer;

    e->scale.x = EC->calc_adjust_proc(
        elapsed, 0, 4, 0.0f, D_FLT_80A38154_jp[e->arg0]);

    if (elapsed == 39) {
        e->specific[2] = 200;
        e->scale.x *= 1.2f;
    } else {
        e->specific[2] = 255;
    }

    e->scale.y = e->scale.x;
    e->scale.z = e->scale.x;

    e->scale.x *= 1.0f + 0.2f * sin_s(e->specific[1]);
    e->scale.y *= 1.0f + 0.2f * cos_s(e->specific[1]);

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(
        &play->state, &e->position, &e->scale);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    255, 255, 255, (u8)e->specific[2]);
    gSPDisplayList(POLY_XLU_DISP++, D_600B1B8);

    CLOSE_DISPS(play->state.gfxCtx);
}
