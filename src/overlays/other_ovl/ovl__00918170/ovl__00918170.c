#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A506D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x31, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A50758_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 8;
    e->position.y += 0.5f;

    e->scale.x = 0.008f;
    e->scale.y = 0.008f;
    e->scale.z = 0.008f;

    e->velocity.x = 0.0f;
    e->velocity.y = 1.0f;
    e->velocity.z = 0.0f;

    e->acceleration.x = 0.0f;
    e->acceleration.y = -0.04f;
    e->acceleration.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A507C4_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00918170/ovl__00918170/func_80A50814_jp.s")
