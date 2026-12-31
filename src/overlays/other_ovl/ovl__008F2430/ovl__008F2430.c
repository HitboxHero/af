#include "global.h"
#include "m_lib.h"
#include "ef_effect_overlay.h"

void func_80A2A990_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x68, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2430/ovl__008F2430/func_80A2AA24_jp.s")
void func_80A2AA64_jp(EffectInstance* e, Game_Play* play) {
    if (e->specific[0] == 2) {
        s16 angle = qrand();
        xyz_t pos = e->position;

        pos.x += 18.0f * sin_s(angle);
        pos.y += -25.0f + fqrand() * 30.0f;
        pos.z += 18.0f * cos_s(angle) + 5.0f;

        e->specific[0] = 0;

        EC->spawn(0x67, pos, e->prio, angle,
                  &play->state, e->item_name, 0, 0);
    }

    e->specific[0]++;
}
void func_80A2ABAC_jp(EffectInstance* effect, Game_Play* play) {
}
