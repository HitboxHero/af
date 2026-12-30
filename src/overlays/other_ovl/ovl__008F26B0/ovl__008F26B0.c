#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F26B0/ovl__008F26B0/func_80A2AC10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F26B0/ovl__008F26B0/func_80A2ACA4_jp.s")

/* GameCube visual-effect counterpart: ef_halloween_smoke.c:move. Native values retained. */
void func_80A2AD30_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F26B0/ovl__008F26B0/func_80A2AD80_jp.s")
