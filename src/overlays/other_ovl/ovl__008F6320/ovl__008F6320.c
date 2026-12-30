#include "global.h"
#include "ef_effect_overlay.h"

void func_80A2E880_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 10.0f;
    EC->make(0x0E, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}
// GameCube eSSHN_ct: initial happiness particle burst.
void func_80A2E91C_jp(EffectInstance* effect, Game_Play* play, void* ct_arg) {
    effect->timer = 11;
    if (EC != NULL) {
        xyz_t pos = effect->position;
        s32 i;
        pos.y -= 5.0f;
        for (i = 0; i < 5; i++) {
            EC->spawn(15, pos, effect->prio, 0, (Game*)play, effect->item_name, i * 4, 0);
        }
    }
}
// GameCube eSSHN_mv: recurring happiness particle emission.
void func_80A2EA1C_jp(EffectInstance* effect, Game_Play* play) {
    EC->set_continious_env_proc(effect, 11, 61);
    if ((effect->timer & 3) == 0) {
        s32 prio = effect->prio;
        s32 item = effect->item_name;
        if (EC != NULL) {
            xyz_t pos = effect->position;
            pos.y -= 5.0f;
            EC->spawn(15, pos, prio, 0, (Game*)play, item, 0, 0);
        }
    }
}
void func_80A2EB00_jp(EffectInstance* effect, Game_Play* play) {
}
