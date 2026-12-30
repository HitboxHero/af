#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

extern xyz_t D_80A2DF48_jp;

void func_80A2DC00_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset = D_80A2DF48_jp;
    xyz_t makeOffset;

    makeOffset.x = 0.0f;
    makeOffset.y = 19.0f;
    makeOffset.z = 17.0f;

    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    EC->make(0x0B, pos, &makeOffset, play, NULL,
             item_name, prio, 0, 0);
}

void func_80A2DD24_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->scale.x = 0.01440000068f;
    e->scale.y = 0.01440000068f;
    e->scale.z = 0.01440000068f;
    e->timer = 16;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F56A0/ovl__008F56A0/func_80A2DD50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F56A0/ovl__008F56A0/func_80A2DDC0_jp.s")
