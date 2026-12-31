#include "global.h"
#include "ef_effect_overlay.h"

void func_80A3B1A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x60, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A3B230_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    f32 speed;

    e->specific[0] = e->arg0 / 3;
    e->specific[1] = e->arg0 % 3;
    e->timer = 30;

    speed = fqrand() + 6.0f;

    if (e->arg1 == 2 || e->arg1 == 3 || e->arg1 == 1) {
        speed *= 1.5f;
    }

    EC->random_first_speed_proc(&e->velocity,
                                speed, 32.0f, 32.0f);

    e->acceleration.x = 0.0f;
    e->acceleration.y = -e->velocity.y * 0.1f;
    e->acceleration.z = 0.0f;

    e->offset = ZeroVec;

    e->specific[4] = qrand();
    e->specific[2] = qrand();
    e->specific[3] = qrand();
    e->specific[5] = 0;

    e->scale.x = e->scale.y = e->scale.z = 0.009f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B388_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B474_jp.s")
