#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register visual effect with signed angle, using the native effect ID. */
void func_80A2AC10_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x67, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

/* GameCube eHalloween_Smoke_ct; native particle timing and acceleration. */
void func_80A2ACA4_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    s16 angle = *(s16*)ct_arg;
    e->timer = 9;
    e->scale.x = e->scale.y = e->scale.z = 0.01f;
    e->velocity.y = 0.5f;
    e->velocity.x = 0.0f * sin_s(angle);
    e->velocity.z = 0.0f * cos_s(angle);
    e->acceleration.y = 0.3f;
    e->acceleration.x = e->acceleration.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_halloween_smoke.c:move. Native values retained. */
void func_80A2AD30_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F26B0/ovl__008F26B0/func_80A2AD80_jp.s")
