#include "global.h"
#include "683030.h"
#include "m_time.h"
#include "m_lib.h"
#include "ef_effect_overlay.h"
#include "sys_matrix.h"
#include "m_rcp.h"

void func_80A72050_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x4D, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A720E0_jp(EffectInstance* e, Game* game,
                      void* ct_arg) {
    Game_Play* play = (Game_Play*)game;
    xyz_t* offset;
    Camera2* camera = &play->camera;
    f32 dist = search_position_distance(&camera->unk0,
                                        &camera->unk4);

    e->scale.x = 0.010299999f;
    e->scale.y = 0.0095f;
    e->scale.z = 0.0095f;

    if (e->arg0 == 2 || e->arg0 == 1) {
        e->velocity = ZeroVec;
        e->velocity.y = 1.5f;
        e->acceleration = ZeroVec;
        e->acceleration.y = -0.2f;
        e->timer = 20;
    } else if (e->arg0 == 3) {
        e->velocity = ZeroVec;
        e->acceleration = ZeroVec;
        e->timer = 7;
    } else {
        e->velocity = ZeroVec;
        e->acceleration = ZeroVec;
        e->timer = 41;
    }

    e->specific[1] = 0;
    e->specific[2] = 0;

    offset = &e->offset;
    xyz_t_sub(&camera->unk0, &camera->unk4, offset);
    xyz_t_mult_v(offset, 1.0f / dist);

    e->specific[0] = common_data.time.season;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009322F0/ovl__009322F0/func_80A72288_jp.s")

extern void* func_80088CD0_jp(void);
extern Gfx D_6015C20[];
extern Gfx D_6015F38[];
extern Gfx D_6015908[];

void func_80A7251C_jp(EffectInstance* e, Game_Play* play) {
    xyz_t* offset;
    void* palette = (u8*)func_80088CD0_jp() + 0xE0;
    s16 elapsed = 20 - e->timer;
    u8 alpha;

    offset = &e->offset;
    if (e->arg0 == 2 || e->arg0 == 1) {
        alpha = (s32)EC->calc_adjust_proc(
            elapsed, 0, 20, 255.0f, 0.0f);
    } else {
        alpha = (s32)EC->calc_adjust_proc(
            e->timer, 0, 4, 0.0f, 255.0f);
    }

    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y + 3.0f,
                     e->position.z + 3.0f, MTXMODE_NEW);
    Matrix_RotateVector(e->specific[1], offset,
                        MTXMODE_APPLY);
    Matrix_scale(e->scale.x, e->scale.y, e->scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(palette));
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                    255, 255, 255, alpha);

    if (e->specific[0] == 3) {
        gSPDisplayList(POLY_XLU_DISP++, D_6015C20);
    } else if (common_data.time.termIdx == 4) {
        gSPDisplayList(POLY_XLU_DISP++, D_6015F38);
    } else {
        gSPDisplayList(POLY_XLU_DISP++, D_6015908);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}
