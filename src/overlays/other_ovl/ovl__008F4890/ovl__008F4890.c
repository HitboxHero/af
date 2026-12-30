#include "global.h"
#include "m_actor.h"
#include "m_player_lib.h"
#include "gfx.h"
#include "m_field_info.h"
#include "m_lib.h"
#include "sys_math3d.h"
#include "ef_effect_overlay.h"

void func_80A2CDF0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x51, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

extern xyz_t ZeroVec;

void func_80A2CE80_jp(EffectInstance* e,
                      Game_Play* play, void* data) {
    xyz_t* position;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    position = &e->position;

    e->offset = *position;
    *position = player->world.pos;

    e->position.y += 20.0f;
    e->position.x += 10.0f * sin_s(player->world.rot.y);
    e->position.z += 10.0f * cos_s(player->world.rot.y);

    e->acceleration = *position;
    e->scale = ZeroVec;
    e->timer = 18;
    e->specific[0] = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4890/ovl__008F4890/func_80A2CF88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4890/ovl__008F4890/func_80A2D158_jp.s")
