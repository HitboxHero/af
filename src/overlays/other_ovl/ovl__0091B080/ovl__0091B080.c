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

extern void* D_80A53B30_jp[];
extern u8 D_80A53B58_jp[][2];
extern u8 D_80A53B78_jp[];
extern Gfx D_6004A68[];

void func_80A53950_jp(EffectInstance* e, Game_Play* play) {
    s16 frame = 15 - e->timer;
    s32 tex0 = D_80A53B58_jp[frame][0];
    s32 tex1 = D_80A53B58_jp[frame][1];
    u8 alpha;

    e->scale.x = EC->calc_adjust_proc(
        frame, 0, 15, 0.005f, e->offset.x);

    alpha = (s32)EC->calc_adjust_proc(
        frame, 8, 15, 255.0f, 120.0f);

    e->scale.y = e->scale.z = e->scale.x;

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(
        &play->state, &e->position, &e->scale);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(
                   D_80A53B30_jp[tex0]));
    gSPSegment(POLY_XLU_DISP++, 9,
               Lib_SegmentedToVirtual(
                   D_80A53B30_jp[tex1]));

    gDPSetPrimColor(POLY_XLU_DISP++, 0,
                    D_80A53B78_jp[frame],
                    255, 255, 255, alpha);

    gSPDisplayList(POLY_XLU_DISP++, D_6004A68);

    CLOSE_DISPS(play->state.gfxCtx);
}
