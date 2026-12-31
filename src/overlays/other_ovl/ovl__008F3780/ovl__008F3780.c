#include "global.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A2BCE0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5A, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F3780/ovl__008F3780/func_80A2BD74_jp.s")

void func_80A2BFAC_jp(EffectInstance* e, Game_Play* play) {
    e->position.x += e->velocity.x;
    e->position.y += e->velocity.y;
    e->position.z += e->velocity.z;

    e->velocity.y += -0.4f;
    xyz_t_mult_v(&e->velocity, 0.9f);

    e->scale.x += e->acceleration.x;
    e->scale.y += e->acceleration.y;
    e->scale.z += e->acceleration.z;

    e->acceleration.y += -0.4f;
    xyz_t_mult_v(&e->acceleration, 0.9f);

    e->velocity.x +=
        (fqrand() * 0.3f) * sin_s(e->specific[0]);
    e->acceleration.x +=
        (fqrand() * 0.3f) * sin_s(e->specific[0]);

    e->specific[0] += e->specific[1];
}

extern Gfx D_60026E0[];

void func_80A2C0E0_jp(EffectInstance* e, xyz_t* pos,
                      Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    Matrix_translate(pos->x, pos->y, pos->z, MTXMODE_NEW);

    Matrix_RotateVector(e->specific[0], &e->offset,
                        MTXMODE_APPLY);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * 0.003f,
                 (MYKREG(20) * 0.01f + 1.0f) * 0.003f,
                 (MYKREG(20) * 0.01f + 1.0f) * 0.003f,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(POLY_XLU_DISP++, D_60026E0);

    CLOSE_DISPS(play->state.gfxCtx);
}

extern u8 D_80A2C344_jp[][2][3];

void func_80A2C1D0_jp(EffectInstance* e, Game_Play* play) {
    u8 alpha = (s32)EC->calc_adjust_proc(
        e->timer, 0, 5, 0.0f, 255.0f);
    s32 i = e->arg0;

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    if (i > 3) {
        i = 3;
    }

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    D_80A2C344_jp[i][0][0],
                    D_80A2C344_jp[i][0][1],
                    D_80A2C344_jp[i][0][2],
                    alpha);

    gDPSetEnvColor(POLY_XLU_DISP++,
                   D_80A2C344_jp[i][1][0],
                   D_80A2C344_jp[i][1][1],
                   D_80A2C344_jp[i][1][2],
                   255);

    func_80A2C0E0_jp(e, &e->position, play);
    func_80A2C0E0_jp(e, &e->scale, play);

    CLOSE_DISPS(play->state.gfxCtx);
}
