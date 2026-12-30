#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A306A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x58, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8140/ovl__008F8140/func_80A30734_jp.s")

void func_80A3081C_jp(EffectInstance* e, Game_Play* play) {
    if (e->timer < 34) {
        xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
        xyz_t_add(&e->position, &e->velocity, &e->position);

        e->velocity.x *= 0.9f;
        e->velocity.y *= 0.9f;
        e->velocity.z *= 0.9f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8140/ovl__008F8140/func_80A308AC_jp.s")
