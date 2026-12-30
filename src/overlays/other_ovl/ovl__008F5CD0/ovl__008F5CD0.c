#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Native visual-effect registration and positional offset. */
void func_80A2E230_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    xyz_t offset;
    offset.x = 0.0f;
    offset.y = -10.0f;
    offset.z = 0.0f;
    EC->make(0xc, pos, &offset, play, NULL, item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_buruburu.c:constructor. Native values retained. */
void func_80A2E2D4_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->scale.x = 0.01f;
    e->scale.y = 0.01f;
    e->scale.z = 0.01f;
    e->timer = 4;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5CD0/ovl__008F5CD0/func_80A2E300_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5CD0/ovl__008F5CD0/func_80A2E34C_jp.s")
