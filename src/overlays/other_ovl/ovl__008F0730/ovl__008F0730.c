#include "global.h"
#include "gfx.h"
#include "color.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube equivalent: eDouzou_Light_init. Native timing and arguments retained. */
void func_80A28C90_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x66, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube equivalent: eDouzou_Light_ct. Native timing and arguments retained. */
void func_80A28D20_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    switch (e->arg0) {
        case 0:
            e->offset.x = 0.012f;
            break;
        case 1:
            e->offset.x = 0.011f;
            break;
        case 2:
            e->offset.x = 0.010f;
            break;
        default:
            e->offset.x = 0.009f;
            break;
    }
    e->timer = 12;
}

/* GameCube equivalent: eDouzou_Light_mv. Native timing and arguments retained. */
void func_80A28D90_jp(EffectInstance* e, Game_Play* play) {
    if (e->timer > 6) {
        e->scale.x = EC->calc_adjust_proc(
            e->timer, 6, 12, e->offset.x, 0.0f);
    } else {
        e->scale.x = EC->calc_adjust_proc(
            e->timer, 0, 6, 0.0f, e->offset.x);
    }
    e->scale.y = e->scale.z = e->scale.x;
}

extern Gfx D_60021D8[];

void func_80A28E2C_jp(EffectInstance* e, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(&play->state,
                             &e->position, &e->scale);

    switch (e->arg0) {
        case 0:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 255, 0, 255);
            break;

        case 1:
            gDPSetEnvColor(POLY_XLU_DISP++, 200, 255, 255, 255);
            break;

        case 2:
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 100, 100, 255);
            break;

        default:
            gDPSetEnvColor(POLY_XLU_DISP++, 100, 255, 100, 255);
            break;
    }

    gSPDisplayList(POLY_XLU_DISP++, D_60021D8);

    CLOSE_DISPS(play->state.gfxCtx);
}
