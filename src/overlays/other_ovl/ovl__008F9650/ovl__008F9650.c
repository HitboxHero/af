#include "global.h"
#include "ef_effect_overlay.h"

void func_80A31BB0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x56, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9650/ovl__008F9650/func_80A31C44_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9650/ovl__008F9650/func_80A31C64_jp.s")
void func_80A31DD4_jp(EffectInstance* effect, Game_Play* play) {
}
