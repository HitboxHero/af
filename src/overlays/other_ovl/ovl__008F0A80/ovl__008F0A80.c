#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A28FE0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x4F, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F0A80/ovl__008F0A80/func_80A29074_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F0A80/ovl__008F0A80/func_80A2918C_jp.s")

extern u8 D_6004210[];
extern u8 D_6004610[];
extern Gfx D_6004188[];

void func_80A29354_jp(EffectInstance* effect, Game_Play* play) {
    void* texture;
    u8 alpha;

    alpha = (s32)EC->calc_adjust_proc(
        effect->timer, 0, 4, 0.0f, 220.0f);

    if (effect->timer & 4) {
        texture = D_6004210;
    } else {
        texture = D_6004610;
    }

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(
        &play->state, &effect->position,
        &effect->scale, &effect->offset);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    40, 30, 40, alpha);
    gDPSetEnvColor(POLY_XLU_DISP++, 100, 100, 255, 255);
    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(texture));
    gSPDisplayList(POLY_XLU_DISP++, D_6004188);

    CLOSE_DISPS(play->state.gfxCtx);
}
