#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"
#include "evw_anime.h"

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
    s16 unk_1C; /* Unused by the native constructor; also present in the GameCube data type. */
} EffectMotionArgs;

#define eTumbleDust_init func_80A535E0_jp
void eTumbleDust_init(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EffectMotionArgs data;
    f32 angleRad = angle * 9.587380191e-05f;

    data.velocity.x = 0.0f;
    data.velocity.y = 1.0f;

    if (arg1 == 1) {
        data.velocity.z = 7.5f;
    } else if (arg1 == 5 || arg1 == 7) {
        data.velocity.z = 11.0f;
    } else if (arg1 == 6 || arg1 == 8) {
        data.velocity.z = 11.0f;
    } else if (arg1 == 9) {
        data.velocity.z = 6.0f;
    } else {
        data.velocity.z = 7.0f;
    }

    data.acceleration.x = 0.0f;
    data.acceleration.y = 0.2f;
    data.acceleration.z = -0.2f;
    data.scale = 0.005f;

    EC->vector_rotate_y_proc(&data.velocity, angleRad);
    EC->vector_rotate_y_proc(&data.acceleration, angleRad);
    EC->make(0x38, pos, NULL, play, &data, item_name, prio, arg0, arg1);
}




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
