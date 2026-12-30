#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F73B0/ovl__008F73B0/func_80A2F910_jp.s")

/* GameCube visual-effect counterpart: ef_takurami_kira.c:constructor. Native values retained. */
void func_80A2FAD8_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 15;
    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_takurami_kira.c:move. Native values retained. */
void func_80A2FB00_jp(EffectInstance* e, Game_Play* play) {
    s16 timer = 15 - e->timer;
    f32 scale;

    if (timer < 5) {
        scale = EC->calc_adjust_proc(
            timer, 0, 5, 0.0f, 0.009f);
        e->scale.x = scale;
        e->scale.y = scale;
        e->scale.z = scale;
    } else {
        scale = EC->calc_adjust_proc(
            timer, 6, 14, 0.009f, 0.0f);
        e->scale.x = scale;
        e->scale.y = scale;
        e->scale.z = scale;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F73B0/ovl__008F73B0/func_80A2FBC0_jp.s")
