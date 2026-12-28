#include "global.h"
#include "ef_effect_overlay.h"

void func_80A56470_jp(EffectInstance* effect, Game_Play* play);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091DF10/ovl__0091DF10/func_80A56470_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091DF10/ovl__0091DF10/func_80A56584_jp.s")
void func_80A5688C_jp(EffectInstance* effect, Game_Play* play,
                      void* ct_arg) {
    effect->timer = 0;
    func_80A56470_jp(effect, play);
}
void func_80A568B0_jp(EffectInstance* effect, Game_Play* play) {
}
void func_80A568C0_jp(EffectInstance* effect, Game_Play* play) {
}
