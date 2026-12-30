#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_bush_yuki. Native values retained. */
void func_80A51960_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x34, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00919400/ovl__00919400/func_80A519F4_jp.s")

/* GameCube visual-effect counterpart: ef_bush_yuki. Native values retained. */
void func_80A51B18_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00919400/ovl__00919400/func_80A51B68_jp.s")
