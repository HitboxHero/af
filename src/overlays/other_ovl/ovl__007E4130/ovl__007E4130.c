#include "global.h"
#include "m_actor.h"
#include "m_collision_bg.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "m_field_info.h"
#include "m_common_data.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/actors/ovl_Insect/ac_insect.h"

#define aIGK_anime_proc func_808EAC8C_jp
#define aIGK_setupAction func_808EB508_jp
#define aIGK_actor_move func_808EB554_jp

typedef struct Ovl007E4130 Ovl007E4130;
typedef void (*Ovl007E4130Proc)(Ovl007E4130*, Game_Play*);

struct Ovl007E4130 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E4130Proc actionProc;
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
    /* 0x238 */ u8 unk_238[8];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x10];
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[0x18];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
};

extern xyz_t D_FLT_808EB5A0_jp[5];
extern s16 D_808EB5DC_jp[2];
extern s32 D_808EB5E0_jp[16];
extern f32 D_FLT_808EB620_jp[2];
extern Ovl007E4130Proc D_808EB628_jp[2];
extern Ovl007E4130Proc D_808EB630_jp[2];

void func_808EAA60_jp(Actor* actor, Game_Play* play);
void aIGK_anime_proc(Ovl007E4130* insect);
void func_808EACD0_jp(Ovl007E4130* insect, Game_Play* play);
void func_808EAE0C_jp(Ovl007E4130* insect, Game_Play* play);
void func_808EB350_jp(Ovl007E4130* insect, Game_Play* play);
void func_808EB4A0_jp(Ovl007E4130* insect, Game_Play* play);
void aIGK_setupAction(Ovl007E4130* insect, s32 action,
                      Game_Play* play);
void aIGK_actor_move(Actor* actor, Game_Play* play);

typedef char Ovl007E4130SizeCheck[sizeof(Ovl007E4130) == sizeof(InsectSlot) ? 1 : -1];
typedef char Ovl007E4130ActionCheck[offsetof(Ovl007E4130, actionProc) == 0x1D8 ? 1 : -1];


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E4130/ovl__007E4130/func_808EAA60_jp.s")

void aIGK_anime_proc(Ovl007E4130* insect) {
    insect->unk_1DC += 1.0f;

    if (insect->unk_1DC >= 2.0f) {
        insect->unk_1DC -= 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E4130/ovl__007E4130/func_808EACD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E4130/ovl__007E4130/func_808EAE0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E4130/ovl__007E4130/func_808EB350_jp.s")

void func_808EB4A0_jp(Ovl007E4130* insect,
                      Game_Play* play) {
    insect->actor.speed = 0.0f;
    insect->speedStep = 0.0f;
    insect->unk_240 = 0;
    insect->unk_22C = 0;

    if (insect->unk_230 == 5) {
        insect->unk_224 = (s32)(fqrand() * 90.0f) + 90;
    }
}

void aIGK_setupAction(Ovl007E4130* insect, s32 action,
                      Game_Play* play) {
    insect->action = action;
    insect->actionProc = D_808EB630_jp[action];

    D_808EB628_jp[action](insect, play);
}

void aIGK_actor_move(Actor* actor, Game_Play* play) {
    Ovl007E4130* insect = (Ovl007E4130*)actor;

    if (func_800B3B74_jp() != actor) {
        insect->actionProc(insect, play);
    }
}
