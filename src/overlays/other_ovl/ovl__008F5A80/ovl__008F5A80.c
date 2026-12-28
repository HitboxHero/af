#include "global.h"
#include "ef_effect_overlay.h"

extern s16 D_80A2E1E8_jp[3];

void func_80A2DFE0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x62, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A2E070_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 8;
}

void func_80A2E088_jp(EffectInstance* effect,
                      Game_Play* play) {
    s32 i;

    if ((s16)(effect->timer & 3) == 0) {
        for (i = 0; i < 3; i++) {
            xyz_t pos = effect->position;
            s16 angle = D_80A2E1E8_jp[i];

            if ((effect->timer & 7) == 0) {
                angle += 0x8000;
            }

            EC->spawn(0x55, pos, effect->prio, angle,
                      &play->state, effect->item_name,
                      effect->arg0, 7);
        }
    }
}

void func_80A2E1B8_jp(EffectInstance* effect, Game_Play* play) {
}
