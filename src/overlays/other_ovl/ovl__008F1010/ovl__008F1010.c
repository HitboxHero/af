#include "global.h"
#include "683030.h"
#include "sys_matrix.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube equivalent: eMotiyuge_init. Native timing and arguments retained. */
void func_80A29570_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x69, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube equivalent: eMotiyuge_ct. Native timing and arguments retained. */
void func_80A29600_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->specific[0] = (s16)(fqrand2() * 40.0f *
                           182.0444489f);
    e->specific[1] = 0;
    e->scale.x = 0.0006f;
    e->scale.y = 0.0006f;
    e->scale.z = 0.0006f;
    e->timer = 15;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F1010/ovl__008F1010/func_80A29670_jp.s")

extern u8* D_80A29920_jp[];
extern Gfx D_600AB88[];
void func_80A297AC_jp(EffectInstance* e, Game_Play* play) {
    GraphicsContext* __gfxCtx;
    u8* tex = D_80A29920_jp[e->specific[1]];
    u8 alpha = (s32)EC->calc_adjust_proc(
        e->timer, 0, 8, 0.0f, 100.0f);

    __gfxCtx = play->state.gfxCtx;

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);

    Matrix_mult(&play->billboardMtxF, MTXMODE_APPLY);
    Matrix_RotateZ(e->specific[0], MTXMODE_APPLY);

    Matrix_scale(e->scale.x, e->scale.y, e->scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(tex));

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    255, 255, 255, alpha);

    gSPDisplayList(POLY_XLU_DISP++, D_600AB88);

}
