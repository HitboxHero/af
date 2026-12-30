#include "global.h"
#include "gfx.h"
#include "color.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

void func_80A340F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    if (EC != NULL) {
        EC->spawn(0x1C, pos, prio, angle, &play->state,
                  item_name, arg0, arg1);
    }

    pos.y += 24.0f;

    EC->make(0x1B, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_hirameki_den.c:constructor. Native values retained. */
void func_80A341FC_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 36;
    e->offset.x = e->offset.y = e->offset.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 0.007f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBB90/ovl__008FBB90/func_80A34238_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FBB90/ovl__008FBB90/func_80A34280_jp.s")
