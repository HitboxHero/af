#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A272F0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x55, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

/* GameCube eDig_Mud_ct, with native scale, velocity and lifetime. */
void func_80A27384_jp(EffectInstance* e, Game_Play* play, void* arg) {
    s16* angle = (s16*)arg;
    s16 yaw = *angle;
    s16 pitch = (s16)(s32)((fqrand2() * 20.0f + (-60.0f)) * 182.04445f);
    f32 cos_pitch = cos_s(pitch);
    f32 speed = fqrand2() * 4.5f + (-7.0f);

    if (e->arg1 & 0x8000) {
        e->specific[1] = 1;
        e->arg1 &= ~0x8000;
    } else {
        e->specific[1] = 0;
    }

    if (e->arg1 == 0 || e->arg1 == 3) {
        e->specific[0] = 16;
    } else if (e->arg1 == 1 || e->arg1 == 4) {
        e->specific[0] = 15;
    } else {
        e->specific[0] = 14;
    }

    e->scale.x = e->scale.y = e->scale.z = 0.01f;
    if (e->arg1 < 3) {
        yaw += (s32)((30.0f + fqrand2() * 20.0f) * 182.04445f);
        e->velocity.x = (speed * cos_pitch) * sin_s(yaw);
        e->velocity.y = speed * sin_s(pitch);
        e->velocity.z = (speed * cos_pitch) * cos_s(yaw);
    } else if (e->arg1 < 6) {
        yaw += (s16)(s32)((120.0f * e->arg1) * 182.04445f);
        e->velocity.x = 0.8f * sin_s(yaw);
        e->velocity.y = 3.5f + fqrand() * 2.0f;
        e->velocity.z = 0.8f * cos_s(yaw);
    } else if (e->arg1 != 8) {
        e->velocity.x = sin_s(yaw) * 2.0f;
        e->velocity.y = 4.0f + fqrand() * 2.0f;
        e->velocity.z = cos_s(yaw) * 2.0f;
    } else {
        e->velocity.x = 0.0f;
        e->velocity.y = 4.0f + fqrand() * 2.0f;
        e->velocity.z = 0.0f;
    }
    e->acceleration.y = -0.7f;
    e->timer = e->specific[0];
}

void func_80A27670_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
    if (e->timer < 9) {
        EC->calc_adjust_proc(e->timer, 0, 9, 0.012f, 0.01f);
    }
}

extern u8* D_80A278F0_jp[];
extern u8* D_80A27900_jp[];
extern u8* D_80A27910_jp[];

extern Gfx D_60038A8[];
extern Gfx D_6003968[];
extern Gfx D_6003A20[];

/* GameCube eDig_Mud_dw; native lifetime and terrain table selection. */
void func_80A276FC_jp(EffectInstance* e, Game_Play* play) {
    s32 tex_idx;

    if (e->timer > 9) {
        tex_idx = 0;
    } else if (e->timer > 7) {
        tex_idx = 1;
    } else if (e->timer > 5) {
        tex_idx = 2;
    } else {
        tex_idx = 3;
    }

    OPEN_DISPS(play->state.gfxCtx);

    EC->auto_matrix_xlu_proc(&play->state, &e->position, &e->scale);

    if (e->specific[1] == 1) {
        gSPSegment(POLY_XLU_DISP++, 8,
                   Lib_SegmentedToVirtual(D_80A27910_jp[tex_idx]));
        gSPDisplayList(POLY_XLU_DISP++, D_6003A20);
    } else if (e->arg0 == 0x16 || e->arg0 == 0xB) {
        gSPSegment(POLY_XLU_DISP++, 8,
                   Lib_SegmentedToVirtual(D_80A27900_jp[tex_idx]));
        gSPDisplayList(POLY_XLU_DISP++, D_6003968);
    } else {
        gSPSegment(POLY_XLU_DISP++, 8,
                   Lib_SegmentedToVirtual(D_80A278F0_jp[tex_idx]));
        gSPDisplayList(POLY_XLU_DISP++, D_60038A8);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}
