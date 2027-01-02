#include "global.h"
#include "ef_effect_overlay.h"


/* GameCube eIkigire_init: visual breath dust. */
void func_80A6B4B0_jp(xyz_t pos, s32 prio, s16 angle, Game* game, u16 item, s16 arg0, s16 arg1) {
    s16 dustAngle = angle;
    if (EC != NULL) {
        dustAngle += (s16)(s32)(fqrand2() * 90.0f * 182.04445f);
        pos.x += 5.0f * sin_s(dustAngle);
        pos.z += 5.0f * cos_s(dustAngle);
        EC->spawn(1, pos, prio, dustAngle, game, item, 0, 0);
    }
    EC->make(0x63, pos, NULL, (Game_Play*)game, NULL, item, prio, arg0, arg1);
}

void func_80A6B638_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 0;
}

void func_80A6B64C_jp(EffectInstance* e, Game_Play* play) {
}

void func_80A6B65C_jp(EffectInstance* e, Game_Play* play) {
}
