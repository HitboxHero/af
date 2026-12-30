#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EFF50/ovl__008EFF50/func_80A284B0_jp.s")

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
} EffectMotionData;

void func_80A287C0_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    EffectMotionData* data = ct_arg;

    e->scale.x = data->scale;
    e->scale.y = data->scale;
    e->scale.z = data->scale;

    e->timer = 9;
    e->acceleration = data->acceleration;
    e->velocity = data->velocity;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EFF50/ovl__008EFF50/func_80A2881C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EFF50/ovl__008EFF50/func_80A2890C_jp.s")
