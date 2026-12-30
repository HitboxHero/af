#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

extern xyz_t D_80A2B698_jp;

void func_80A2B3A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset = D_80A2B698_jp;

    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;

    EC->make(0x06, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_gimonhu.c:constructor. Native values retained. */
void func_80A2B494_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 36;
    e->offset.x = e->offset.y = e->offset.z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2E40/ovl__008F2E40/func_80A2B4BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F2E40/ovl__008F2E40/func_80A2B504_jp.s")
