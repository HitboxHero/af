#include "global.h"
#include "ef_effect_overlay.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FC210/ovl__008FC210/func_80A34770_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FC210/ovl__008FC210/func_80A34874_jp.s")

void func_80A348EC_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed = 64 - e->timer;
    e->specific[0] += 0x2C00;
    if (elapsed < 4) {
        e->position.y += 3.2f;
    } else {
        e->position.y = e->position.y;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FC210/ovl__008FC210/func_80A34940_jp.s")
