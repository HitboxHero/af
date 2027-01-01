#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register inspiration highlight above the supplied position. */
void func_80A344D0_jp(xyz_t pos, s32 prio, s16 unused,
                      Game_Play* play, u16 item_name) {
    pos.y += 24.0f;
    EC->make(0x1C, pos, NULL, play, NULL, item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_hirameki_hikari.c:constructor. Native values retained. */
void func_80A3456C_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 6;
    e->offset.x = e->offset.y = e->offset.z = 0.0f;
}

/* Original effect callback is intentionally empty. */
void func_80A34594_jp(EffectInstance* e, Game_Play* play) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBF70/ovl__008FBF70/func_80A345A4_jp.s")
