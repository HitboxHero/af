#include "global.h"
#include "ef_effect_overlay.h"

void func_80A2D320_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset;

    offset.x = 0.0f;
    offset.y = 15.0f;
    offset.z = 0.0f;

    EC->make(0x08, pos, &offset, play, NULL,
             item_name, prio, 0, 0);
}
void func_80A2D3C4_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 13;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4DC0/ovl__008F4DC0/func_80A2D3DC_jp.s")
void func_80A2D48C_jp(EffectInstance* effect, Game_Play* play) {
}
