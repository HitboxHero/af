#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EDDB0/ovl__008EDDB0/func_80A26310_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EDDB0/ovl__008EDDB0/func_80A26490_jp.s")

void func_80A26588_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    f32 speed = 9.2f;
    s16 elevation = 0x1000;

    e->specific[0] = *(s16*)ct_arg;
    e->timer = 40;

    e->velocity.x = speed * sin_s(elevation) * sin_s(e->specific[0]);
    e->velocity.y = cos_s(elevation) * speed;
    e->velocity.z = speed * sin_s(elevation) * cos_s(e->specific[0]);

    e->acceleration = ZeroVec;
    e->acceleration.y = -0.5f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EDDB0/ovl__008EDDB0/func_80A2665C_jp.s")

/* The native effect has no direct draw callback behavior. */
void func_80A267CC_jp(EffectInstance* e, Game_Play* play) {
}
