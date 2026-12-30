#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A2BCE0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5A, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3780/ovl__008F3780/func_80A2BD74_jp.s")

void func_80A2BFAC_jp(EffectInstance* e, Game_Play* play) {
    e->position.x += e->velocity.x;
    e->position.y += e->velocity.y;
    e->position.z += e->velocity.z;

    e->velocity.y += -0.4f;
    xyz_t_mult_v(&e->velocity, 0.9f);

    e->scale.x += e->acceleration.x;
    e->scale.y += e->acceleration.y;
    e->scale.z += e->acceleration.z;

    e->acceleration.y += -0.4f;
    xyz_t_mult_v(&e->acceleration, 0.9f);

    e->velocity.x +=
        (fqrand() * 0.3f) * sin_s(e->specific[0]);
    e->acceleration.x +=
        (fqrand() * 0.3f) * sin_s(e->specific[0]);

    e->specific[0] += e->specific[1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3780/ovl__008F3780/func_80A2C0E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3780/ovl__008F3780/func_80A2C1D0_jp.s")
