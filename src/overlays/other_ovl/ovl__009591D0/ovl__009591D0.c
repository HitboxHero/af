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

#include "m_actor_dlftbls.h"
#include "m_common_data.h"
#include "libc/math.h"
extern u32 func_800725C4_jp(xyz_t);
extern s32 func_8007620C_jp(u32);
extern s32 func_800B3A84_jp(xyz_t*);
extern s32 func_800B3C14_jp(xyz_t*);
extern f32 D_FLT_80A9AE70_jp[5];
extern f32 D_FLT_80A9AE84_jp[5];
void func_80A992D8_jp(GyoeiCtrl*, Game_Play*, u8);
void func_80A9939C_jp(GyoeiCtrl*, Game_Play*);
void func_80A9942C_jp(GyoeiCtrl*, Game_Play*, s16);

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

void func_80A98F60_jp(Actor* actor, Game_Play* play) {
    GyoeiCtrl* fish = (GyoeiCtrl*)actor;
    f32 scale;
    u32 attr;

    attr = func_800725C4_jp(actor->world.pos);
    if (func_8007620C_jp(attr)) {
        actor->world.pos.y =
            aGKK_Get_water_surface_position_y(actor->world.pos);
    }

    fish->size = D_80A9AD50_jp[fish->fish_type].size;
    fish->action = 0;
    fish->timer = 19;
    scale = fish->fish_type == 0x1F ? 0.016f : 0.01f;
    aGKK_set_scale(fish, scale);
    aGKK_speed_reset(fish);
    actor->update = aGKK_actor_move;
    aGKK_set_angle(fish, aGKK_Get_flow_angle_rv(fish));
    actor->shape.drawShadow = FALSE;
    aGKK_setupAction(fish, 1);
}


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

/* GameCube aGKK_effect_sibuki; native fossil fish uses the special type 6 splash. */
void func_80A9918C_jp(GyoeiCtrl* fish, Game_Play* play, s16 type) {
    extern xyz_t func_80A990BC_jp(xyz_t, Game_Play*, s16, f32, f32);
    xyz_t pos = fish->actor.world.pos;
    f32 height = mCoBG_GetWaterHeight_File(fish->actor.world.pos, "../ac_gyo_kaseki.c", 276);
    s16 angle;
    if (type == 6) {
        pos = func_80A990BC_jp(fish->uki->actor.world.pos, play, fish->uki->actor.world.rot.y, 4.0f, 5.0f);
    }
    pos.y = height;
    angle = aGKK_Get_flow_angle(fish);
    common_data.clip.unk_090->unk_00(0x46, pos, 1, angle, &play->state, 0, type, 0);
}

void func_80A992D8_jp(GyoeiCtrl* fish, Game_Play* play, u8 state) {
    f32 height;

    if (state == 0) {
        fish->fish_flags |= 0x20;
    }
    height = aGKK_Get_water_surface_position_y(fish->actor.world.pos);
    Actor_info_make_actor(
        &play->actorInfo, play, ACTOR_GYO_KAGE,
        fish->actor.world.pos.x, height, fish->actor.world.pos.z,
        0, 0, 0, play->unk_00E4, play->unk_00E5,
        -1, 0, fish->size, -1, 3);
}


void func_80A9939C_jp(GyoeiCtrl* fish, Game_Play* play) {
    fish->uki->child = Actor_info_make_actor(
        &play->actorInfo, play, ACTOR_GTO_RELEASE,
        fish->actor.world.pos.x, fish->actor.world.pos.y,
        fish->actor.world.pos.z,
        0, fish->swork4, 0,
        play->unk_00E4, play->unk_00E5,
        -1, 0, 0x2300 + fish->fish_type, -1, 3);
}


void func_80A9942C_jp(GyoeiCtrl* fish, Game_Play* play, s16 type) {
    xyz_t pos = fish->actor.world.pos;
    f32 height = mCoBG_GetWaterHeight_File(
        fish->actor.world.pos, "../ac_gyo_kaseki.c", 383);
    s16 angle = aGKK_Get_flow_angle(fish);

    pos.y = height;
    common_data.clip.unk_090->unk_00(
        0x45, pos, 1, angle, &play->state, 0, type, 0);
}


s32 aGKK_random_check(f32 range) {
    u8 result = 0;

    if (fqrand() * range < 1.0f) {
        result = 1;
    }
    return result;
}

