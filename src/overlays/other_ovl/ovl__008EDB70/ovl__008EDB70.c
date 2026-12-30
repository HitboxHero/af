#include "global.h"
#include "ef_effect_overlay.h"

void func_80A260D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5D, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A26160_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 12;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EDB70/ovl__008EDB70/func_80A26178_jp.s")

extern Gfx D_60021D8[];

void func_80A2621C_jp(EffectInstance* e, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);
    EC->auto_matrix_xlu_proc(&play->state, &e->position, &e->scale);
    gDPSetEnvColor(POLY_XLU_DISP++, 255, 255, 0, 255);
    gSPDisplayList(POLY_XLU_DISP++, D_60021D8);
    CLOSE_DISPS(play->state.gfxCtx);
}
