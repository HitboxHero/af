#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_warau.c:initializer. */
void func_80A29EB0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x0003, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_warau.c:constructor. Native values retained. */
void func_80A29F38_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->scale.x = 0.0045f;
    e->scale.y = 0.0045f;
    e->scale.z = 0.0045f;
    e->offset.x = 0.0f;
    e->offset.y = 0.0f;
    e->offset.z = 0.0f;
    e->timer = 12;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1950/ovl__008F1950/func_80A29F74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1950/ovl__008F1950/func_80A29FC0_jp.s")
