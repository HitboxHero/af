#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A3B9C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct {
        s16 attr;
        s16 angle;
    } data;

    data.attr = arg0;
    data.angle = angle;

    EC->make(0x2C, pos, NULL, play, &data,
             item_name, prio, arg0, arg1);
}

extern xyz_t D_FLT_80A3C058_jp[3];
void func_80A3BA60_jp(xyz_t* pos, xyz_t effect_pos, s32 area) {
    pos->x = D_FLT_80A3C058_jp[area].x + effect_pos.x;
    pos->y = D_FLT_80A3C058_jp[area].y + effect_pos.y;
    pos->z = D_FLT_80A3C058_jp[area].z + effect_pos.z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00903460/ovl__00903460/func_80A3BAC0_jp.s")

void func_80A3BDB8_jp(EffectInstance* e, Game_Play* play) {
    if (e->arg0 == 11 && e->timer == 75) {
        EC->spawn(0x45, e->position, e->prio, 0,
                  &play->state, e->item_name, 2, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00903460/ovl__00903460/func_80A3BE60_jp.s")
