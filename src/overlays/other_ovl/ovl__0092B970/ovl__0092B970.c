#include "m_rcp.h"
#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A6B6D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x4B, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0092B970/ovl__0092B970/func_80A6B764_jp.s")

void func_80A6B9D0_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);

    e->velocity.x *= 0.85f;
    e->velocity.y *= 0.85f;
    e->velocity.z *= 0.85f;
}

extern Gfx D_6008158[];

void func_80A6BA50_jp(EffectInstance* e, Game_Play* play) {
    GraphicsContext* gfx;
    u8 alpha = (s32)EC->calc_adjust_proc(
        e->timer, 0, 5, 0.0f, 255.0f);

    e->scale.y = e->scale.z = e->scale.x =
        EC->calc_adjust_proc(
            e->timer, 13, 20, e->offset.y, e->offset.x);

    gfx = play->state.gfxCtx;

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_mult(&play->billboardMtxF, MTXMODE_APPLY);
    Matrix_RotateZ(e->specific[0], MTXMODE_APPLY);

    Matrix_scale(e->scale.x, e->scale.y, e->scale.z,
                 MTXMODE_APPLY);

    OPEN_DISPS(gfx);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    255, 255, 100, alpha);

    gSPDisplayList(POLY_XLU_DISP++, D_6008158);

    CLOSE_DISPS(gfx);
}
