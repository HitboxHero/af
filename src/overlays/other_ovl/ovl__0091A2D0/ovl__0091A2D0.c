#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A52830_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x36, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091A2D0/ovl__0091A2D0/func_80A528C4_jp.s")

void func_80A52AD4_jp(EffectInstance* e, Game_Play* play) {
    u16* fg = mFI_GetUnitFG(e->position);

    if (e->scale.x < 0.021f) {
        e->scale.x += 0.001f;
        e->scale.z = e->scale.x;
    }

    if (e->specific[4] != 1 && fg != NULL &&
        ((*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D)) {
        e->specific[4] = 1;
    }

    if (e->specific[4] == 1 && e->timer >= 35) {
        e->timer -= 35;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091A2D0/ovl__0091A2D0/func_80A52BAC_jp.s")
