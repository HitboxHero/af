#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A31540_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct {
        s16 angle;
        s32 prio;
    } data;

    data.angle = angle;
    data.prio = prio;

    EC->make(0x13, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8FE0/ovl__008F8FE0/func_80A315D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8FE0/ovl__008F8FE0/func_80A316B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8FE0/ovl__008F8FE0/func_80A31880_jp.s")
