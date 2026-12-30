#include "global.h"
#include "gfx.h"
#include "color.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

void func_80A2E4D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset;

    EC->spawn(0x0E, pos, prio, angle, &play->state,
              item_name, 0, 0);

    offset = ZeroVec;
    offset.z = -22.0f;

    EC->make(0x0D, pos, &offset, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_siawase_hikari.c:constructor. Native values retained. */
void func_80A2E5E8_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;
    e->specific[0] = 150;
    e->timer = 11;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5F70/ovl__008F5F70/func_80A2E618_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5F70/ovl__008F5F70/func_80A2E750_jp.s")
