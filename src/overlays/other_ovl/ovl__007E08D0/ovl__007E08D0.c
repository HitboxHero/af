#include "global.h"
#include "m_actor.h"
#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_field_info.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "libc64/qrand.h"
#include "libc/math.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/ovl_Insect/ac_insect.h"

#define aITB_actor_init func_808E7200_jp
#define aITB_BGcheck func_808E73FC_jp
#define aITB_fly_ctrl func_808E7510_jp
#define aITB_move_spd_set func_808E759C_jp
#define aITB_anime_proc func_808E764C_jp
#define aITB_fly_init func_808E7D34_jp
#define aITB_setupAction func_808E7F64_jp
#define aITB_actor_move func_808E7FB0_jp

typedef struct Ovl007E08D0 Ovl007E08D0;

typedef void (*Ovl007E08D0Proc)(Ovl007E08D0*, Game_Play*);

struct Ovl007E08D0 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E08D0Proc actionProc;
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[8];
    /* 0x1E8 */ f32 speedStep;
    /* 0x1EC */ f32 targetSpeed;
    /* 0x1F0 */ u8 unk_1F0[4];
    /* 0x1F4 */ f32 patience;
    /* 0x1F8 */ ClObjPipe collider;
    /* 0x214 */ f32 collisionRadius;
    /* 0x218 */ s32 collisionMode;
    /* 0x21C */ u16 unk_21C;
    /* 0x21E */ u8 unk_21E[2];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[4];
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ u8 unk_24C[8];
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[0x18];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
};

typedef char Ovl007E08D0SizeCheck[
    sizeof(Ovl007E08D0) == sizeof(InsectSlot) ? 1 : -1
];

typedef char Ovl007E08D0ActionCheck[
    offsetof(Ovl007E08D0, actionProc) == 0x1D8 ? 1 : -1
];

typedef char Ovl007E08D0WorkCheck[
    offsetof(Ovl007E08D0, unk_258) == 0x258 ? 1 : -1
];

extern s32 func_80072C60_jp(xyz_t pos);
extern f32 func_80071AB8_jp(xyz_t pos);
extern u32 func_80070D28_jp(xyz_t pos, s8* cantDig);
extern s32 func_80076248_jp(u32 attribute);

extern s16 D_808E80C0_jp[4];
extern Ovl007E08D0Proc D_808E80C8_jp[3];
extern Ovl007E08D0Proc D_808E80D4_jp[3];

void aITB_actor_init(Actor* actor, Game_Play* play);
s32 aITB_BGcheck(Ovl007E08D0* insect, Game_Play* play);
void func_808E748C_jp(Ovl007E08D0* insect);
void aITB_fly_ctrl(Ovl007E08D0* insect, Game_Play* play);
void aITB_move_spd_set(Ovl007E08D0* insect);
void aITB_anime_proc(Ovl007E08D0* insect);
void func_808E7690_jp(Ovl007E08D0* insect, Game_Play* play);
void func_808E7768_jp(Ovl007E08D0* insect, Game_Play* play);
void func_808E78C0_jp(Ovl007E08D0* insect, Game_Play* play);
void func_808E7C34_jp(Ovl007E08D0* insect, Game_Play* play);
void aITB_fly_init(Ovl007E08D0* insect, Game_Play* play);
void func_808E7D5C_jp(Ovl007E08D0* insect, Game_Play* play);
void aITB_setupAction(Ovl007E08D0* insect, s32 action,
                      Game_Play* play);
void aITB_actor_move(Actor* actor, Game_Play* play);


void aITB_actor_init(Actor* actor, Game_Play* play) {
    Ovl007E08D0* insect = (Ovl007E08D0*)actor;
    u16* unit;

    actor->update = aITB_actor_move;
    actor->gravity = 0.1f;
    insect->collisionMode = 1;

    switch (insect->type) {
        case 9:
            insect->unk_21C = 0x2D09;
            break;
        case 10:
            insect->unk_21C = 0x2D0A;
            break;
        case 11:
            insect->unk_21C = 0x2D0B;
            break;
        case 12:
            insect->unk_21C = 0x2D0C;
            break;
    }

    if (actor->params == 0) {
        unit = mFI_GetUnitFG(actor->world.pos);

        if (func_80072C60_jp(actor->world.pos) == 1 ||
            unit == NULL ||
            *unit == 0xFFFF ||
            ((*unit & 0xF000) >> 12) == 5 ||
            common_data.weather == 1) {
            actor->params = 2;
            return;
        }

        insect->unk_244 = fqrand() * 10.0f + 52.0f;

        actor->world.pos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f)
            + 20.0f;

        actor->world.rot.y = 32768.0f - fqrand() * 65536.0f;
        actor->shape.rot.y = actor->world.rot.y;

        aITB_setupAction(insect, 1, play);
    } else {
        aITB_setupAction(insect, 0, play);
    }
}

