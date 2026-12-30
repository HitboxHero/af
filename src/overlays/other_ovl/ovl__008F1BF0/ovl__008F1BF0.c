#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

void func_80A2A150_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x50, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A2A1E0_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 10;
    e->scale = ZeroVec;
    e->specific[0] = qrand();
    e->specific[1] = qrand();
    e->position.y += 50.0f;
}

void func_80A2A254_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 10, 60);

    e->specific[0] += 2700;
    e->specific[1] += 3800;

    if (e->state == 0) {
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 10,
                                 0.015f, 0.0f);
    } else if (e->state == 2) {
        e->scale.x = e->scale.y = e->scale.z =
            EC->calc_adjust_proc(e->timer, 0, 10,
                                 0.0f, 0.015f);
    } else {
        e->scale.x = e->scale.y = e->scale.z = 0.015f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1BF0/ovl__008F1BF0/func_80A2A354_jp.s")
