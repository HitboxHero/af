#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A35A80_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } data;
    data.angle = angle;

    EC->make(0x20, pos, NULL, play, &data,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FD520/ovl__008FD520/func_80A35B1C_jp.s")

void func_80A35E64_jp(EffectInstance* e, Game_Play* play) {
    e->specific[2] += 0xFFF;

    xyz_t_add(&e->velocity, &e->acceleration,
              &e->velocity);
    xyz_t_add(&e->position, &e->velocity,
              &e->position);

    if (e->arg0 != 0) {
        xyz_t_mult_v(&e->velocity, 0.8f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FD520/ovl__008FD520/func_80A35EE4_jp.s")
