#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FF7C0/ovl__008FF7C0/func_80A37D20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FF7C0/ovl__008FF7C0/func_80A37DB4_jp.s")

/* GameCube visual-effect counterpart: ef_neboke_akubi.c:move. Native values retained. */
void func_80A37F4C_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
    e->specific[1] += 0x1000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FF7C0/ovl__008FF7C0/func_80A37FA4_jp.s")
