#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A3DF90_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct {
        s16 attr;
        s16 angle;
    } data;

    data.attr = arg0;
    data.angle = angle;

    EC->make(0x2D, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

extern xyz_t D_FLT_80A3E528_jp[3];
void func_80A3E02C_jp(xyz_t* pos, xyz_t effect_pos, s32 area) {
    pos->x = D_FLT_80A3E528_jp[area].x + effect_pos.x;
    pos->y = D_FLT_80A3E528_jp[area].y + effect_pos.y;
    pos->z = D_FLT_80A3E528_jp[area].z + effect_pos.z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00905A30/ovl__00905A30/func_80A3E08C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00905A30/ovl__00905A30/func_80A3E308_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00905A30/ovl__00905A30/func_80A3E318_jp.s")
