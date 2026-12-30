#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube equivalent: eMotiyuge_init. Native timing and arguments retained. */
void func_80A29570_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x69, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube equivalent: eMotiyuge_ct. Native timing and arguments retained. */
void func_80A29600_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->specific[0] = (s16)(fqrand2() * 40.0f *
                           182.0444489f);
    e->specific[1] = 0;
    e->scale.x = 0.0006f;
    e->scale.y = 0.0006f;
    e->scale.z = 0.0006f;
    e->timer = 15;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1010/ovl__008F1010/func_80A29670_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1010/ovl__008F1010/func_80A297AC_jp.s")
