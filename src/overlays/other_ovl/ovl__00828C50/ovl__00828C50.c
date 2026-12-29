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

typedef struct Fish Fish;
typedef void (*FishInitProc)(Fish*);
typedef void (*FishMoveProc)(Fish*, Game_Play*);
struct Fish {
    Actor actor;
    u8 unk_174[0x54];
    Uki* uki;
    s32 exist;
    s32 draw_type;
    s32 fish_type;
    s16 size;
    u8 unk_1DA[2];
    s32 action;
    FishMoveProc move;
    u8 unk_1E4[0xC];
    f32 radius;
    u8 unk_1F4[0x20];
    s32 countdown;
    u8 unk_218[0xC];
    f32 phase;
    s16 work228;
    s16 timer;
    s16 swork2;
    s16 targetYaw;
    u8 unk_230[0xA];
    s16 work23A;
    u16 fish_flags;
    u8 swimMode;
    u8 escape_flag;
    u8 unk_240[8];
};
typedef char FishSizeCheck[(sizeof(Fish)==0x248)?1:-1];
typedef char FishActionCheck[(offsetof(Fish,action)==0x1DC)?1:-1];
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
extern FishMoveProc D_80933B94_jp[7];
extern s32 func_800B3A74_jp(void);
extern s32 func_800B3A84_jp(xyz_t*);
extern s32 func_800B3C14_jp(xyz_t*);
extern u32 func_80070D28_jp(xyz_t,s8*);
extern void func_80931B88_jp(Fish*,Game_Play*,s32);
void func_809318E4_jp(Fish* fish);
void func_809318FC_jp(Fish* fish, f32 value);
void func_80931918_jp(Fish* fish, s16 angle);
s32 func_80931DC4_jp(f32 range);
s32 func_80931E10_jp(Fish* fish, s16 target, s16 step);
f32 func_80931EF4_jp(f32 amplitude, s16 angle);
void func_80931F30_jp(Fish* fish);
s32 func_80931FAC_jp(Fish* fish, f32 target,
                    f32 step, f32 amplitude);
s32 func_80932024_jp(Fish* fish, f32 target,
                    f32 step, f32 amplitude);
s16 func_8093214C_jp(Fish* fish);
s16 func_80932188_jp(Fish* fish);
void func_809321B8_jp(Fish* fish);
f32 func_80932238_jp(xyz_t pos);
void func_8093382C_jp(Fish* fish, s32 action);
void func_809317D0_jp(Fish* fish, Game_Play* play);
void func_8093353C_jp(Fish* fish);
void func_80933674_jp(Fish* fish);
void func_809336AC_jp(Fish* fish);
void func_809336E0_jp(Fish* fish);
void func_8093371C_jp(Fish* fish);
void func_80933790_jp(Fish* fish);
void func_8093380C_jp(Fish* fish);
void func_809328A8_jp(Fish* fish, Game_Play* play);
void func_80932994_jp(Fish* fish, Game_Play* play);
void func_809334A8_jp(Fish* fish, Game_Play* play);
s32 func_809325CC_jp(Fish* fish);
s32 func_809327AC_jp(Fish* fish);
s32 func_80932814_jp(Fish* fish);
s32 func_809326A0_jp(Fish* fish);
s32 func_80932298_jp(Fish* fish, Game_Play* play);
void func_80932B1C_jp(Fish* fish, Game_Play* play);
s32 func_80931EA4_jp(Fish* fish);
s32 func_8093246C_jp(Fish* fish, Game_Play* play);
void func_80931CDC_jp(Fish* fish, Game_Play* play, s16 type);
void func_80933870_jp(Actor* actor, Game_Play* play);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809317D0_jp.s")

void func_809318E4_jp(Fish* fish) {
    fish->actor.speed = 0.0f;
    fish->actor.terminalVelocity = 0.0f;
}

