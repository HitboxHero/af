#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

typedef struct {
    s16 angle;
    s32 prio;
} eKZH_dt_c;

void func_80A31540_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    eKZH_dt_c data;

    data.angle = angle;
    data.prio = prio;

    EC->make(0x13, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

void func_80A315D8_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    eKZH_dt_c* data = ct_arg;

    e->timer = 30;
    e->specific[0] = data->angle;
    e->specific[2] = data->prio;
    e->specific[3] = 0;

    e->scale.x = 0.0048f;
    e->scale.y = 0.0048f;
    e->scale.z = 0.0048f;

    e->acceleration.x = 0.0f;
    e->acceleration.y = 0.0f;
    e->acceleration.z = 0.0f;

    {
        s16 camera = func_80060548_jp(play) + 0x8000;
        s32 angle = (u16)(data->angle - camera);

        if (angle >= 0x4000 && angle <= 0xC000) {
            e->specific[1] = 1;
            e->offset.x = 40.0f;
        } else {
            e->specific[1] = 0;
            e->offset.x = -40.0f;
        }
    }

    e->offset.z = 15.0f;
    e->offset.y = 14.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8FE0/ovl__008F8FE0/func_80A316B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F8FE0/ovl__008F8FE0/func_80A31880_jp.s")
