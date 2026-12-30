#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"
#include "evw_anime.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B080/ovl__0091B080/func_80A535E0_jp.s")

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
} EffectMotionArgs;

void func_80A53790_jp(EffectInstance* e,
                      Game_Play* play UNUSED,
                      void* ct_arg) {
    EffectMotionArgs* args = ct_arg;

    e->scale.x = args->scale;
    e->scale.y = args->scale;
    e->scale.z = args->scale;

    if (e->arg1 == 0 || e->arg1 == 2) {
        e->offset.x = 0.015f;
    } else if (e->arg1 == 1 ||
               e->arg1 == 5 ||
               e->arg1 == 6) {
        e->offset.x = 0.02f;
    } else {
        e->offset.x = 0.015f;
    }

    if (e->arg1 == 1 || e->arg1 == 3) {
        e->timer = 16;
    } else if (e->arg1 == 0 || e->arg1 == 4) {
        e->timer = 17;
    } else if (e->arg1 == 7 || e->arg1 == 8) {
        e->timer = 18;
    } else {
        e->timer = 15;
    }

    e->acceleration = args->acceleration;
    e->velocity = args->velocity;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B080/ovl__0091B080/func_80A53898_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B080/ovl__0091B080/func_80A53950_jp.s")
