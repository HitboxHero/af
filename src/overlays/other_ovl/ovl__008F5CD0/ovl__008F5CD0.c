#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* Native visual-effect registration and positional offset. */
void func_80A2E230_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    xyz_t offset;
    offset.x = 0.0f;
    offset.y = -10.0f;
    offset.z = 0.0f;
    EC->make(0xc, pos, &offset, play, NULL, item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_buruburu.c:constructor. Native values retained. */
void func_80A2E2D4_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->scale.x = 0.01f;
    e->scale.y = 0.01f;
    e->scale.z = 0.01f;
    e->timer = 4;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5CD0/ovl__008F5CD0/func_80A2E300_jp.s")

extern f32 D_FLT_80A2E458_jp[];
extern f32 D_FLT_80A2E460_jp[];
extern void* D_80A2E468_jp[];
extern Gfx D_6001348[];

void func_80A2E34C_jp(EffectInstance* e,
                      Game_Play* play) {
    s16 index = e->timer & 1;
    xyz_t* position = &e->position;
    xyz_t* scale = &e->scale;
    xyz_t* offset = &e->offset;

    e->scale.x = D_FLT_80A2E458_jp[index];
    e->scale.z = D_FLT_80A2E460_jp[index];

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(
        &play->state, position, scale, offset);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(
                   D_80A2E468_jp[index]));

    gSPDisplayList(POLY_XLU_DISP++, D_6001348);

    CLOSE_DISPS(play->state.gfxCtx);
}
