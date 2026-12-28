#include "global.h"
#include "ef_effect_overlay.h"



void func_80A29D20_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    if (arg0 == 0xB || arg0 == 0x18) {
        EC->spawn(0x45, pos, prio, 0,
                  &play->state, item_name, 3, 0);
    }

    EC->make(0x61, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A29E28_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 0;
}

void func_80A29E3C_jp(EffectInstance* effect, Game_Play* play) {
}

void func_80A29E4C_jp(EffectInstance* effect, Game_Play* play) {
}
