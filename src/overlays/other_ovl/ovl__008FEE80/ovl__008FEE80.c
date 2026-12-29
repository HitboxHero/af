#include "global.h"
#include "ef_effect_overlay.h"

void func_80A373E0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } args;
    args.angle = angle;
    EC->make(0x24, pos, NULL, play, &args,
             item_name, prio, 0, 0);
}
void func_80A37474_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 56;
    effect->specific[0] = *(s16*)ct_arg;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FEE80/ovl__008FEE80/func_80A37490_jp.s")
void func_80A3766C_jp(EffectInstance* effect, Game_Play* play) {
}
