#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube equivalent: eSSHNC_init. Native timing and arguments retained. */
void func_80A2EB60_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x0F, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6600/ovl__008F6600/func_80A2EBF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6600/ovl__008F6600/func_80A2ED34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6600/ovl__008F6600/func_80A2EE2C_jp.s")
