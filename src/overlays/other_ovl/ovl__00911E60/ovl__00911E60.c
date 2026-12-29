#include "global.h"
#include "ef_effect_overlay.h"

void func_80A4A3C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } args;
    args.angle = arg0;
    EC->make(0x30, pos, NULL, play, &args,
             item_name, prio, 0, 0);
}
void func_80A4A454_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 10;
    effect->specific[0] = *(s16*)ct_arg;
}
void func_80A4A470_jp(EffectInstance* effect, Game_Play* play) {
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00911E60/ovl__00911E60/func_80A4A480_jp.s")
