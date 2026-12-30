#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Native steam registration; preserve height and signed angle. */
void func_80A32B40_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    s16 rot[1];
    rot[0] = arg0;
    pos.y += 23.0f;
    EC->make(0x17, pos, NULL, play, rot, item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA5E0/ovl__008FA5E0/func_80A32BE8_jp.s")

/* GameCube visual-effect counterpart: ef_pun_yuge.c:move. Native values retained. */
void func_80A32C68_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed_time = 13 - e->timer;

    if (elapsed_time < 2) {
        e->offset.y += 3.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FA5E0/ovl__008FA5E0/func_80A32CA4_jp.s")
