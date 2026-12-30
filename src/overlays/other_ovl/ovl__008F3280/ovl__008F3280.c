#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube equivalent: eGoki_init. Native timing and arguments retained. */
void func_80A2B7E0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5F, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube equivalent: eGoki_ct. Native timing and arguments retained. */
void func_80A2B870_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 95;
    e->scale = ZeroVec;
    e->velocity = ZeroVec;
    e->acceleration = ZeroVec;
    e->velocity.y = 4.5f;
    e->acceleration.y = 0.3f;
    e->specific[0] = 0;
    e->offset.y = 2.0f;
    e->offset.z = 2000.0f;
}

/* GameCube equivalent: eGoki_mv. Native timing and arguments retained. */
void func_80A2B90C_jp(EffectInstance* e, Game_Play* play) {
    if (e->timer > 80) {
        e->scale.x = EC->calc_adjust_proc(
            e->timer, 80, 95, 0.005f, 0.0f);
        e->scale.y = e->scale.z = e->scale.x;
    } else if (e->timer < 30) {
        e->scale.x = EC->calc_adjust_proc(
            e->timer, 0, 30, 0.0f, 0.005f);
        e->scale.y = EC->calc_adjust_proc(
            e->timer, 0, 30, 0.01f, 0.005f);
    }

    if (e->timer < 40) {
        add_calc0(&e->offset.y, 0.06f, 1.0f);
        add_calc0(&e->offset.z, 0.06f, 100.0f);
    }

    xyz_t_add(&e->velocity, &e->acceleration,
              &e->velocity);
    xyz_t_add(&e->position, &e->velocity,
              &e->position);

    e->velocity.y *= 0.65f;
    e->specific[1] += 2000;
    e->offset.x = sin_s(e->specific[1]) * e->offset.y;
    e->specific[0] = (s16)(cos_s(e->specific[1]) *
                           -e->offset.z);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3280/ovl__008F3280/func_80A2BAA8_jp.s")
