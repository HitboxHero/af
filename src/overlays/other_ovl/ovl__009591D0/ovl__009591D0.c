#include "global.h"
#include "m_actor.h"
#include "m_collision_bg.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "libc64/qrand.h"
#include "libc64/math64.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/ovl_Uki/ac_uki.h"
#include "overlays/actors/ovl_Gyoei/ac_gyoei.h"

typedef void (*GyoKasekiInitProc)(GyoeiCtrl*);
typedef char GyoKasekiSizeCheck[(sizeof(GyoeiCtrl)==0x248)?1:-1];
typedef char GyoKasekiActionCheck[(offsetof(GyoeiCtrl,action)==0x1DC)?1:-1];
typedef struct {
    s16 size;
    s16 detectionClass;
    s32 interactionTimer;
} FishSpecies;
extern FishSpecies D_80A9AD50_jp[36];
extern s16 D_80A9AE98_jp[2];
extern GyoKasekiInitProc D_80A9AE9C_jp[7];
extern GyoeiCtrlMoveProc D_80A9AEB8_jp[7];
extern s32 func_800B3A74_jp(void);
extern s32 func_80A999D0_jp(GyoeiCtrl*,Game_Play*);
extern s32 func_80A99B84_jp(GyoeiCtrl*,Game_Play*);
extern s32 func_80A99CAC_jp(GyoeiCtrl*);
#define aGKK_speed_reset func_80A9906C_jp
#define aGKK_set_scale func_80A99084_jp
#define aGKK_set_angle func_80A990A0_jp
#define aGKK_random_check func_80A99514_jp
#define aGKK_warp_event func_80A995F4_jp
#define aGKK_speed_calc func_80A99644_jp
#define aGKK_position_calc func_80A99680_jp
#define aGKK_swim_speed_check func_80A996E4_jp
#define aGKK_Get_flow_angle func_80A99884_jp
#define aGKK_Get_flow_angle_rv func_80A998C0_jp
#define aGKK_Get_water_surface_position_y func_80A99970_jp
#define aGKK_wait func_80A99E6C_jp
#define aGKK_escape func_80A9A910_jp
#define aGKK_near_init func_80A9AADC_jp
#define aGKK_touch_init func_80A9AB28_jp
#define aGKK_bite_init func_80A9AB5C_jp
#define aGKK_comeback_init func_80A9AB98_jp
#define aGKK_wait_init func_80A9AC0C_jp
#define aGKK_escape_init func_80A9AC88_jp
#define aGKK_setupAction func_80A9ACA8_jp
#define aGKK_actor_move func_80A9ACEC_jp

void aGKK_speed_reset(GyoeiCtrl* fish);
void aGKK_set_scale(GyoeiCtrl* fish, f32 value);
void aGKK_set_angle(GyoeiCtrl* fish, s16 angle);
s32 aGKK_random_check(f32 range);
s32 func_80A99560_jp(GyoeiCtrl* fish, s16 target, s16 step);
s32 aGKK_warp_event(GyoeiCtrl* fish);
f32 aGKK_speed_calc(f32 amplitude, s16 angle);
void aGKK_position_calc(GyoeiCtrl* fish);
s32 aGKK_swim_speed_check(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude);
s32 func_80A9975C_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude);
s16 aGKK_Get_flow_angle(GyoeiCtrl* fish);
s16 aGKK_Get_flow_angle_rv(GyoeiCtrl* fish);
void func_80A998F0_jp(GyoeiCtrl* fish);
f32 aGKK_Get_water_surface_position_y(xyz_t pos);
void aGKK_wait(GyoeiCtrl* fish, Game_Play* play);
void aGKK_escape(GyoeiCtrl* fish, Game_Play* play);
void func_80A9A9A4_jp(GyoeiCtrl* fish);
void aGKK_near_init(GyoeiCtrl* fish);
void aGKK_touch_init(GyoeiCtrl* fish);
void aGKK_bite_init(GyoeiCtrl* fish);
void aGKK_comeback_init(GyoeiCtrl* fish);
void aGKK_wait_init(GyoeiCtrl* fish);
void aGKK_escape_init(GyoeiCtrl* fish);
void aGKK_setupAction(GyoeiCtrl* fish, s32 action);
void aGKK_actor_move(Actor* actor, Game_Play* play);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A98F60_jp.s")

void aGKK_speed_reset(GyoeiCtrl* fish) {
    fish->actor.speed = 0.0f;
    fish->actor.terminalVelocity = 0.0f;
}

void aGKK_set_scale(GyoeiCtrl* fish, f32 value) {
    fish->actor.scale.x = value;
    fish->actor.scale.y = value;
    fish->actor.scale.z = value;
}

