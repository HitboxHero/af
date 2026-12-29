#include "global.h"
#include "m_actor.h"
#include "m_collision_bg.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "libc64/qrand.h"
#include "libc/math.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/actors/ovl_Insect/ac_insect.h"

#define aIKB_actor_init func_808EA2C0_jp
#define aIKB_anime_proc func_808EA404_jp
#define aIKB_wait_init func_808EA898_jp
#define aIKB_setupAction func_808EA8AC_jp
#define aIKB_actor_move func_808EA8F8_jp

typedef struct Ovl007E3990 Ovl007E3990;
typedef void (*Ovl007E3990Proc)(Ovl007E3990*, Game_Play*);

struct Ovl007E3990 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E3990Proc actionProc;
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
    /* 0x22C */ u8 unk_22C[8];
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x10];
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[0x18];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
};

typedef char Ovl007E3990SizeCheck[
    sizeof(Ovl007E3990) == sizeof(InsectSlot) ? 1 : -1
];

typedef char Ovl007E3990TypeCheck[
    offsetof(Ovl007E3990, type) == 0x1CC ? 1 : -1
];

typedef char Ovl007E3990ProcCheck[
    offsetof(Ovl007E3990, actionProc) == 0x1D8 ? 1 : -1
];

typedef char Ovl007E3990PatienceCheck[
    offsetof(Ovl007E3990, patience) == 0x1F4 ? 1 : -1
];

typedef char Ovl007E3990WorkCheck[
    offsetof(Ovl007E3990, unk_234) == 0x234 ? 1 : -1
];

typedef char Ovl007E3990RotationCheck[
    offsetof(Ovl007E3990, unk_240) == 0x240 ? 1 : -1
];

extern s32 func_800B3AD4_jp(const xyz_t* pos);
extern s32 func_800B3C64_jp(xyz_t* pos);
extern s32 func_800B5B70_jp(const xyz_t* pos);

extern s16 D_808EA940_jp[2];
extern f32 D_FLT_808EA944_jp[2];
extern Ovl007E3990Proc D_808EA94C_jp[2];
extern Ovl007E3990Proc D_808EA954_jp[2];

void aIKB_actor_init(Actor* actor, Game_Play* play);
void aIKB_anime_proc(Ovl007E3990* insect);
void func_808EA448_jp(Ovl007E3990* insect, Game_Play* play);
void func_808EA584_jp(Ovl007E3990* insect, Game_Play* play);
void func_808EA778_jp(Ovl007E3990* insect, Game_Play* play);
void aIKB_wait_init(Ovl007E3990* insect, Game_Play* play);
void aIKB_setupAction(Ovl007E3990* insect, s32 action,
                      Game_Play* play);
void aIKB_actor_move(Actor* actor, Game_Play* play);


void aIKB_actor_init(Actor* actor, Game_Play* play) {
    Ovl007E3990* insect = (Ovl007E3990*)actor;

    actor->update = aIKB_actor_move;

    switch (insect->type) {
        case 0x13:
            insect->unk_21C = 0x2D13;
            break;

        case 0x14:
            insect->unk_21C = 0x2D14;
            break;

        case 0x15:
            insect->unk_21C = 0x2D15;
            break;

        case 0x16:
            insect->unk_21C = 0x2D16;
            break;

        case 0x17:
            insect->unk_21C = 0x2D17;
            break;

        case 0x1D:
            insect->unk_21C = 0x2D1D;
            break;

        case 0x1E:
            insect->unk_21C = 0x2D1E;
            break;

        case 0x1F:
            insect->unk_21C = 0x2D1F;
            break;
    }

    if (actor->params == 0) {
        actor->world.pos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos2(actor->world.pos,
                                              -40.0f) + 5.0f;
        actor->world.pos.z += 15.0f;
        actor->shape.drawShadow = 0;

        aIKB_setupAction(insect, 1, play);

        actor->shape.rot.x = 0x4000;
        insect->unk_240 = actor->shape.rot.y;
    } else {
        aIKB_setupAction(insect, 0, play);
    }
}

void aIKB_anime_proc(Ovl007E3990* insect) {
    insect->unk_1DC += 1.0f;

    if (insect->unk_1DC >= 2.0f) {
        insect->unk_1DC -= 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3990/ovl__007E3990/func_808EA448_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3990/ovl__007E3990/func_808EA584_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3990/ovl__007E3990/func_808EA778_jp.s")

void aIKB_wait_init(Ovl007E3990* insect, Game_Play* play) {
    insect->actor.shape.rot.y = -0x8000;
}

void aIKB_setupAction(Ovl007E3990* insect, s32 action,
                      Game_Play* play) {
    insect->action = action;
    insect->actionProc = D_808EA954_jp[action];
    D_808EA94C_jp[action](insect, play);
}

void aIKB_actor_move(Actor* actor, Game_Play* play) {
    Ovl007E3990* insect = (Ovl007E3990*)actor;

    if (func_800B3B74_jp() != actor) {
        insect->actionProc(insect, play);
    }
}
