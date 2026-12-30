#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A58C40_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct {
        s16 arg0;
        s16 angle;
    } data;

    data.arg0 = arg0;
    data.angle = angle;

    pos.x += 6.0f * sin_s(angle);
    pos.z += 6.0f * cos_s(angle);

    EC->make(0x43, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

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
