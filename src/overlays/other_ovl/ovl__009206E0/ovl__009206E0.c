#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009206E0/ovl__009206E0/func_80A58C40_jp.s")

extern xyz_t D_FLT_80A591E8_jp[3];

void func_80A58D1C_jp(xyz_t* pos, xyz_t effect_pos,
                      s32 area) {
    pos->x = D_FLT_80A591E8_jp[area].x + effect_pos.x;
    pos->y = D_FLT_80A591E8_jp[area].y + effect_pos.y;
    pos->z = D_FLT_80A591E8_jp[area].z + effect_pos.z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009206E0/ovl__009206E0/func_80A58D7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009206E0/ovl__009206E0/func_80A58FF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009206E0/ovl__009206E0/func_80A59008_jp.s")
