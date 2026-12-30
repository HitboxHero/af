#include "global.h"
#include "gfx.h"
#include "color.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A30FE0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } data;
    data.angle = angle;

    EC->make(0x12, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8A80/ovl__008F8A80/func_80A31074_jp.s")

void func_80A31134_jp(EffectInstance* e, Game_Play* play) {
    if (e->timer == 32 && EC != NULL) {
        xyz_t pos = e->position;
        pos.y += -10.0f;
        pos.z += 10.0f;

        EC->spawn(0x13, pos, e->prio, e->specific[1],
                  &play->state, e->item_name, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8A80/ovl__008F8A80/func_80A31218_jp.s")
