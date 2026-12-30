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

typedef void (*FishInitProc)(GyoeiCtrl*);
typedef char FishSizeCheck[(sizeof(GyoeiCtrl)==0x248)?1:-1];
typedef char FishActionCheck[(offsetof(GyoeiCtrl,action)==0x1DC)?1:-1];
typedef struct {
    s16 size;
    s16 detectionClass;
    s32 interactionTimer;
} FishSpecies;
extern FishSpecies D_80933960_jp[36];
extern f32 D_FLT_80933A80_jp[6],D_FLT_80933ABC_jp[6],D_FLT_80933AD4_jp[6];
extern f32 D_FLT_80933AEC_jp[5],D_FLT_80933B00_jp[5],D_FLT_80933B2C_jp[6];
extern s16 D_80933B44_jp[2];
extern FishInitProc D_80933B78_jp[7];
extern GyoeiCtrlMoveProc D_80933B94_jp[7];
extern s32 func_800B3A74_jp(void);
extern s32 func_800B3A84_jp(xyz_t*);
extern s32 func_800B3C14_jp(xyz_t*);
extern u32 func_80070D28_jp(xyz_t,s8*);
extern void func_80931B88_jp(GyoeiCtrl*,Game_Play*,u8);
void func_809318E4_jp(GyoeiCtrl* fish);
void func_809318FC_jp(GyoeiCtrl* fish, f32 value);
void func_80931918_jp(GyoeiCtrl* fish, s16 angle);
s32 func_80931DC4_jp(f32 range);
s32 func_80931E10_jp(GyoeiCtrl* fish, s16 target, s16 step);
f32 func_80931EF4_jp(f32 amplitude, s16 angle);
void func_80931F30_jp(GyoeiCtrl* fish);
s32 func_80931FAC_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude);
s32 func_80932024_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude);
s16 func_8093214C_jp(GyoeiCtrl* fish);
s16 func_80932188_jp(GyoeiCtrl* fish);
void func_809321B8_jp(GyoeiCtrl* fish);
f32 func_80932238_jp(xyz_t pos);
void func_8093382C_jp(GyoeiCtrl* fish, s32 action);
void func_809317D0_jp(GyoeiCtrl* fish, Game_Play* play);
void func_8093353C_jp(GyoeiCtrl* fish);
void func_80933674_jp(GyoeiCtrl* fish);
void func_809336AC_jp(GyoeiCtrl* fish);
void func_809336E0_jp(GyoeiCtrl* fish);
void func_8093371C_jp(GyoeiCtrl* fish);
void func_80933790_jp(GyoeiCtrl* fish);
void func_8093380C_jp(GyoeiCtrl* fish);
void func_809328A8_jp(GyoeiCtrl* fish, Game_Play* play);
void func_80932994_jp(GyoeiCtrl* fish, Game_Play* play);
void func_809334A8_jp(GyoeiCtrl* fish, Game_Play* play);
s32 func_809325CC_jp(GyoeiCtrl* fish);
s32 func_809327AC_jp(GyoeiCtrl* fish);
s32 func_80932814_jp(GyoeiCtrl* fish);
s32 func_809326A0_jp(GyoeiCtrl* fish);
s32 func_80932298_jp(GyoeiCtrl* fish, Game_Play* play);
void func_80932B1C_jp(GyoeiCtrl* fish, Game_Play* play);
s32 func_80931EA4_jp(GyoeiCtrl* fish);
s32 func_8093246C_jp(GyoeiCtrl* fish, Game_Play* play);
void func_80931CDC_jp(GyoeiCtrl* fish, Game_Play* play, s16 type);
void func_80933870_jp(Actor* actor, Game_Play* play);


