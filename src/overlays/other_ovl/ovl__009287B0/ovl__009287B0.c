#include "global.h"
#include "ef_effect_overlay.h"

void func_80A68510_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x49, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009287B0/ovl__009287B0/func_80A685A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009287B0/ovl__009287B0/func_80A6864C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009287B0/ovl__009287B0/func_80A68780_jp.s")
