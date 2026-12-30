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
/* GameCube visual-effect counterpart: ef_pun.c:constructor. Native values retained. */
void func_80A32934_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->specific[0] = *(s16*)ct_arg;
    e->timer = 12;
}
void func_80A32950_jp(EffectInstance* effect, Game_Play* play) {
    EC->set_continious_env_proc(effect, 12, 22);
    if (effect->state == 1) {
        s16 timer = 22 - effect->timer;
        if (timer == 0) {
            effect->specific[1] = (s32)(fqrand() * 100.0f) & 1;
        }
        if (timer == 4) {
            EC->spawn(23, effect->position, effect->prio, effect->specific[0], (Game*)play,
                      effect->item_name, effect->specific[1], 0);
            effect->specific[1]++;
            effect->specific[1] &= 1;
            EC->spawn(24, effect->position, effect->prio, effect->specific[0], (Game*)play,
                      effect->item_name, 0, 0);
        }
    }
}
void func_80A32AD8_jp(EffectInstance* effect, Game_Play* play) {
}
