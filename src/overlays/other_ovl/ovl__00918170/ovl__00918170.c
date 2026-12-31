#include "global.h"
#include "m_rcp.h"
#include "m_debug.h"
#include "sys_matrix.h"
#include "683030.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A506D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x31, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A50758_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 8;
    e->position.y += 0.5f;

    e->scale.x = 0.008f;
    e->scale.y = 0.008f;
    e->scale.z = 0.008f;

    e->velocity.x = 0.0f;
    e->velocity.y = 1.0f;
    e->velocity.z = 0.0f;

    e->acceleration.x = 0.0f;
    e->acceleration.y = -0.04f;
    e->acceleration.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_yukihane. Native values retained. */
void func_80A507C4_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

extern void* D_80A509B8_jp[];
extern Gfx D_6016768[];

void func_80A50814_jp(EffectInstance* e, Game_Play* play) {
    s16 frame = 8 - e->timer;

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);
    Matrix_RotateX(-0x2000, MTXMODE_APPLY);

    Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                 (MYKREG(20) * 0.01f + 1.0f) * e->scale.z, MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(D_80A509B8_jp[frame]));

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 130,
                    50, 80, 120, 230);
    gDPSetEnvColor(POLY_XLU_DISP++, 0, 0, 0, 255);
    gSPDisplayList(POLY_XLU_DISP++, D_6016768);

    CLOSE_DISPS(play->state.gfxCtx);
}
