#include "global.h"
#include "ef_effect_overlay.h"

void func_80A2E880_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 10.0f;
    EC->make(0x0E, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6320/ovl__008F6320/func_80A2E91C_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6320/ovl__008F6320/func_80A2EA1C_jp.s")
void func_80A2EB00_jp(EffectInstance* effect, Game_Play* play) {
}
