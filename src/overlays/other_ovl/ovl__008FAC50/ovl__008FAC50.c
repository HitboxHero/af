#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Native visual-effect registration and positional offset. */
void func_80A331B0_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    xyz_t offset;
    offset.x = 0.0f;
    offset.y = -2.0f;
    offset.z = 25.0f;
    EC->make(0x18, pos, &offset, play, NULL, item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_pun_sekimen.c:constructor. Native values retained. */
void func_80A3325C_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->scale.x = 0.0105f;
    e->scale.y = 0.0105f;
    e->scale.z = 0.0105f;
    e->timer = 8;
}

/* Original effect callback is intentionally empty. */
void func_80A33288_jp(EffectInstance* e, Game_Play* play) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FAC50/ovl__008FAC50/func_80A33298_jp.s")
