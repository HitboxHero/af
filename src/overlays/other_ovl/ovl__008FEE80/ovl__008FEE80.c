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
void func_80A37490_jp(EffectInstance* e, Game_Play* play) {
    s16 frame;

    EC->set_continious_env_proc(e, 56, 60);

    if (e->state == 0) {
        frame = 56 - e->timer;

        if (frame == 8) {
            EC->spawn(0x42, e->position, e->prio,
                      e->specific[0], &play->state,
                      e->item_name, 0, 0);
        } else if (frame == 22) {
            EC->spawn(0x42, e->position, e->prio,
                      e->specific[0], &play->state,
                      e->item_name, 1, 0);
        }
    } else if (e->state == 1) {
        frame = 60 - e->timer;

        if (frame == 23 || frame == 30 || frame == 37) {
            EC->spawn(0x25, e->position, e->prio,
                      e->specific[0], &play->state,
                      e->item_name, 1, 0);
        }
    }
}
void func_80A3766C_jp(EffectInstance* effect, Game_Play* play) {
}
