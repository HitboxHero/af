#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBB90/ovl__008FBB90/func_80A340F0_jp.s")

/* GameCube visual-effect counterpart: ef_hirameki_den.c:constructor. Native values retained. */
void func_80A341FC_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 36;
    e->offset.x = e->offset.y = e->offset.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 0.007f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBB90/ovl__008FBB90/func_80A34238_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBB90/ovl__008FBB90/func_80A34280_jp.s")
