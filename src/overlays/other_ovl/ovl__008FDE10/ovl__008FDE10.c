#include "global.h"
#include "ef_effect_overlay.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FDE10/ovl__008FDE10/func_80A36370_jp.s")

/* Native effect constructor resets the lifetime counter. */
void func_80A3646C_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 0;
}

/* This native effect callback is empty. */
void func_80A36480_jp(EffectInstance* e, Game_Play* play) {
}

/* This native effect callback is empty. */
void func_80A36490_jp(EffectInstance* e, Game_Play* play) {
}
