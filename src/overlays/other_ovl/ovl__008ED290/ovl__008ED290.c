#include "global.h"
#include "gfx.h"
#include "color.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

typedef struct {
    xyz_t velocity;
    xyz_t acceleration;
    f32 scale;
} EffectMotionData;

void func_80A257F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EffectMotionData data;
    xyz_t offset;

    data.velocity.x = 0.0f;
    data.velocity.y = 2.0f;
    data.velocity.z = 0.0f;

    data.acceleration.x = 0.0f;
    data.acceleration.y = -0.2f;
    data.acceleration.z = 0.0f;

    data.scale = 1.0f;

    offset.x = 0.0f;
    offset.y = 4.0f;
    offset.z = 6.0f;

    EC->make(0, pos, &offset, play, &data,
             item_name, prio, 0, 0);
}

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

extern Color_RGBA8 D_80A25A98_jp[];
extern f32 D_FLT_80A25AB4_jp[];
extern u8 obj_w_douzou_g1_tex_pic_i4[];

void func_80A25978_jp(EffectInstance* e, Game_Play* play) {
    xyz_t* position = &e->position;
    xyz_t* scale = &e->scale;
    xyz_t* offset = &e->offset;
    s16 idx = 7 - e->timer;

    e->scale.x = D_FLT_80A25AB4_jp[idx];
    e->scale.y = D_FLT_80A25AB4_jp[idx];
    e->scale.z = D_FLT_80A25AB4_jp[idx];

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(&play->state,
                                    position,
                                    scale,
                                    offset);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    D_80A25A98_jp[idx].r,
                    D_80A25A98_jp[idx].g,
                    D_80A25A98_jp[idx].b,
                    D_80A25A98_jp[idx].a);

    gSPDisplayList(POLY_XLU_DISP++, obj_w_douzou_g1_tex_pic_i4);

    CLOSE_DISPS(play->state.gfxCtx);
}
