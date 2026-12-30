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
void func_80A2D3DC_jp(EffectInstance* effect, Game_Play* play) {
    s32 prio = effect->prio;
    u16 item = effect->item_name;
    EC->set_continious_env_proc(effect, 13, 26);
    if (EC != NULL) {
        EC->spawn(9, effect->position, prio, 0, (Game*)play, item, 0, 0);
    }
}
void func_80A2D48C_jp(EffectInstance* effect, Game_Play* play) {
}
