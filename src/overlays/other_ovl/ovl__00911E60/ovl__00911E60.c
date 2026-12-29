#include "global.h"
#include "ef_effect_overlay.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911E60/ovl__00911E60/func_80A4A3C0_jp.s")
void func_80A4A454_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 10;
    effect->specific[0] = *(s16*)ct_arg;
}
void func_80A4A470_jp(EffectInstance* effect, Game_Play* play) {
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911E60/ovl__00911E60/func_80A4A480_jp.s")
