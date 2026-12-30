#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

extern xyz_t D_80A2DB28_jp;

void func_80A2D7D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset = D_80A2DB28_jp;

    pos.y += 15.0f;
    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    EC->make(0x0A, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5270/ovl__008F5270/func_80A2D8E4_jp.s")

void func_80A2D934_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 18, 10);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5270/ovl__008F5270/func_80A2D96C_jp.s")