/* Native river-fish initialization; sizes use the original scale table. */
void func_809317D0_jp(GyoeiCtrl* fish, Game_Play* play) {
    extern u32 func_800725C4_jp(xyz_t);
    extern s32 func_8007620C_jp(u32);
    xyz_t* pos = &fish->actor.world.pos;
    f32 scale;
    u32 attr;

    attr = func_800725C4_jp(*pos);
    if (func_8007620C_jp(attr)) {
        fish->actor.world.pos.y = func_80932238_jp(*pos);
    }
    fish->size = D_80933960_jp[fish->fish_type].size;
    fish->action = 0;
    fish->timer = 19;
    scale = D_FLT_80933AD4_jp[fish->size] * 0.02f;
    func_809318FC_jp(fish, scale);
    func_809318E4_jp(fish);
    fish->actor.update = func_80933870_jp;
    func_80931918_jp(fish, func_80932188_jp(fish));
    fish->actor.shape.drawShadow = FALSE;
    func_8093382C_jp(fish, 1);
}

void func_809318E4_jp(GyoeiCtrl* fish) {
    fish->actor.speed = 0.0f;
    fish->actor.terminalVelocity = 0.0f;
}

void func_809318FC_jp(GyoeiCtrl* fish, f32 value) {
    fish->actor.scale.x = value;
    fish->actor.scale.y = value;
    fish->actor.scale.z = value;
}

