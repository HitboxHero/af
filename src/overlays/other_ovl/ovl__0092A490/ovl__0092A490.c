#include "global.h"
#include "ef_effect_overlay.h"

extern s16 D_80A6A418_jp[];

void func_80A6A1F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x4A, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}
void func_80A6A280_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = D_80A6A418_jp[effect->arg0];
}
void func_80A6A2A8_jp(EffectInstance* effect, Game_Play* play) {
}
void func_80A6A2B8_jp(s16* value) {
    if (*value < 0) {
        *value = 0;
    } else if (*value >= 3) {
        *value = 2;
    }
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0092A490/ovl__0092A490/func_80A6A2E0_jp.s")
