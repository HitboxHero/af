#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_neboke_awa. Native values retained. */
void func_80A376D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x25, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FF170/ovl__008FF170/func_80A37764_jp.s")

/* GameCube visual-effect counterpart: ef_neboke_awa. Native values retained. */
void func_80A37A48_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

extern f32 D_FLT_80A37C28_jp[];
extern f32 D_FLT_80A37C60_jp[];
extern Gfx D_600B1B8[];

void func_80A37A98_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed = 30 - e->timer;
    f32 baseScale;
    f32 scale;
    u8 alpha;

    baseScale = D_FLT_80A37C60_jp[e->specific[1]] * D_FLT_80A37C28_jp[e->specific[2]];

    scale = EC->calc_adjust_proc(
        elapsed, 0, 4, 0.0f, baseScale);

    if (e->arg1 == 1) {
        scale *= 1.6f;
    }

    e->scale.x = scale;
    e->scale.y = scale;
    e->scale.z = scale;

    if (elapsed == 29) {
        scale = baseScale * 1.2f;
        e->scale.x = scale;
        e->scale.y = scale;
        e->scale.z = scale;
        alpha = 200;
    } else {
        alpha = 255;
    }

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(
        &play->state, &e->position, &e->scale);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_600B1B8);

    CLOSE_DISPS(play->state.gfxCtx);
}