void func_809318FC_jp(Fish* fish, f32 value) {
    fish->actor.scale.x = value;
    fish->actor.scale.y = value;
    fish->actor.scale.z = value;
}

void func_80931918_jp(Fish* fish, s16 angle) {
    fish->actor.world.rot.y = angle;
    fish->actor.shape.rot.y = angle;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931934_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931B88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931C4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931CDC_jp.s")

s32 func_80931DC4_jp(f32 range) {
    u8 result = 0;

    if (fqrand() * range < 1.0f) {
        result = 1;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80931E10_jp.s")

s32 func_80931EA4_jp(Fish* fish) {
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

void func_80931F30_jp(Fish* fish) {
    fish->actor.world.pos.x +=
        D_FLT_80933B2C_jp[fish->size] *
        sin_s(fish->actor.world.rot.y);

    fish->actor.world.pos.z +=
        D_FLT_80933B2C_jp[fish->size] *
        cos_s(fish->actor.world.rot.y);
}

s32 func_80931FAC_jp(Fish* fish, f32 target,
                    f32 step, f32 amplitude) {
    s32 done = chase_f(&fish->phase, target, step);

    fish->actor.speed =
        func_80931EF4_jp(amplitude, (s16)(fish->phase * 182.0444489f));

    return done;
}

s32 func_80932024_jp(Fish* fish, f32 target,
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

s16 func_8093214C_jp(Fish* fish) {
    xyz_t flow;

    mCoBG_GetWaterFlow(&flow, fish->actor.colCheck.colResult.unk5);
    return atans_table(flow.z, flow.x);
}

s16 func_80932188_jp(Fish* fish) {
    return func_8093214C_jp(fish) + 0x8000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809321B8_jp.s")

f32 func_80932238_jp(xyz_t pos) {
    return mCoBG_GetWaterHeight_File(
        pos, "../ac_gyo_test.c", 621) - 8.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932298_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_8093246C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809325CC_jp.s")

s32 func_809326A0_jp(Fish* fish) {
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

s32 func_809327AC_jp(Fish* fish) {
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

s32 func_80932814_jp(Fish* fish) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809328A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932994_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932B1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932C68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80932EB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_80933254_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00828C50/ovl__00828C50/func_809334A8_jp.s")

void func_8093353C_jp(Fish* fish) {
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

void func_80933674_jp(Fish* fish) {
    fish->fish_flags |= 2;
    fish->actor.speed = D_FLT_80933A80_jp[fish->size];
    fish->actor.terminalVelocity = 12.0f;
}

void func_809336AC_jp(Fish* fish) {
    fish->countdown = 0;
    fish->work23A = 5;
    fish->radius = 12.0f;
    func_809318E4_jp(fish);
}

void func_809336E0_jp(Fish* fish) {
    fish->countdown = D_80933960_jp[fish->fish_type].interactionTimer;
    fish->work228 = 3;
    func_809318E4_jp(fish);
}

void func_8093371C_jp(Fish* fish) {
    fish->swork2 = (s16)(fqrand() * 3.0f) + 1;
    fish->targetYaw = (s16)(fqrand2() * 10.0f) + 15;
    func_809318E4_jp(fish);
}

void func_80933790_jp(Fish* fish) {
    fish->fish_flags &= ~2;
    fish->countdown = (s32)(fqrand() * 30.0f) + 100;
    fish->actor.speed = fqrand2() * 0.2f + -0.15f;
    fish->actor.terminalVelocity = 0.0f;
}

void func_8093380C_jp(Fish* fish) {
    fish->work228 = 0;
    fish->countdown = 50;
    fish->actor.speed = 2.0f;
}

void func_8093382C_jp(Fish* fish, s32 action) {
    fish->action = action;
    fish->move = D_80933B94_jp[action];
    D_80933B78_jp[action](fish);
}

void func_80933870_jp(Actor* actor, Game_Play* play) {
    Fish* fish = (Fish*)actor;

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