s32 aITB_BGcheck(Ovl007E08D0* insect, Game_Play* play) {
    Actor* actor = &insect->actor;

    if ((actor->colCheck.colResult.hitWall & 2) ||
        (actor->colCheck.colResult.unk1 & 2) ||
        actor->colCheck.colResult.onGround) {
        actor->world.rot.y += 0x4000;

        if (++insect->unk_22C >= 4) {
            actor->params = 3;
            aITB_setupAction(insect, 0, play);
            return 2;
        }

        return 1;
    }

    insect->unk_22C = 0;
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0/func_808E748C_jp.s")

void aITB_fly_ctrl(Ovl007E08D0* insect, Game_Play* play) {
    if (insect->type != 12 &&
        insect->actor.speed == insect->targetSpeed) {
        if (insect->unk_224 <= 0) {
            if (fabsf(insect->actor.speed) < 0.008f) {
                aITB_setupAction(insect, 2, play);
            } else {
                insect->targetSpeed = 0.0f;
            }
        } else {
            insect->unk_224--;
        }
    }
}

void aITB_move_spd_set(Ovl007E08D0* insect) {
    if (insect->type == 12) {
        insect->targetSpeed = fqrand() * 2.0f + 4.0f;
    } else {
        insect->targetSpeed = fqrand() * 2.0f + 2.0f;
        insect->unk_224 = 10;

        if (insect->type == 11) {
            insect->unk_224 = 12;
            insect->targetSpeed = fqrand() * 2.0f + 2.4f;
        }
    }

    insect->speedStep = 0.2f;
}

void aITB_anime_proc(Ovl007E08D0* insect) {
    insect->unk_1DC += 1.0f;

    if (insect->unk_1DC >= 2.0f) {
        insect->unk_1DC -= 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0/func_808E7690_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0/func_808E7768_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0/func_808E78C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0/func_808E7C34_jp.s")

void aITB_fly_init(Ovl007E08D0* insect, Game_Play* play) {
    insect->actor.shape.rot.y = insect->actor.world.rot.y;
    aITB_move_spd_set(insect);
}

void func_808E7D5C_jp(Ovl007E08D0* insect, Game_Play* play) {
    Actor* actor = &insect->actor;
    s32 i;
    s16 angle;
    u32 attribute;

    if (insect->unk_234 == 0) {
        actor->world.rot.y +=
            D_808E80C0_jp[(s32)(fqrand() * 4.0f)];
    }

    insect->unk_22C = 0;
    insect->unk_230 = 0;
    insect->unk_23C = 0;
    insect->patience = 0.0f;

    if (insect->unk_234 == 3) {
        insect->unk_224 = 100;
        actor->terminalVelocity = 0.0f;
        actor->speed = 1.0f;
        insect->targetSpeed = fqrand() * 2.0f + 2.0f;
    } else {
        actor->speed = 0.0f;
        insect->speedStep = 0.0f;
        insect->unk_224 = 0;

        if (play->unk_1EA0 % 100 < 20) {
            attribute = func_80070D28_jp(
                actor->world.pos, NULL
            );

            if (insect->type != 12 &&
                func_80076248_jp(attribute) == 1) {
                insect->unk_230 = 1;
            }
        }

        actor->world.rot.y += 0x4000;
        angle = actor->shape.rot.y;
        actor->shape.rot.y = actor->world.rot.y;

        mCoBG_BgCheckControll(
            NULL,
            actor,
            12.0f,
            insect->collisionRadius,
            1,
            0,
            0
        );

        actor->shape.rot.y = angle;

        for (i = 0; i < 4; i++) {
            if (aITB_BGcheck(insect, play) != 1) {
                return;
            }

            actor->shape.rot.y = actor->world.rot.y;

            mCoBG_BgCheckControll(
                NULL,
                actor,
                12.0f,
                insect->collisionRadius,
                1,
                0,
                0
            );
        }

        actor->shape.rot.y = angle;
    }
}

void aITB_setupAction(Ovl007E08D0* insect, s32 action,
                      Game_Play* play) {
    insect->action = action;
    insect->actionProc = D_808E80D4_jp[action];
    D_808E80C8_jp[action](insect, play);
}

void aITB_actor_move(Actor* actor, Game_Play* play) {
    Ovl007E08D0* insect = (Ovl007E08D0*)actor;

    if (func_800B3B74_jp() == actor) {
        insect->unk_258 = 255;

        if (insect->action != 1) {
            aITB_setupAction(insect, 1, play);
        }

        return;
    }

    insect->actionProc(insect, play);

    if (insect->unk_220 > 0) {
        insect->unk_220--;
    }

    if (insect->action != 0) {
        if (insect->unk_220 == 0) {
            actor->params = 1;
        }

        if (actor->params != 0) {
            aITB_setupAction(insect, 0, play);
            return;
        }
    }

    if (actor->params == 0 &&
        insect->unk_234 < 2 &&
        insect->unk_230 == 0) {
        func_808E748C_jp(insect);
    }

    if (insect->unk_234 < 2) {
        aITB_anime_proc(insect);
    }
}
