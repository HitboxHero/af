#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CA50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CAE4_jp.s")

/* GameCube visual-effect counterpart: ef_kasamizutama.c:move. Native values retained. */
void func_80A2CC00_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CC50_jp.s")
