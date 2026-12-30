#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"
#include "evw_anime.h"

void func_80A71AA0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 3.0f;
    pos.z += 5.0f;

    EC->make(0x4C, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

extern xyz_t ZeroVec;

void func_80A71B5C_jp(EffectInstance* e,
                      Game_Play* play UNUSED,
                      void* ct_arg) {
    s16* angle = ct_arg;

    e->velocity.x = 0.0f;
    e->velocity.y = 1.0f;
    e->velocity.z = 0.0f;

    e->acceleration.x = 0.0f;
    e->acceleration.y = -0.04f;
    e->acceleration.z = 0.0f;

    if (e->arg0 == 2) {
        e->velocity.x = sin_s(*angle);
        e->velocity.z = cos_s(*angle);
        e->acceleration = ZeroVec;
        e->offset.x = 0.005f;
        e->offset.y = 0.01f;
    } else if (e->arg0 == 1) {
        e->velocity.x = sin_s(*angle);
        e->velocity.z = cos_s(*angle);
        e->acceleration = ZeroVec;
        e->acceleration.y = -0.3f;
        e->offset.x = 0.008f;
        e->offset.y = 0.012999999f; // Original N64 float, one ULP below 0.013f.
    } else if (e->arg0 == 3) {
        e->velocity.x = sin_s(*angle) * 0.5f;
        e->velocity.z = cos_s(*angle) * 0.5f;
        e->velocity.y = 0.0f;
        e->acceleration = ZeroVec;
        e->acceleration.y = -0.2f;
        e->offset.x = 0.006f;
        e->offset.y = 0.012f;
    } else {
        e->offset.x = 0.005f;
        e->offset.y = 0.01f;
    }

    e->timer = 8;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00931D40/ovl__00931D40/func_80A71D34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00931D40/ovl__00931D40/func_80A71DBC_jp.s")
