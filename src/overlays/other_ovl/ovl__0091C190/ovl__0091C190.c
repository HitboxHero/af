#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C190/ovl__0091C190/func_80A546F0_jp.s")

void func_80A5483C_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 5;

    if (e->arg0 != 2) {
        e->offset.x = 0.0126f;
    } else {
        e->offset.x = (e->arg1 * 0.01f) * 0.02f + 0.01f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C190/ovl__0091C190/func_80A548A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C190/ovl__0091C190/func_80A54980_jp.s")
