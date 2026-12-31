#include "global.h"
#include "m_rcp.h"
#include "gfx.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_lovelove_heart. Native values retained. */
void func_80A32460_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x15, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_lovelove_heart. Native values retained. */
void func_80A324E8_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    EC->random_first_speed_proc(&e->velocity,
                                1.1f, 170.0f, 0.0f);

    e->timer = 60;

    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;

    e->specific[0] = 0;

    e->acceleration.x = 0.0f;
    e->acceleration.y = 0.0f;
    e->acceleration.z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F9F00/ovl__008F9F00/func_80A32564_jp.s")

extern Gfx D_6009EB8[];

/* GameCube counterpart: eLoveH_dw. The N64 uses a second sine at a half-turn offset. */
void func_80A32600_jp(EffectInstance* e, Game_Play* play) {
    xyz_t* position = &e->position;
    xyz_t* scale = &e->scale;
    s16 timer = 60 - e->timer;
    s16 angle = e->specific[0];
    f32 sin = sin_s(angle);
    f32 opposite = sin_s(angle + 0x8000);
    f32 temp1;
    f32 temp2;
    f32 temp3;
    u8 alpha;

    temp1 = EC->calc_adjust_proc(
        timer, 0, 60, 0.0f, 0.01f);
    temp2 = EC->calc_adjust_proc(
        timer, 0, 15, 1.3499999f, 0.85f);
    temp3 = EC->calc_adjust_proc(
        timer, 0, 15, 0.050000012f, 0.54999995f);
    alpha = (s8)EC->calc_adjust_proc(
        timer, 30, 60, 255.0f, 0.0f);

    scale->x = temp1 *
        (temp3 + ((sin + 1.0f) * 0.5f *
                  (temp2 - temp3)));
    scale->y = temp1 *
        (temp3 + ((opposite + 1.0f) * 0.5f *
                  (temp2 - temp3)));
    scale->z = temp1;

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(
        &play->state, position, scale);

    gDPSetPrimColor(POLY_XLU_DISP++,
                    0, 255, 255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_6009EB8);

    CLOSE_DISPS(play->state.gfxCtx);
}
