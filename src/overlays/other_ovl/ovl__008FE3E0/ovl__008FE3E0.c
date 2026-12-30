#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FE3E0/ovl__008FE3E0/func_80A36940_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FE3E0/ovl__008FE3E0/func_80A36AA8_jp.s")

/* GameCube visual-effect counterpart: ef_kpun.c:move. Native values retained. */
void func_80A36B18_jp(EffectInstance* e, Game_Play* play) {
    s16 counter = 13 - e->timer;

    if (counter < 2) {
        e->offset.y += 6.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FE3E0/ovl__008FE3E0/func_80A36B54_jp.s")
