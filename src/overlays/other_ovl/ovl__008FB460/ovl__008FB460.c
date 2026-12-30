#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB460/ovl__008FB460/func_80A339C0_jp.s")

/* GameCube visual-effect counterpart: ef_naku.c:constructor. Native values retained. */
void func_80A33AC8_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->specific[0] = *(s16*)ct_arg;
    e->specific[1] = 0;
    e->timer = 16;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB460/ovl__008FB460/func_80A33AE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB460/ovl__008FB460/func_80A33BD8_jp.s")
