#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A33430_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5E, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

void func_80A334C4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 8;

    if (e->arg0 == 1) {
        e->scale.x = e->scale.y = e->scale.z = 0.01f;
    } else {
        e->scale = ZeroVec;
    }

    e->specific[0] = *(s16*)ct_arg;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FAED0/ovl__008FAED0/func_80A33524_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FAED0/ovl__008FAED0/func_80A337FC_jp.s")
