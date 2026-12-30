#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register eating visual effect with zero velocity. */
void func_80A2F140_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name) {
    xyz_t velocity;
    velocity.z = velocity.y = velocity.x = 0.0f;
    EC->make(0x6A, pos, &velocity, play, &angle, item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F6BE0/ovl__008F6BE0/func_80A2F1E0_jp.s")

/* GameCube visual-effect counterpart: ef_taberu.c:move. Native values retained. */
void func_80A2F304_jp(EffectInstance* e, Game_Play* play) {
    e->specific[0]++;
}

extern Gfx* D_80A2F3B0_jp[4];

void func_80A2F31C_jp(EffectInstance* e, Game_Play* play) {
    s16 idx = (e->specific[0] & 7) >> 1;
    OPEN_DISPS(play->state.gfxCtx);
    EC->auto_matrix_xlu_offset_proc(&play->state, &e->position, &e->scale, &e->offset);
    gSPDisplayList(POLY_XLU_DISP++, D_80A2F3B0_jp[idx]);
    CLOSE_DISPS(play->state.gfxCtx);
}
