#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F98E0/ovl__008F98E0/func_80A31E40_jp.s")

void func_80A32010_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 15;
    e->scale = ZeroVec;
    e->velocity = ZeroVec;
    e->acceleration = ZeroVec;

    if (e->arg0 == 0) {
        e->acceleration.y = -0.1f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F98E0/ovl__008F98E0/func_80A3208C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F98E0/ovl__008F98E0/func_80A32160_jp.s")
