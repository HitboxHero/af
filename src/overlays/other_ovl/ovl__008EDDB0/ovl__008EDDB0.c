#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

extern s16 D_80A267F8_jp[3];


/* GameCube eClacker_Make_Effect: three tape and twenty confetti particles. */
void func_80A26310_jp(EffectInstance* effect, Game_Play* play) {
    s32 i;
    for (i = 0; i < 3; i++) {
        EC->spawn(0x58, effect->position, effect->prio,
                  D_80A267F8_jp[i] + effect->specific[0],
                  &play->state, effect->item_name,
                  effect->specific[0], 0x1000);
    }

    for (i = 0; i < 20; i++) {
        s16 arg0;

        if (i < 5) {
            arg0 = 0;
        } else if (i < 10) {
            arg0 = 1;
        } else if (i < 15) {
            arg0 = 2;
        } else {
            arg0 = 3;
        }

        EC->spawn(0x5A, effect->position, effect->prio,
                  effect->specific[0], &play->state,
                  effect->item_name, arg0, 0x1000);
    }
}

/* GameCube eClacker_init: spawn visual dust and allocate the effect. */
void func_80A26490_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->spawn(1, pos, prio, 0, &play->state,
              item_name, arg0, 3);

    EC->make(0x59, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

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
