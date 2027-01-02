#include "global.h"
#include "ef_effect_overlay.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EF480/ovl__008EF480/func_80A279E0_jp.s")

/* Native effect constructor resets the lifetime counter. */
void func_80A283CC_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 0;
}

/* This native effect callback is empty. */
void func_80A283E0_jp(EffectInstance* e, Game_Play* play) {
}

/* This native effect callback is empty. */
void func_80A283F0_jp(EffectInstance* e, Game_Play* play) {
}
