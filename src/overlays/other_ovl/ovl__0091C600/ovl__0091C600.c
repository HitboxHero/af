#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A54B60_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x3B, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C600/ovl__0091C600/func_80A54BF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091C600/ovl__0091C600/func_80A54DD8_jp.s")

extern void* D_80A551D0_jp[];
extern Gfx D_600A898[];
extern void _texture_z_light_fog_prim_xlu(GraphicsContext* gfxCtx);

void func_80A55040_jp(EffectInstance* e, Game_Play* play) {
    e->scale.y = e->scale.z = e->scale.x = EC->calc_adjust_proc(e->timer, 0, 20, 0.004f, 0.008f);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    OPEN_DISPS(play->state.gfxCtx);
    EC->auto_matrix_xlu_proc(&play->state, &e->position, &e->scale);
    gSPSegment(POLY_XLU_DISP++, 8, Lib_SegmentedToVirtual(D_80A551D0_jp[e->specific[0]]));
    gSPDisplayList(POLY_XLU_DISP++, D_600A898);
    CLOSE_DISPS(play->state.gfxCtx);
}
