#include "global.h"
#include "ef_effect_overlay.h"

void func_80A25B20_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5B, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25BB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25BE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25C6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25D78_jp.s")
