#include "global.h"
#include "683030.h"
#include "m_time.h"
#include "m_lib.h"
#include "ef_effect_overlay.h"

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009322F0/ovl__009322F0/func_80A7251C_jp.s")
