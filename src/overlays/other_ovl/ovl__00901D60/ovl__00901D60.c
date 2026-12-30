#include "global.h"
#include "ef_effect_overlay.h"

void func_80A3A2C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x52, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A3A350_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 40;
    e->specific[0] = (s16)(fqrand() * 6.0f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00901D60/ovl__00901D60/func_80A3A3A0_jp.s")

/* Native draw callback is intentionally empty. */
void func_80A3A5C8_jp(EffectInstance* e, Game_Play* play) {
}
