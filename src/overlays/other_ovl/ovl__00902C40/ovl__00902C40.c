#include "global.h"
#include "ef_effect_overlay.h"

void func_80A3B1A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x60, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B388_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B474_jp.s")