void func_80931918_jp(GyoeiCtrl* fish, s16 angle) {
    fish->actor.world.rot.y = angle;
    fish->actor.shape.rot.y = angle;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931934_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931A04_jp.s")

void func_80931B88_jp(GyoeiCtrl* fish, Game_Play* play, u8 state) {
    f32 height;

    if (state == 0) {
        fish->fish_flags |= 0x20;
    }
    height = func_80932238_jp(fish->actor.world.pos);
    Actor_info_make_actor(
        &play->actorInfo, play, ACTOR_GYO_KAGE,
        fish->actor.world.pos.x, height, fish->actor.world.pos.z,
        0, 0, 0, play->unk_00E4, play->unk_00E5,
        -1, 0, fish->size, -1, 3);
}


void func_80931C4C_jp(GyoeiCtrl* fish, Game_Play* play) {
    fish->uki->child = Actor_info_make_actor(
        &play->actorInfo, play, ACTOR_GTO_RELEASE,
        fish->actor.world.pos.x, fish->actor.world.pos.y,
        fish->actor.world.pos.z,
        0, fish->swork4, 0,
        play->unk_00E4, play->unk_00E5,
        -1, 0, 0x2300 + fish->fish_type, -1, 3);
}


void func_80931CDC_jp(GyoeiCtrl* fish, Game_Play* play, s16 type) {
    xyz_t pos = fish->actor.world.pos;
    f32 height = mCoBG_GetWaterHeight_File(
        fish->actor.world.pos, "../ac_gyo_test.c", 382);
    s16 angle = func_8093214C_jp(fish);

    pos.y = height;
    common_data.clip.unk_090->unk_00(
        0x45, pos, 1, angle, &play->state, 0, type, 0);
}

s32 func_80931DC4_jp(f32 range) {
    u8 result = 0;

    if (fqrand() * range < 1.0f) {
        result = 1;
    }
    return result;
}

/* GameCube chase-s-angle counterpart; N64 returns a completion flag. */
s32 func_80931E10_jp(GyoeiCtrl* fish, s16 target, s16 step) {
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

s32 func_80931EA4_jp(GyoeiCtrl* fish) {
    Uki* uki = fish->uki;

    if (func_800B3A74_jp()) {
        uki->fishCommand = 0;
        func_8093382C_jp(fish, 2);
        return 1;
    }

    return 0;
}

f32 func_80931EF4_jp(f32 amplitude, s16 angle) {
    return sin_s(angle) * amplitude;
}

void func_80931F30_jp(GyoeiCtrl* fish) {
    fish->actor.world.pos.x +=
        D_FLT_80933B2C_jp[fish->size] *
        sin_s(fish->actor.world.rot.y);

    fish->actor.world.pos.z +=
        D_FLT_80933B2C_jp[fish->size] *
        cos_s(fish->actor.world.rot.y);
}

s32 func_80931FAC_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude) {
    s32 done = chase_f(&fish->phase, target, step);

    fish->actor.speed =
        func_80931EF4_jp(amplitude, (s16)(fish->phase * 182.0444489f));

    return done;
}

s32 func_80932024_jp(GyoeiCtrl* fish, f32 target,
                    f32 step, f32 amplitude) {
    s32 done = chase_f(&fish->phase, target, step);
    s16 angle = fish->phase * 182.0444489f;

    if (fish->phase > step) {
        fish->actor.shape.rot.y += fish->swork2;
    } else if (fish->phase == step) {
        s16 diff = fish->swork2 - fish->actor.world.rot.y;

        fish->swork2 = diff / (s16)(target / step);
    }

    fish->actor.speed = func_80931EF4_jp(amplitude, angle);

    if (done) {
        fish->actor.world.rot.y = fish->actor.shape.rot.y;
    }
    return done;
}

s16 func_8093214C_jp(GyoeiCtrl* fish) {
    xyz_t flow;

    mCoBG_GetWaterFlow(&flow, fish->actor.colCheck.colResult.unk5);
    return atans_table(flow.z, flow.x);
}

s16 func_80932188_jp(GyoeiCtrl* fish) {
    return func_8093214C_jp(fish) + 0x8000;
}

/* GameCube aGTT_flow_direction. */
void func_809321B8_jp(GyoeiCtrl* fish) {
    s16 angle = func_80932188_jp(fish);

    chase_angle(&fish->actor.world.rot.y, angle,
                D_80933B44_jp[ABS((s16)(fish->actor.world.rot.y - angle)) > 0x4000]);
    fish->actor.shape.rot.y = fish->actor.world.rot.y;
}

f32 func_80932238_jp(xyz_t pos) {
    return mCoBG_GetWaterHeight_File(
        pos, "../ac_gyo_test.c", 621) - 8.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932298_jp.s")

/* Native fish escape update; size selects the original effect variant. */
s32 func_8093246C_jp(GyoeiCtrl* fish, Game_Play* play) {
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
        func_80931918_jp(fish, angle + 0x8000);
        switch (fish->size) {
            case 0:
            case 1:
            case 2:
            case 3:
                func_80931CDC_jp(fish, play, 3);
                break;

            case 4:
            case 5:
                func_80931CDC_jp(fish, play, 2);
                break;
        }
        func_80931B88_jp(fish, play, 0);
        return TRUE;
    }
    return FALSE;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809325CC_jp.s")

s32 func_809326A0_jp(GyoeiCtrl* fish) {
    u32 attr;
    Uki* uki = fish->uki;
    attr = func_80070D28_jp(fish->actor.world.pos, NULL);

    if (fish->fish_flags & 0x100) {
        return 0;
    }

    if (fish->action != 0 && fish->action != 1 &&
        fish->action != 3) {
        return 1;
    }

    if (fish->actor.colCheck.colResult.inWater) {
        if (attr == 7) {
            if (fish->action != 0 && fish->action != 1 &&
                fish->action != 3) {
                uki->fishCommand = 0;
            }
            return 0;
        }

        if (attr == 23) {
            if (fish->action != 0 && fish->action != 1 &&
                fish->action != 3) {
                uki->fishCommand = 0;
            }
            return 0;
        }
    }

    return 1;
}

s32 func_809327AC_jp(GyoeiCtrl* fish) {
    if (fish->action == 5 || fish->action == 6) {
        return 1;
    }

    if (fish->fish_flags & 0x100) {
        return 0;
    }

    if (fish->actor.world.pos.z > 4160.0f) {
        return 0;
    }

    return 1;
}

s32 func_80932814_jp(GyoeiCtrl* fish) {
    Uki* uki = fish->uki;
    f32 y = fish->actor.world.pos.y;
    f32 previousY = fish->actor.prevPos.y;

    if (fish->action == 5 || fish->action == 6) {
        return 1;
    }

    if (fish->fish_flags & 0x100) {
        return 0;
    }

    if ((fish->actor.colCheck.colResult.unk5) == 13 &&
        y < previousY) {
        if (fish->action == 5 || fish->action == 6) {
            uki->fishCommand = 0;
        }
        return 0;
    }

    return 1;
}

void func_809328A8_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    f32 rnd = fqrand() * 3.0f;
    func_809321B8_jp(gyo);
    if (DECR(gyo->countdown) == 0) {
        if (rnd < 1.0f) {
            gyo->swimMode = 0;
        } else if (rnd < 2.0f) {
            gyo->swimMode = 1;
        } else {
            gyo->swimMode = 2;
        }
        func_8093382C_jp(gyo, 0);
    }
    if (func_8093246C_jp(gyo, play) == FALSE && func_80932298_jp(gyo, play) != FALSE) {
        func_8093382C_jp(gyo, 3);
    }
}

void func_80932994_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    s32 wait = FALSE;
    if (func_809325CC_jp(gyo) != FALSE) {
        func_8093382C_jp(gyo, 2);
    } else {
        switch (gyo->swimMode) {
            case 0:
                wait = func_80931FAC_jp(gyo, 360.0f, 5.0f, 0.5f);
                break;
            case 1:
                wait = func_80931FAC_jp(gyo, 180.0f, 5.0f, 0.5f);
                if (wait) {
                    fish->actor.world.rot.y = fish->actor.shape.rot.y;
                }
                break;
            case 2:
                if (gyo->fish_flags & 0x80) {
                    func_80931E10_jp(gyo, gyo->targetYaw, 0x400);
                } else {
                    wait = func_80932024_jp(gyo, 180.0f, 5.0f, 1.0f);
                }
                break;
            case 3:
                if (gyo->fish_flags & 0x80) {
                    func_80931E10_jp(gyo, gyo->targetYaw, 0x400);
                } else {
                    wait = func_80931FAC_jp(gyo, 180.0f, 5.0f, 1.5f);
                }
                break;
        }
        if (wait) {
            func_8093382C_jp(gyo, 1);
        } else {
            if (func_8093246C_jp(gyo, play) == FALSE && func_80932298_jp(gyo, play)) {
                func_8093382C_jp(gyo, 3);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932B1C_jp.s")

extern s32 D_80933B48_jp[6];
extern s16 D_80933AB0_jp[6];
extern f32 D_FLT_80933A98_jp[6];
s32 func_800B3780_jp(void);
void func_80931A04_jp(GyoeiCtrl*, Game_Play*, s16);

/* GameCube fish touch counterpart; native random timing and item selection. */
void func_80932C68_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    Uki* uki = gyo->uki;

    if (func_80931EA4_jp(gyo)) {
        return;
    }
    gyo->uki->actor.world.rot.y = fish->actor.world.rot.y;
    gyo->uki->actor.shape.rot.y = fish->actor.shape.rot.y;

    if (DECR(gyo->countdown) == 0) {
        f32 targetDist;
        s16 angle;

        fish->actor.speed = D_FLT_80933A80_jp[gyo->size];
        angle = search_position_angleY(&fish->actor.world.pos, &gyo->uki->actor.world.pos);
        func_80931918_jp(gyo, angle);
        targetDist = search_position_distance(&fish->actor.world.pos, &gyo->uki->actor.world.pos);
        if (targetDist < D_FLT_80933ABC_jp[gyo->size]) {
            if ((func_80931DC4_jp(4.0f) != FALSE && func_80932814_jp(gyo) != FALSE) ||
                DECR(gyo->work23A) == 0) {
                if (uki->fishStatus == 2) {
                    uki->fishCommand = 2;
                    if (func_800B3780_jp() >= 0 && func_80931DC4_jp(20.0f) != FALSE) {
                        gyo->fish_type = D_80933B48_jp[gyo->size];
                    }
                    uki->fishType = gyo->fish_type;
                    uki->child = &fish->actor;
                    func_8093382C_jp(gyo, 5);
                }
            } else {
                uki->unk_260 = TRUE;
                gyo->countdown = D_80933AB0_jp[gyo->size] + (s32)(fqrand2() * 30.0f);
                fish->actor.speed = D_FLT_80933A98_jp[gyo->size] + fqrand2() * 0.2f;
            }
        }
    }
    if (uki->status == 6) {
        uki->fishCommand = 0;
        func_80931A04_jp(gyo, play, 0);
        func_80931B88_jp(gyo, play, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932EB4_jp.s")

extern void sAdo_OngenTrgStart(u16, xyz_t*);

/* GameCube fish comeback counterpart; native bobber state and scale. */
void func_80933254_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    f32 scale;
    Uki* uki = gyo->uki;
    Actor* player;
    xyz_t* pos = &fish->actor.world.pos;

    *pos = uki->floatPos;
    func_80931918_jp(gyo, gyo->uki->actor.world.rot.y);

    if (uki->fishStatus == 3) {
        func_80931F30_jp(gyo);
        if (func_80931DC4_jp(10.0f)) {
            func_80931CDC_jp(gyo, play, 0);
        }
    } else if (uki->fishStatus == 5) {
        player = (Actor*)get_player_actor_withoutCheck(play);
        if ((gyo->fish_flags & 4) == 0) {
            if (gyo->fish_type == 0x20 || gyo->fish_type == 0x21 || gyo->fish_type == 0x22) {
                func_80931B88_jp(gyo, play, 1);
            }
            gyo->swork4 = player->world.rot.y;
            gyo->fish_flags |= 8;
        }
    } else if (uki->fishStatus == 6) {
        gyo->fish_flags |= 0x200;
        if (gyo->animeFrame == 1) {
            sAdo_OngenTrgStart(0x11A, pos);
        }
    } else if (uki->fishStatus == 8) {
        uki->fishStatus = 0;
        func_80931C4C_jp(gyo, play);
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
        scale = D_FLT_80933AD4_jp[gyo->size] * 0.02f;
    }
    func_809318FC_jp(gyo, scale);
    uki->fishPos = *pos;
}

void func_809334A8_jp(GyoeiCtrl* fish, Game_Play* play) {
    GyoeiCtrl* gyo = fish;
    if ((gyo->fish_flags & 0x40) != 0 || func_809325CC_jp(gyo) == FALSE) {
        if (DECR(gyo->countdown) == 0) {
            gyo->fish_flags &= ~0x40;
            func_8093382C_jp(gyo, 1);
        } else {
            chase_f(&fish->actor.speed, 0.0f, 0.04f);
        }
    }
}

void func_8093353C_jp(GyoeiCtrl* fish) {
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
            fish->swork2 = func_80932188_jp(fish);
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

    func_809318E4_jp(fish);
}

void func_80933674_jp(GyoeiCtrl* fish) {
    fish->fish_flags |= 2;
    fish->actor.speed = D_FLT_80933A80_jp[fish->size];
    fish->actor.terminalVelocity = 12.0f;
}

void func_809336AC_jp(GyoeiCtrl* fish) {
    fish->countdown = 0;
    fish->work23A = 5;
    fish->radius = 12.0f;
    func_809318E4_jp(fish);
}

void func_809336E0_jp(GyoeiCtrl* fish) {
    fish->countdown = D_80933960_jp[fish->fish_type].interactionTimer;
    fish->work228 = 3;
    func_809318E4_jp(fish);
}

void func_8093371C_jp(GyoeiCtrl* fish) {
    fish->swork2 = (s16)(fqrand() * 3.0f) + 1;
    fish->targetYaw = (s16)(fqrand2() * 10.0f) + 15;
    func_809318E4_jp(fish);
}

void func_80933790_jp(GyoeiCtrl* fish) {
    fish->fish_flags &= ~2;
    fish->countdown = (s32)(fqrand() * 30.0f) + 100;
    fish->actor.speed = fqrand2() * 0.2f + -0.15f;
    fish->actor.terminalVelocity = 0.0f;
}

void func_8093380C_jp(GyoeiCtrl* fish) {
    fish->work228 = 0;
    fish->countdown = 50;
    fish->actor.speed = 2.0f;
}

void func_8093382C_jp(GyoeiCtrl* fish, s32 action) {
    fish->action = action;
    fish->move = D_80933B94_jp[action];
    D_80933B78_jp[action](fish);
}

void func_80933870_jp(Actor* actor, Game_Play* play) {
    GyoeiCtrl* fish = (GyoeiCtrl*)actor;

    fish->actor.world.pos.y =
        func_80932238_jp(fish->actor.world.pos);

    if (func_809327AC_jp(fish) &&
        func_809326A0_jp(fish) &&
        func_80932814_jp(fish)) {
        fish->move(fish, play);
    } else if (!(fish->fish_flags & 0x100)) {
        fish->countdown = 30;
        fish->fish_flags |= 0x100;
    } else if (DECR(fish->countdown) == 0) {
        fish->fish_flags |= 0x20;
    }
}
