#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A299D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x02, pos, NULL, play, &angle,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1470/ovl__008F1470/func_80A29A5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1470/ovl__008F1470/func_80A29B10_jp.s")

extern Gfx D_600ADE8[];

void func_80A29B20_jp(EffectInstance* e, Game_Play* play) {
    s16 elapsed = 20 - e->timer;
    u8 green;
    u8 alpha;
    u8 red;

    green = (s32)EC->calc_adjust_proc(
        elapsed, 0, 10, 255.0f, 50.0f);
    alpha = (s32)EC->calc_adjust_proc(
        elapsed, 10, 21, 255.0f, 0.0f);
    red = (s32)EC->calc_adjust_proc(
        elapsed, 0, 10, 255.0f, 100.0f);

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(
        &play->state, &e->position, &e->scale, &e->offset);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 128,
                    255, green, 50, alpha);
    gDPSetEnvColor(POLY_XLU_DISP++, red, 30, 30, 255);
    gSPDisplayList(POLY_XLU_DISP++, D_600ADE8);

    CLOSE_DISPS(play->state.gfxCtx);
}
