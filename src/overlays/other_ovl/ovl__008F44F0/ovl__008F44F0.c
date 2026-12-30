#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register visual effect with signed angle, using the native effect ID. */
void func_80A2CA50_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x6C, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CAE4_jp.s")

/* GameCube visual-effect counterpart: ef_kasamizutama.c:move. Native values retained. */
void func_80A2CC00_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CC50_jp.s")
