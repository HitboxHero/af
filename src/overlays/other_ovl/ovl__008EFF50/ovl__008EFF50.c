#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
} EffectMotionData;

/* GameCube eDT_init; preserve native type-dependent velocity and scale. */
#define eDT_init func_80A284B0_jp
void eDT_init(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    f32 rad;
    EffectMotionData data;
    s32 type = arg1;

    data.velocity.x = 0.0f;

    if (type != 4) {
        data.velocity.y = 2.0f;
    } else {
        data.velocity.y = 0.0f;
        pos.y += 5.0f;
    }

    if (type == 8) {
        data.velocity.z = -4.0f;
    } else if (type == 1) {
        data.velocity.z = -3.0f;
    } else if (type == 2) {
        data.velocity.z = -2.0f;
    } else if (type == 3 || type == 5) {
        data.velocity.z = 0.0f;
    } else if (type == 0) {
        data.velocity.z = 1.0f;
        pos.x += 15.0f * sin_s(angle);
        pos.z += 15.0f * cos_s(angle);
        pos.y += -15.0f;
    } else if (type == 9) {
        data.velocity.z = 1.5f;
        pos.x += 25.0f * sin_s(angle);
        pos.z += 25.0f * cos_s(angle);
    } else {
        data.velocity.z = 0.5f;
    }

    if (type == 4) {
        data.acceleration.x = 0.0f;
        data.acceleration.y = 0.4f;
        data.acceleration.z = 0.0f;
    } else if (type == 0) {
        data.acceleration = ZeroVec;
    } else {
        data.acceleration.x = 0.0f;
        data.acceleration.y = -0.2f;
        data.acceleration.z = 0.3f;
    }

    if (type == 4) {
        data.scale = 0.015f;
    } else if (type == 0 || type == 9) {
        data.scale = 0.007f;
    } else {
        data.scale = 0.01f;
    }

    rad = angle * 9.587380191e-05f;
    EC->vector_rotate_y_proc(&data.velocity, rad);
    EC->vector_rotate_y_proc(&data.acceleration, rad);

    EC->make(1, pos, NULL, play, &data,
             item_name, prio, arg0, type);
}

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

extern u8* D_80A28B30_jp[];
extern u8 D_80A28B58_jp[][4];
extern u8 D_80A28B80_jp[][2];
extern u8 D_80A28B94_jp[];
extern u8 D_80A28BA0_jp[];
extern Gfx D_6004A68[];

/* GameCube eDT_dw; native timer and ten terrain colors. */
void func_80A2890C_jp(EffectInstance* e, Game_Play* play) {
    Game* game = &play->state;
    s16 counter = 9 - e->timer;
    xyz_t* pos = &e->position;
    xyz_t* scale = &e->scale;
    s32 tex0;
    s32 tex1;

    tex0 = D_80A28B80_jp[counter][0];
    tex1 = D_80A28B80_jp[counter][1];

    OPEN_DISPS(game->gfxCtx);

    EC->auto_matrix_xlu_proc(game, pos, scale);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(D_80A28B30_jp[tex0]));
    gSPSegment(POLY_XLU_DISP++, 9,
               Lib_SegmentedToVirtual(D_80A28B30_jp[tex1]));

    if (e->arg1 >= 0 && e->arg1 < 10) {
        gDPSetPrimColor(POLY_XLU_DISP++, 0,
                        D_80A28BA0_jp[counter],
                        D_80A28B58_jp[e->arg1][0],
                        D_80A28B58_jp[e->arg1][1],
                        D_80A28B58_jp[e->arg1][2],
                        D_80A28B94_jp[counter]);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0,
                        D_80A28BA0_jp[counter],
                        255, 255, 255,
                        D_80A28B94_jp[counter]);
    }

    gSPDisplayList(POLY_XLU_DISP++, D_6004A68);

    CLOSE_DISPS(game->gfxCtx);
}
