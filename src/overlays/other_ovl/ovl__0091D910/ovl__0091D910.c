#include "global.h"
#include "m_collision_bg.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A55E70_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x3D, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091D910/ovl__0091D910/func_80A55F04_jp.s")

void func_80A560F8_jp(EffectInstance* e, Game_Play* play) {
    e->offset.x = e->position.y;
    e->offset.z = e->offset.y;
    e->offset.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, e->position, 0.0f);
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
    e->specific[0] += e->specific[1];
    e->specific[2] += e->specific[3];
    if (e->position.y < e->offset.y && e->offset.y <= e->offset.x && e->velocity.y < 0.0f) {
        e->position.y = e->offset.y;
        e->velocity.x *= 0.6f;
        e->velocity.y *= -0.6f;
        e->velocity.z *= 0.6f;
        e->specific[1] >>= 1;
        e->specific[3] >>= 1;
    }
    if (e->position.y < e->offset.y && e->offset.z <= e->position.y) {
        e->position.x -= e->velocity.x;
        e->position.y -= e->velocity.y;
        e->position.z -= e->velocity.z;
        e->velocity.x *= -0.6f;
        e->velocity.z *= -0.6f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091D910/ovl__0091D910/func_80A56298_jp.s")
