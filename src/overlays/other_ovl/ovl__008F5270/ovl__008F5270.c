#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

extern xyz_t D_80A2DB28_jp;

void func_80A2D7D0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t offset = D_80A2DB28_jp;

    pos.y += 15.0f;
    sMath_RotateY(&offset, angle * 9.587380191e-05f);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    EC->make(0x0A, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F5270/ovl__008F5270/func_80A2D8E4_jp.s")

void func_80A2D934_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 18, 10);
}

extern u8 D_80A2DB34_jp[];
extern u8 D_80A2DB48_jp[];
extern void* D_80A2DB54_jp[];
extern Gfx D_6008648[];

void func_80A2D96C_jp(EffectInstance* e, Game_Play* play) {
    s16 frame;
    void* texture;
    xyz_t* position = &e->position;
    xyz_t* scale = &e->scale;

    if (e->state == 0) {
        frame = 18 - e->timer;
        texture = D_80A2DB54_jp[D_80A2DB34_jp[frame]];

        scale->x = EC->calc_adjust_proc(
            frame, 0, 4, 0.0f, 0.0065f);
        scale->y = EC->calc_adjust_proc(
            frame, 0, 4, 0.0f, 0.00975f);
    } else {
        frame = 10 - e->timer;
        texture = D_80A2DB54_jp[D_80A2DB48_jp[frame]];

        scale->x = 0.0065f;
        scale->y = 0.00975f;
    }

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_offset_proc(
        &play->state, position, scale, &e->offset);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(texture));

    gSPDisplayList(POLY_XLU_DISP++, D_6008648);

    CLOSE_DISPS(play->state.gfxCtx);
}
