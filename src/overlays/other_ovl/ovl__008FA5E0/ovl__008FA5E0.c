#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA5E0/ovl__008FA5E0/func_80A32B40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA5E0/ovl__008FA5E0/func_80A32BE8_jp.s")

/* GameCube visual-effect counterpart: ef_pun_yuge.c:move. Native values retained. */
void func_80A32C68_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed_time = 13 - e->timer;

    if (elapsed_time < 2) {
        e->offset.y += 3.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA5E0/ovl__008FA5E0/func_80A32CA4_jp.s")
