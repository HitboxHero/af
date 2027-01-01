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
