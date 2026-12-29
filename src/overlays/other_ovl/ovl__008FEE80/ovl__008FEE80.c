#include "global.h"
#include "ef_effect_overlay.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FEE80/ovl__008FEE80/func_80A373E0_jp.s")
void func_80A37474_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 56;
    effect->specific[0] = *(s16*)ct_arg;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FEE80/ovl__008FEE80/func_80A37490_jp.s")
void func_80A3766C_jp(EffectInstance* effect, Game_Play* play) {
}
