#include "global.h"
#include "ef_effect_overlay.h"

void func_80A31BB0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x56, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}
// GameCube eKigae_ct: original thirty-tick rotation.
void func_80A31C44_jp(EffectInstance* effect, Game_Play* play, void* ct_arg) {
    effect->specific[0] = *(s16*)ct_arg + 0x4000;
    effect->timer = 30;
}
// GameCube eKigae_mv: orbiting particles during a change of clothes.
void func_80A31C64_jp(EffectInstance* effect, Game_Play* play) {
    xyz_t pos = effect->position;
    pos.x += (22.0f * sin_s(effect->specific[0])) + fqrand2() * 5.0f;
    pos.y += EC->calc_adjust_proc(effect->timer, 0, 30, 10.0f, -25.0f) + fqrand2() * 5.0f;
    pos.z += (22.0f * cos_s(effect->specific[0])) + fqrand2() * 5.0f;
    EC->spawn(0x57, pos, effect->prio, 0, (Game*)play, effect->item_name, 0, 0);
    effect->specific[0] -= 0xCCC;
}
void func_80A31DD4_jp(EffectInstance* effect, Game_Play* play) {
}
