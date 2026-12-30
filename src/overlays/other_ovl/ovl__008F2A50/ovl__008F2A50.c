#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A2AFB0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 3.0f;
    pos.z += 5.0f;

    EC->make(0x05, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A2B068_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    if (e->arg1 == 0) {
        e->scale.x = 0.011f;
        e->scale.y = 0.011f;
        e->scale.z = 0.011f;
    } else {
        e->scale.x = 0.011f;
        e->scale.y = 0.011f;
        e->scale.z = 0.011f;
    }

    e->timer = 6;
    e->specific[0] = 6;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2A50/ovl__008F2A50/func_80A2B0BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2A50/ovl__008F2A50/func_80A2B0CC_jp.s")
