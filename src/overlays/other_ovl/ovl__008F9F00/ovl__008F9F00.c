#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_lovelove_heart. Native values retained. */
void func_80A32460_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x15, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_lovelove_heart. Native values retained. */
void func_80A324E8_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    EC->random_first_speed_proc(&e->velocity,
                                1.1f, 170.0f, 0.0f);

    e->timer = 60;

    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;

    e->specific[0] = 0;

    e->acceleration.x = 0.0f;
    e->acceleration.y = 0.0f;
    e->acceleration.z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9F00/ovl__008F9F00/func_80A32564_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9F00/ovl__008F9F00/func_80A32600_jp.s")