void aGKK_set_angle(GyoeiCtrl* fish, s16 angle) {
    fish->actor.world.rot.y = angle;
    fish->actor.shape.rot.y = angle;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A990BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9918C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A992D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9939C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9942C_jp.s")

s32 aGKK_random_check(f32 range) {
    u8 result = 0;

    if (fqrand() * range < 1.0f) {
        result = 1;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99560_jp.s")

s32 aGKK_warp_event(GyoeiCtrl* fish) {
    Uki* uki = fish->uki;

    if (func_800B3A74_jp()) {
        uki->fishCommand = 0;
        aGKK_setupAction(fish, 2);
        return 1;
    }

    return 0;
}

f32 aGKK_speed_calc(f32 amplitude, s16 angle) {
    return sin_s(angle) * amplitude;
}

void aGKK_position_calc(GyoeiCtrl* fish) {
    fish->actor.world.pos.x +=
        -20.0f *
        sin_s(fish->actor.world.rot.y);

    fish->actor.world.pos.z +=
        -20.0f *
        cos_s(fish->actor.world.rot.y);
}

s32 aGKK_swim_speed_check(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude) {
    s32 done = chase_f(&fish->phase, target, step);

    fish->actor.speed =
        aGKK_speed_calc(amplitude, (s16)(fish->phase * 182.0444489f));

    return done;
}

s32 func_80A9975C_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude) {
    s32 done = chase_f(&fish->phase, target, step);
    s16 angle = fish->phase * 182.0444489f;

    if (fish->phase > step) {
        fish->actor.shape.rot.y += fish->swork2;
    } else if (fish->phase == step) {
        s16 diff = fish->swork2 - fish->actor.world.rot.y;

        fish->swork2 = diff / (s16)(target / step);
    }

    fish->actor.speed = aGKK_speed_calc(amplitude, angle);

    if (done) {
        fish->actor.world.rot.y = fish->actor.shape.rot.y;
    }
    return done;
}

s16 aGKK_Get_flow_angle(GyoeiCtrl* fish) {
    xyz_t flow;

    mCoBG_GetWaterFlow(&flow, fish->actor.colCheck.colResult.unk5);
    return atans_table(flow.z, flow.x);
}

s16 aGKK_Get_flow_angle_rv(GyoeiCtrl* fish) {
    return aGKK_Get_flow_angle(fish) + 0x8000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A998F0_jp.s")

f32 aGKK_Get_water_surface_position_y(xyz_t pos) {
    return mCoBG_GetWaterHeight_File(
        pos, "../ac_gyo_kaseki.c", 622) - 8.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A999D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99B84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99CAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99E6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99F58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A0E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A240_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A4E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A6D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A910_jp.s")

void func_80A9A9A4_jp(GyoeiCtrl* fish) {
    switch (fish->swimMode) {
        case 0:
            fish->swork2 = 0;
            fish->targetYaw = 0;
            fish->phase = 50.0f;
            break;

        case 1:
            fish->phase = 0.0f;
            fish->swork2 = 0;
            fish->targetYaw = fqrand2() * 32768.0f;
            fish->actor.world.rot.y += fish->targetYaw;
            break;

        case 2:
            fish->fish_flags |= 0x80;
            fish->phase = 0.0f;
            fish->swork2 = aGKK_Get_flow_angle_rv(fish);
            fish->targetYaw =
                (s16)(fqrand2() * 16384.0f) +
                fish->actor.world.rot.y;
            fish->actor.shape.rot.y = fish->actor.world.rot.y;
            break;

        case 3:
            fish->fish_flags |= 0x80;
            fish->swork2 = 0;
            fish->phase = 0.0f;
            fish->targetYaw = qrand();
            fish->targetYaw += fish->actor.world.rot.y;
            fish->actor.shape.rot.y = fish->actor.world.rot.y;
            break;
    }

    aGKK_speed_reset(fish);
}

void aGKK_near_init(GyoeiCtrl* fish) {
    if (fish->fish_type == 0x1F) {
        fish->actor.speed = 2.0f;
    } else {
        fish->actor.speed = 1.25f;
    }
    fish->fish_flags |= 2;
    fish->actor.terminalVelocity = 12.0f;
}

void aGKK_touch_init(GyoeiCtrl* fish) {
    fish->countdown = 0;
    fish->work23A = 5;
    fish->radius = 12.0f;
    aGKK_speed_reset(fish);
}

void aGKK_bite_init(GyoeiCtrl* fish) {
    fish->countdown = D_80A9AD50_jp[fish->fish_type].interactionTimer;
    fish->work228 = 3;
    aGKK_speed_reset(fish);
}

void aGKK_comeback_init(GyoeiCtrl* fish) {
    fish->swork2 = (s16)(fqrand() * 3.0f) + 1;
    fish->targetYaw = (s16)(fqrand2() * 10.0f) + 15;
    aGKK_speed_reset(fish);
}

void aGKK_wait_init(GyoeiCtrl* fish) {
    fish->fish_flags &= ~2;
    fish->countdown = (s32)(fqrand() * 30.0f) + 100;
    fish->actor.speed = fqrand2() * 0.2f + -0.15f;
    fish->actor.terminalVelocity = 0.0f;
}

void aGKK_escape_init(GyoeiCtrl* fish) {
    fish->work228 = 0;
    fish->countdown = 50;
    fish->actor.speed = 2.0f;
}

void aGKK_setupAction(GyoeiCtrl* fish, s32 action) {
    fish->action = action;
    fish->move = D_80A9AEB8_jp[action];
    D_80A9AE9C_jp[action](fish);
}

void aGKK_actor_move(Actor* actor, Game_Play* play) {
    GyoeiCtrl* fish = (GyoeiCtrl*)actor;

    fish->actor.world.pos.y = aGKK_Get_water_surface_position_y(fish->actor.world.pos);
    fish->move(fish, play);
}
