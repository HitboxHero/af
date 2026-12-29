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

#define aISM_anime_proc func_808E9BE8_jp
#define aISM_wait_init func_808EA13C_jp
#define aISM_setupAction func_808EA150_jp
#define aISM_actor_move func_808EA19C_jp

typedef struct Ovl007E3170 Ovl007E3170;

typedef void (*Ovl007E3170Proc)(
    Ovl007E3170* insect,
    Game_Play* play
);

struct Ovl007E3170 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E3170Proc actionProc;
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
    /* 0x238 */ u8 unk_238[0x1C];
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[0x18];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
};

typedef char Ovl007E3170SizeCheck[
    sizeof(Ovl007E3170) == 0x280 ? 1 : -1
];

typedef char Ovl007E3170ActionCheck[
    offsetof(Ovl007E3170, actionProc) == 0x1D8 ? 1 : -1
];

typedef char Ovl007E3170WorkCheck[
    offsetof(Ovl007E3170, unk_234) == 0x234 ? 1 : -1
];

typedef char Ovl007E3170ValueCheck[
    offsetof(Ovl007E3170, unk_258) == 0x258 ? 1 : -1
];

extern s32 func_800B3AD4_jp(const xyz_t* pos);
extern s32 func_800B3C64_jp(xyz_t* pos);
extern s32 func_800B5B70_jp(const xyz_t* pos);

extern f32 D_FLT_808EA1E4_jp[2];
extern Ovl007E3170Proc D_808EA1EC_jp[2];
extern Ovl007E3170Proc D_808EA1F4_jp[2];

void func_808E9AA0_jp(Actor* actor, Game_Play* play);
void aISM_anime_proc(Ovl007E3170* insect);
void func_808E9C2C_jp(Ovl007E3170* insect, Game_Play* play);
void func_808E9D40_jp(Ovl007E3170* insect, Game_Play* play);
void func_808EA020_jp(Ovl007E3170* insect, Game_Play* play);
void aISM_wait_init(Ovl007E3170* insect, Game_Play* play);
void aISM_setupAction(Ovl007E3170* insect, s32 action,
                      Game_Play* play);
void aISM_actor_move(Actor* actor, Game_Play* play);


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3170/ovl__007E3170/func_808E9AA0_jp.s")

void aISM_anime_proc(Ovl007E3170* insect) {
    insect->unk_1DC += 1.0f;

    if (insect->unk_1DC >= 2.0f) {
        insect->unk_1DC -= 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3170/ovl__007E3170/func_808E9C2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E3170/ovl__007E3170/func_808E9D40_jp.s")

void func_808EA020_jp(Ovl007E3170* insect, Game_Play* play) {
    Actor* actor = &insect->actor;
    f32 rand = fqrand();

    actor->speed = 4.0f;
    actor->terminalVelocity = 12.0f;
    actor->gravity = 0.06f;
    actor->shape.rot.x = 0;
    insect->unk_228 = 40;

    if (actor->params == 0) {
        actor->shape.rot.y =
            D_FLT_808EA1E4_jp[rand >= 0.5f] +
            (rand * 16384.0f - 8192.0f);

        actor->world.rot.y = actor->shape.rot.y;
    } else {
        Actor* player =
            (Actor*)get_player_actor_withoutCheck(play);

        actor->shape.rot.y = player->shape.rot.y;
        actor->shape.rot.y =
            actor->shape.rot.y -
            (s32)(fqrand() * 21844.0f) + 0x2AAA;

        actor->world.rot.y = actor->shape.rot.y;
    }

    actor->params = 3;
    actor->shape.drawShadow = 1;
}

void aISM_wait_init(Ovl007E3170* insect, Game_Play* play) {
    insect->actor.shape.rot.y = -0x8000;
}

void aISM_setupAction(Ovl007E3170* insect, s32 action,
                      Game_Play* play) {
    insect->action = action;
    insect->actionProc = D_808EA1F4_jp[action];

    D_808EA1EC_jp[action](insect, play);
}

void aISM_actor_move(Actor* actor, Game_Play* play) {
    Ovl007E3170* insect = (Ovl007E3170*)actor;

    if (func_800B3B74_jp() != actor) {
        insect->actionProc(insect, play);
    }
}
