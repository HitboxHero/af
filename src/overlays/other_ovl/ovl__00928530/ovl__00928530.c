#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "m_rcp.h"

void func_80A68290_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    EC->make(0x48, pos, NULL, play, NULL, item_name, prio, 0, 0);
}

void func_80A68318_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    f32 scale;
    e->timer = 8;
    scale = 0.01f;
    e->scale.x = scale;
    e->scale.y = scale;
    e->scale.z = scale;
}

void func_80A68344_jp(EffectInstance* e, Game_Play* play) {
}

extern void* D_80A68498_jp[];
extern Gfx D_60131A8[];

void func_80A68354_jp(EffectInstance* e, Game_Play* play) {
    s16 index = 8 - e->timer;
    xyz_t scale = e->scale;
    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y, e->position.z, 0);
    Matrix_scale(scale.x, scale.y, scale.z, 1);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPSegment(POLY_XLU_DISP++, 8, Lib_SegmentedToVirtual(D_80A68498_jp[index]));
    gSPDisplayList(POLY_XLU_DISP++, D_60131A8);
    CLOSE_DISPS(play->state.gfxCtx);
}
