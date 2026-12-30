#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

extern xyz_t D_80A33C08_jp;

void func_80A339C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } data;
    xyz_t offset = D_80A33C08_jp;
    data.angle = angle;

    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    EC->make(0x19, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_naku.c:constructor. Native values retained. */
void func_80A33AC8_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->specific[0] = *(s16*)ct_arg;
    e->specific[1] = 0;
    e->timer = 16;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB460/ovl__008FB460/func_80A33AE8_jp.s")

/* Original empty visual-effect callback. */
void func_80A33BD8_jp(EffectInstance* ef, Game_Play* play) {
}
