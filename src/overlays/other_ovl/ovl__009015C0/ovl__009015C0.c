#include "global.h"
#include "ef_effect_overlay.h"

void func_80A39B20_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x29, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A39BB0_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 40;
    e->scale.x = 0.01f;
    e->scale.y = 0.01f;
    e->scale.z = 0.01f;
    e->specific[0] = 0;
    e->specific[1] = 0;
    e->specific[2] = 0;
    e->offset.x = 0.0f;
    e->offset.y = 0.0f;
    e->offset.z = 0.0f;
    e->specific[3] = (s32)(fqrand() * 10.0f) & 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009015C0/ovl__009015C0/func_80A39C30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009015C0/ovl__009015C0/func_80A39E90_jp.s")
