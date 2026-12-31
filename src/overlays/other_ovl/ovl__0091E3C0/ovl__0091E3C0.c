#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_steam. Native values retained. */
void func_80A56920_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x3F, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

/* GameCube visual-effect counterpart: ef_steam. Native values retained. */
void func_80A569B4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    s16* angle_p = (s16*)ct_arg;
    f32 speed = fqrand() * 2.0f + 1.0f;

    e->scale.x = 0.005f;
    e->offset.x = 0.02f;

    e->velocity.y = -(fqrand() * 6.0f) - 3.0f;
    e->velocity.x = sin_s(*angle_p) * speed;
    e->velocity.z = cos_s(*angle_p) * speed;

    e->acceleration.y = 0.5f;
    e->timer = 15;
}

/* GameCube visual-effect counterpart: ef_steam. Native values retained. */
void func_80A56A78_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);

    e->velocity.x *= 0.8f;
    e->velocity.y *= 0.8f;
    e->velocity.z *= 0.8f;
}

extern void* D_80A56C90_jp[];
extern u8 D_80A56CA0_jp[][2];
extern u8 D_80A56CC0_jp[];
extern Gfx D_6004A68[];

void func_80A56AF8_jp(EffectInstance* e, Game_Play* play) {
    s16 frame = 15 - e->timer;
    s32 tex0 = D_80A56CA0_jp[frame][0];
    s32 tex1 = D_80A56CA0_jp[frame][1];

    e->scale.x = EC->calc_adjust_proc(
        frame, 0, 15, 0.005f, e->offset.x);
    e->scale.y = e->scale.x;
    e->scale.z = e->scale.x;

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(
        &play->state, &e->position, &e->scale);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(
                   D_80A56C90_jp[tex0]));
    gSPSegment(POLY_XLU_DISP++, 9,
               Lib_SegmentedToVirtual(
                   D_80A56C90_jp[tex1]));

    gDPSetPrimColor(POLY_XLU_DISP++, 0,
                    D_80A56CC0_jp[frame],
                    255, 255, 255, 255);

    gSPDisplayList(POLY_XLU_DISP++, D_6004A68);

    CLOSE_DISPS(play->state.gfxCtx);
}
