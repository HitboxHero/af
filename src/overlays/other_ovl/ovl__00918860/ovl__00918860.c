#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50DC0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.z += 4.0f;
    EC->make(0x32, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50E64_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 30;

    if (e->arg0 == 0) {
        e->scale.z = 0.03f;
        e->scale.y = 0.03f;
        e->scale.x = 0.03f;
    } else {
        e->scale.z = 0.037f;
        e->scale.y = 0.037f;
        e->scale.x = 0.037f;
    }
}

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50EB0_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 30, 60);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00918860/ovl__00918860/func_80A50EE8_jp.s")
