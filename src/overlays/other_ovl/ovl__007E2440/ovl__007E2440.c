#include "global.h"
#include "game.h"
#include "m_actor.h"
#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_collision_obj.h"
#include "m_lib.h"
#include "m_lights.h"
#include "m_player_lib.h"
#include "libc64/qrand.h"
#include "libc/math.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/ovl_Insect/ac_insect.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"

#define aIHT_anime_proc func_808E901C_jp
#define aIHT_avoid func_808E9174_jp
#define aIHT_BGcheck func_808E9258_jp
#define aIHT_fly_init func_808E95B4_jp
#define aIHT_setupAction func_808E95C8_jp

typedef struct Ovl007E2440 Ovl007E2440;

typedef void (*Ovl007E2440Proc)(Ovl007E2440*, Game_Play*);

struct Ovl007E2440 {
    /* 0x000 */ ToolActor tool;
    /* 0x1C0 */ u8 unk_1C0[8];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E2440Proc actionProc;
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ u8 unk_1E4[4];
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
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ Lights pointLight;
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ s16 unk_27C;
    /* 0x27E */ s16 unk_27E;
};

typedef char Ovl007E2440SizeCheck[
    sizeof(Ovl007E2440) == sizeof(InsectSlot) ? 1 : -1
];

typedef char Ovl007E2440ActionCheck[
    offsetof(Ovl007E2440, actionProc) == 0x1D8 ? 1 : -1
];

typedef char Ovl007E2440LightCheck[
    offsetof(Ovl007E2440, pointLight) == 0x264 ? 1 : -1
];

typedef char Ovl007E2440CounterCheck[
    offsetof(Ovl007E2440, unk_27C) == 0x27C ? 1 : -1
];

extern u32 func_80070D28_jp(xyz_t pos, s8* cantDig);
extern s32 func_80072C60_jp(xyz_t pos);
extern s32 func_80076248_jp(u32 attribute);

extern s32 D_808E9930_jp[2];
extern f32 D_FLT_808E9938_jp[6];
extern xyz_t D_FLT_808E9950_jp[9];
extern xyz_t D_808E99BC_jp;
extern Ovl007E2440Proc D_808E99C8_jp[2];
extern Ovl007E2440Proc D_808E99D0_jp[2];


void func_808E8D70_jp(Actor* thisx, Game_Play* game_play);
void aIHT_anime_proc(Ovl007E2440* this);
void func_808E90C4_jp(Ovl007E2440* this, s32 arg1);
void aIHT_avoid(Ovl007E2440* this, Game_Play* game_play);
void aIHT_BGcheck(Ovl007E2440* this);
void func_808E9348_jp(Ovl007E2440* this, Game_Play* game_play);
void func_808E94F8_jp(Ovl007E2440* this, Game_Play* game_play);
void aIHT_fly_init(Ovl007E2440* this, Game_Play* game_play);
void aIHT_setupAction(Ovl007E2440* this, s32 action, Game_Play* game_play);
void func_808E9614_jp(Actor* thisx, Game_Play* game_play);


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E2440/ovl__007E2440/func_808E8D70_jp.s")

void aIHT_anime_proc(Ovl007E2440* this) {
    if (this->unk_224 > 0) {
        this->unk_224--;

        this->unk_258 += 25;
        if (this->unk_258 > 255) {
            this->unk_258 = 255;
        }

        this->unk_25C -= 25;
        if (this->unk_25C < 0) {
            this->unk_25C = 0;
        }
    } else {
        this->unk_224 = 10;
        this->unk_1E0 = D_FLT_808E9938_jp[this->unk_22C];
        this->unk_25C = 255;

        this->unk_22C++;
        if (this->unk_22C > 5) {
            this->unk_22C = 0;
        }

        this->unk_1DC = D_FLT_808E9938_jp[this->unk_22C];
        this->unk_258 = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E2440/ovl__007E2440/func_808E90C4_jp.s")

void aIHT_avoid(Ovl007E2440* this, Game_Play* game_play) {
    Actor* actor = &this->tool.actor;

    func_808E90C4_jp(this, 1);

    actor->gravity += 1.5f;
    actor->velocity.y += actor->gravity;

    if (this->unk_228 != 0) {
        this->unk_228--;
    }

    if (this->unk_228 < 12) {
        this->unk_260 += 22;
    }

    if (this->unk_228 == 0 || this->unk_260 >= 255) {
        this->unk_260 = 255;
        this->unk_258 = 0;
        this->unk_25C = 0;
        this->active = 0;

        if (this->hasLight != 0) {
            Global_light_list_delete(&game_play->glight, this->light);
            this->hasLight = 0;
        }

        ClObjPipe_dt(game_play, &this->collider);
    }
}

void aIHT_BGcheck(Ovl007E2440* this) {
    Actor* actor = &this->tool.actor;

    if ((actor->colCheck.colResult.hitWall & 2) ||
        (actor->colCheck.colResult.unk1 & 2)) {
        if (this->unk_240 == 0) {
            u16 angle = actor->world.rot.y;

            if (angle > 0x2000 && angle <= 0x6000) {
                this->unk_244 -= 40.0f;
            } else if (angle > 0x6000 && angle <= 0xA000) {
                this->unk_248 += 40.0f;
            } else if (angle > 0xA000 && angle <= 0xE000) {
                this->unk_244 += 40.0f;
            } else {
                this->unk_248 -= 40.0f;
            }

            this->unk_240 = 1;
        }
    } else {
        this->unk_240 = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E2440/ovl__007E2440/func_808E9348_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E2440/ovl__007E2440/func_808E94F8_jp.s")

void aIHT_fly_init(Ovl007E2440* this, Game_Play* game_play) {
    this->unk_230 = 0;
    this->tool.actor.world.rot.x = 0;
}

void aIHT_setupAction(Ovl007E2440* this, s32 action,
                      Game_Play* game_play) {
    this->action = action;
    this->actionProc = D_808E99D0_jp[action];
    D_808E99C8_jp[action](this, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E2440/ovl__007E2440/func_808E9614_jp.s")
