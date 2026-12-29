#include "global.h"
#include "ef_effect_overlay.h"

void func_80A32280_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 10.0f;
    EC->make(0x14, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}
void func_80A3231C_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 26;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9D20/ovl__008F9D20/func_80A32334_jp.s")
void func_80A323F8_jp(EffectInstance* effect, Game_Play* play) {
}
