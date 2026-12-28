#include "global.h"
#include "ef_effect_overlay.h"



void func_80A3B750_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x6D, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A3B7E0_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    s32 i;

    if (effect->arg0 >= 0x845 && effect->arg0 <= 0x84D) {
        s16 flower_idx = effect->arg0 - 0x845;

        for (i = 0; i < 5; i++) {
            EC->spawn(0x60, effect->position, effect->prio,
                      0, &play->state, effect->item_name,
                      flower_idx, 5);
        }
    }

    for (i = 0; i < 4; i++) {
        EC->spawn(0x60, effect->position, effect->prio,
                  0, &play->state, effect->item_name, 9, 5);
    }

    effect->timer = 0;
}

void func_80A3B944_jp(EffectInstance* effect, Game_Play* play) {
}

void func_80A3B954_jp(EffectInstance* effect, Game_Play* play) {
}
