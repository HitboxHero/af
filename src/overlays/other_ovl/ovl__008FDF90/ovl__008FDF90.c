#include "global.h"
#include "gfx.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A364F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } data;

    pos.y += 16.0f;
    data.angle = angle;

    EC->make(0x21, pos, NULL, play, &data,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FDF90/ovl__008FDF90/func_80A36598_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FDF90/ovl__008FDF90/func_80A36628_jp.s")

extern Gfx D_600A0A8[];

/* GameCube visual-effect counterpart: ef_lovelove2 eLL2_dw. */
void func_80A366A4_jp(EffectInstance* e, Game_Play* play) {
    xyz_t* scale = &e->scale;
    xyz_t* pos = &e->position;
    xyz_t* offset = &e->offset;
    s16 elapsed = 56 - e->timer;
    s16 angle = e->specific[1];
    f32 x = sin_s(angle);
    f32 y = sin_s(angle + 0x8000);
    f32 base;
    f32 upper;
    f32 lower;
    u8 alpha;

    base = EC->calc_adjust_proc(elapsed, 0, 15, 0.003f, 0.014f);
    upper = EC->calc_adjust_proc(elapsed, 0, 15, 1.0125f, 0.6375f);
    lower = EC->calc_adjust_proc(elapsed, 0, 15, 0.037499964f, 0.412499964f);
    alpha = (s8)EC->calc_adjust_proc(elapsed, 48, 56, 255.0f, 0.0f);

    scale->x = ((x + 1.0f) * 0.5f * (upper - lower) + lower) * base;
    scale->y = ((y + 1.0f) * 0.5f * (upper - lower) + lower) * base;

    scale->z = base;

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(&play->state, pos, scale, offset);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255, 255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_600A0A8);

    CLOSE_DISPS(play->state.gfxCtx);
}
