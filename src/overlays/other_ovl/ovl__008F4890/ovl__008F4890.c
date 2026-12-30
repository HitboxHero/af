#include "global.h"
#include "ef_effect_overlay.h"

void func_80A2CDF0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x51, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4890/ovl__008F4890/func_80A2CE80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4890/ovl__008F4890/func_80A2CF88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4890/ovl__008F4890/func_80A2D158_jp.s")
