#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_kisha_kemuri. Native values retained. */
void func_80A370C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x23, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_kisha_kemuri. Native values retained. */
void func_80A37148_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    f32 x;
    f32 z;

    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;
    e->timer = 40;

    x = fqrand() * 5.0f - 2.5f;
    z = fqrand() * 5.0f - 2.5f;

    e->position.x += x;
    e->position.z += z;
}

/* GameCube visual-effect counterpart: ef_kisha_kemuri. Native values retained. */
void func_80A371DC_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed = 40 - e->timer;
    e->position.y += EC->calc_adjust_proc(
        elapsed, 0, 10, 2.2f, 0.5f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FEB60/ovl__008FEB60/func_80A3724C_jp.s")
