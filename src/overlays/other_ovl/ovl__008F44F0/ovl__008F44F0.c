#include "global.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Register visual effect with signed angle, using the native effect ID. */
void func_80A2CA50_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x6C, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F44F0/ovl__008F44F0/func_80A2CAE4_jp.s")

/* GameCube visual-effect counterpart: ef_kasamizutama.c:move. Native values retained. */
void func_80A2CC00_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

extern f32 D_FLT_80A2CD50_jp[];
extern u8 D_600A930[];
extern Gfx D_600A898[];

void func_80A2CC50_jp(EffectInstance* e, Game_Play* play) {
    s16 frame = 10 - e->timer;

    e->scale.x = e->scale.y = e->scale.z =
        D_FLT_80A2CD50_jp[frame] * 0.005f;

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(&play->state,
                             &e->position,
                             &e->scale);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(D_600A930));
    gSPDisplayList(POLY_XLU_DISP++, D_600A898);

    CLOSE_DISPS(play->state.gfxCtx);
}
