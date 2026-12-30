#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED290/ovl__008ED290/func_80A257F0_jp.s")

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
} EffectMotionData;

void func_80A258D4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    EffectMotionData* data = ct_arg;

    e->scale.x = data->scale;
    e->scale.y = data->scale;
    e->scale.z = data->scale;

    e->timer = 7;
    e->acceleration = data->acceleration;
    e->velocity = data->velocity;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED290/ovl__008ED290/func_80A25930_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED290/ovl__008ED290/func_80A25978_jp.s")
