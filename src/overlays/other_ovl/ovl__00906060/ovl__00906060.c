#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A3E5C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y += 70.0f;

    EC->make(0x2E, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00906060/ovl__00906060/func_80A3E65C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00906060/ovl__00906060/func_80A3E6A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00906060/ovl__00906060/func_80A3E6B0_jp.s")
