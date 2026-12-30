#include "global.h"
#include "ef_effect_overlay.h"

void func_80A38A90_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x27, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A38B20_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 55;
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00900530/ovl__00900530/func_80A38BA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00900530/ovl__00900530/func_80A38E00_jp.s")
