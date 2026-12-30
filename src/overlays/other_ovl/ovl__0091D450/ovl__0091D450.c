#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091D450/ovl__0091D450/func_80A559B0_jp.s")

void func_80A55B80_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 10;

    e->offset.x = EC->calc_adjust_proc(
        e->arg0, 0, 100, 0.01f, 0.03f);

    e->scale.x = e->scale.y = e->scale.z = e->offset.x;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091D450/ovl__0091D450/func_80A55BF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091D450/ovl__0091D450/func_80A55C04_jp.s")