/* GameCube chase-s-angle counterpart; N64 returns a completion flag. */
s32 func_80A99560_jp(GyoeiCtrl* fish, s16 target, s16 step) {
    Actor* actor = &fish->actor;
    s16 angle;
    chase_angle(&actor->world.rot.y, target, step);
    actor->shape.rot.y = actor->world.rot.y;
    angle = ABS((s16)(actor->world.rot.y - target));
    if (angle < step) {
        fish->fish_flags &= ~0x80;
        return TRUE;
    }
    return FALSE;
}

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

void func_80A998F0_jp(GyoeiCtrl* fish) {
    s16 angle = aGKK_Get_flow_angle_rv(fish);

    chase_angle(&fish->actor.world.rot.y, angle,
                D_80A9AE98_jp[ABS((s16)(fish->actor.world.rot.y - angle)) > 0x4000]);
    fish->actor.shape.rot.y = fish->actor.world.rot.y;
}

f32 aGKK_Get_water_surface_position_y(xyz_t pos) {
    return mCoBG_GetWaterHeight_File(
        pos, "../ac_gyo_kaseki.c", 622) - 8.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A999D0_jp.s")

s32 func_80A99B84_jp(GyoeiCtrl* fish, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    f32 distance;
    s16 angle;
    xyz_t pos;

    distance = search_position_distance(
        &fish->actor.world.pos, &player->world.pos);
    angle = search_position_angleY(
        &fish->actor.world.pos, &player->world.pos);

    if ((distance < 110.0f &&
         mPlib_get_player_actor_main_index(play) == 10) ||
        (distance < 150.0f &&
         (func_800B3A84_jp(&pos) ||
          func_800B3B24_jp(&pos) ||
          func_800B3C14_jp(&pos))) ||
        fish->escape_flag) {
        aGKK_set_angle(fish, angle + 0x8000);
        func_80A9942C_jp(fish, play, 2);
        func_80A992D8_jp(fish, play, 0);
        return TRUE;
    }
    return FALSE;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A99CAC_jp.s")

void func_80A99E6C_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    f32 rnd = fqrand() * 3.0f;
    func_80A998F0_jp(gyo);
    if (DECR(gyo->countdown) == 0) {
        if (rnd < 1.0f) {
            gyo->swimMode = 0;
        } else if (rnd < 2.0f) {
            gyo->swimMode = 1;
        } else {
            gyo->swimMode = 2;
        }
        func_80A9ACA8_jp(gyo, 0);
    }
    if (func_80A99B84_jp(gyo, play) == FALSE && func_80A999D0_jp(gyo, play) != FALSE) {
        func_80A9ACA8_jp(gyo, 3);
    }
}

void func_80A99F58_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    s32 wait = FALSE;
    if (func_80A99CAC_jp(gyo) != FALSE) {
        func_80A9ACA8_jp(gyo, 2);
    } else {
        switch (gyo->swimMode) {
            case 0:
                wait = func_80A996E4_jp(gyo, 360.0f, 5.0f, 0.5f);
                break;
            case 1:
                wait = func_80A996E4_jp(gyo, 180.0f, 5.0f, 0.5f);
                if (wait) {
                    fish->actor.world.rot.y = fish->actor.shape.rot.y;
                }
                break;
            case 2:
                if (gyo->fish_flags & 0x80) {
                    func_80A99560_jp(gyo, gyo->targetYaw, 0x400);
                } else {
                    wait = func_80A9975C_jp(gyo, 180.0f, 5.0f, 1.0f);
                }
                break;
            case 3:
                if (gyo->fish_flags & 0x80) {
                    func_80A99560_jp(gyo, gyo->targetYaw, 0x400);
                } else {
                    wait = func_80A996E4_jp(gyo, 180.0f, 5.0f, 1.5f);
                }
                break;
        }
        if (wait) {
            func_80A9ACA8_jp(gyo, 1);
        } else {
            if (func_80A99B84_jp(gyo, play) == FALSE && func_80A999D0_jp(gyo, play)) {
                func_80A9ACA8_jp(gyo, 3);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A0E0_jp.s")

s32 func_800B3780_jp(void);
void func_80A9918C_jp(GyoeiCtrl*, Game_Play*, s16);

/* GameCube fish touch counterpart; native random timing and item selection. */
void func_80A9A240_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    Uki* uki = gyo->uki;

    if (func_80A995F4_jp(gyo)) {
        return;
    }
    gyo->uki->actor.world.rot.y = fish->actor.world.rot.y;
    gyo->uki->actor.shape.rot.y = fish->actor.shape.rot.y;

    if (DECR(gyo->countdown) == 0) {
        f32 targetDist;
        f32 touchDist;
        s16 angle;

        if (gyo->fish_type == 0x1F) {
            touchDist = 25.0f;
            fish->actor.speed = 2.0f;
        } else {
            touchDist = 15.0f;
            fish->actor.speed = 1.25f;
        }
        angle = search_position_angleY(&fish->actor.world.pos, &gyo->uki->actor.world.pos);
        func_80A990A0_jp(gyo, angle);
        targetDist = search_position_distance(&fish->actor.world.pos, &gyo->uki->actor.world.pos);
        if (targetDist < touchDist) {
            if (func_80A99514_jp(4.0f) != FALSE ||
                DECR(gyo->work23A) == 0) {
                if (uki->fishStatus == 2) {
                    uki->fishCommand = 2;
                    if (func_800B3780_jp() >= 0 && func_80A99514_jp(20.0f) != FALSE) {
                        if (gyo->fish_type == 0x1F) {
                            gyo->fish_type = 0x22;
                        } else {
                            gyo->fish_type = 0x21;
                        }
                    }
                    uki->fishType = gyo->fish_type;
                    uki->child = &fish->actor;
                    func_80A9ACA8_jp(gyo, 5);
                }
            } else {
                uki->unk_260 = TRUE;
                if (gyo->fish_type == 0x1F) {
                    gyo->countdown = (s32)(fqrand2() * 30.0f) + 22;
                    fish->actor.speed = fqrand2() * 0.2f + -0.5f;
                } else {
                    gyo->countdown = (s32)(fqrand2() * 30.0f) + 19;
                    fish->actor.speed = fqrand2() * 0.2f + -0.42f;
                }
            }
        }
    }
    if (uki->status == 6) {
        uki->fishCommand = 0;
        func_80A9918C_jp(gyo, play, 0);
        func_80A992D8_jp(gyo, play, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009591D0/ovl__009591D0/func_80A9A4E4_jp.s")

extern void sAdo_OngenTrgStart(u16, xyz_t*);

/* GameCube fish comeback counterpart; native bobber state and scale. */
void func_80A9A6D0_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    f32 scale;
    Uki* uki = gyo->uki;

    fish->actor.world.pos = uki->floatPos;
    func_80A990A0_jp(gyo, gyo->uki->actor.world.rot.y);

    if (uki->fishStatus == 3) {
        func_80A99680_jp(gyo);
        if (func_80A99514_jp(10.0f)) {
            func_80A9942C_jp(gyo, play, 0);
        }
    } else if (uki->fishStatus == 5) {
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);
        if ((gyo->fish_flags & 4) == 0) {
            if (gyo->fish_type == 0x22) {
                func_80A992D8_jp(gyo, play, 1);
            }
            gyo->swork4 = player->world.rot.y;
            gyo->fish_flags |= 8;
        }
    } else if (uki->fishStatus == 6) {
        gyo->fish_flags |= 0x200;
        if (gyo->animeFrame == 1) {
            sAdo_OngenTrgStart(0x11A, &fish->actor.world.pos);
        }
    } else if (uki->fishStatus == 8) {
        uki->fishStatus = 0;
        func_80A9939C_jp(gyo, play);
        gyo->fish_flags |= 0x20;
    } else if (uki->fishStatus == 7) {
        gyo->fish_flags |= 0x10;
    } else if (uki->fishStatus == 0) {
        uki->fishCommand = 0;
        uki->child = NULL;
        gyo->fish_flags &= ~2;
        gyo->fish_flags |= 0x20;
        return;
    }
    if (gyo->fish_flags & 0x10) {
        scale = uki->fishScale / 100.0f;
    } else if (gyo->draw_type == 1) {
        scale = 0.01f;
    } else {
        if (gyo->fish_type == 0x1F) { scale = 0.016f; } else { scale = 0.01f; }
    }
    func_80A99084_jp(gyo, scale);
    uki->fishPos = fish->actor.world.pos;
}

void func_80A9A910_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    if ((gyo->fish_flags & 0x40) != 0 || func_80A99CAC_jp(gyo) == FALSE) {
        if (DECR(gyo->countdown) == 0) {
            gyo->fish_flags &= ~0x40;
            func_80A9ACA8_jp(gyo, 1);
        } else {
            chase_f(&fish->actor.speed, 0.0f, 0.04f);
        }
    }
}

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
