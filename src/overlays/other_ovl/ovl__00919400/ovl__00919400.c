#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_bush_yuki. Native values retained. */
void func_80A51960_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x34, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00919400/ovl__00919400/func_80A519F4_jp.s")

/* GameCube visual-effect counterpart: ef_bush_yuki. Native values retained. */
void func_80A51B18_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

extern Gfx D_60019B8[];

void func_80A51B68_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed;
    u8 alpha;

    elapsed = 30 - e->timer;
    alpha = (s32)EC->calc_adjust_proc(
        elapsed, 16, 30, 200.0f, 0.0f);

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    EC->auto_matrix_xlu_proc(
        &play->state, &e->position, &e->scale);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    40, 40, 40, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_60019B8);

    CLOSE_DISPS(play->state.gfxCtx);
}
