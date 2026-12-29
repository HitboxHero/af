#include "global.h"
#include "ef_effect_overlay.h"

void func_80A2A990_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x68, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2430/ovl__008F2430/func_80A2AA24_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2430/ovl__008F2430/func_80A2AA64_jp.s")
void func_80A2ABAC_jp(EffectInstance* effect, Game_Play* play) {
}
