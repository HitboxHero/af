#include "global.h"
#include "ef_effect_overlay.h"

void func_80A328A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } args;
    args.angle = angle;
    EC->make(0x16, pos, NULL, play, &args,
             item_name, prio, 0, 0);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA340/ovl__008FA340/func_80A32934_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA340/ovl__008FA340/func_80A32950_jp.s")
void func_80A32AD8_jp(EffectInstance* effect, Game_Play* play) {
}
