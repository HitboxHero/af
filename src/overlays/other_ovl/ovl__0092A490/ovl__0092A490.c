#include "global.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"

extern s16 D_80A6A418_jp[];

void func_80A6A1F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x4A, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}
void func_80A6A280_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = D_80A6A418_jp[effect->arg0];
}
void func_80A6A2A8_jp(EffectInstance* effect, Game_Play* play) {
}
void func_80A6A2B8_jp(s16* value) {
    if (*value < 0) {
        *value = 0;
    } else if (*value >= 3) {
        *value = 2;
    }
}
extern f32 D_FLT_80A6A420_jp[];
extern Gfx* D_80A6A42C_jp[];

void func_80A6A2E0_jp(EffectInstance* e, Game_Play* play) {
    GraphicsContext* gfx;
    f32 scale;

    OPEN_DISPS(gfx = play->state.gfxCtx);

    func_80A6A2B8_jp(&e->arg0);
    scale = D_FLT_80A6A420_jp[e->arg0];

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x,
                     e->position.y,
                     e->position.z,
                     MTXMODE_NEW);

    Matrix_mult(&play->billboardMtxF, MTXMODE_APPLY);
    Matrix_scale(scale, scale, scale, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    255, 255, 255, 190);

    gSPDisplayList(POLY_XLU_DISP++,
                   D_80A6A42C_jp[e->arg0]);

    CLOSE_DISPS(play->state.gfxCtx);
}
