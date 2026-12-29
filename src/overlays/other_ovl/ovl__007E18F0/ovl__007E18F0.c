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

#define aITT_anime_proc func_808E8408_jp
#define aITT_wait func_808E8800_jp
#define aITT_move_init func_808E892C_jp
#define aITT_wait_init func_808E8968_jp
#define aITT_setupAction func_808E89B8_jp
#define aITT_actor_move func_808E8A04_jp

typedef struct Ovl007E18F0 Ovl007E18F0;
typedef void (*Ovl007E18F0Proc)(Ovl007E18F0*, Game_Play*);

struct Ovl007E18F0 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[4];
    /* 0x1D4 */ s32 action;
    /* 0x1D8 */ Ovl007E18F0Proc actionProc;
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
    /* 0x22C */ u8 unk_22C[0xC];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0x14];
    /* 0x254 */ void* bank;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[0x18];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
};

typedef char Ovl007E18F0SizeCheck[
    sizeof(Ovl007E18F0) == 0x280 ? 1 : -1
];

typedef char Ovl007E18F0TypeCheck[
    offsetof(Ovl007E18F0, type) == 0x1CC ? 1 : -1
];

typedef char Ovl007E18F0SpeedCheck[
    offsetof(Ovl007E18F0, speedStep) == 0x1E8 ? 1 : -1
];

typedef char Ovl007E18F0CollisionCheck[
    offsetof(Ovl007E18F0, collisionMode) == 0x218 ? 1 : -1
];

extern s32 func_800B3C64_jp(xyz_t* pos);

extern xyz_t D_FLT_808E8BF0_jp[5];
extern s32 D_808E8C2C_jp[16];
extern Ovl007E18F0Proc D_808E8C6C_jp[3];
extern Ovl007E18F0Proc D_808E8C78_jp[3];

void func_808E8220_jp(Actor* actor, Game_Play* play);
void aITT_anime_proc(Ovl007E18F0* insect);
void func_808E844C_jp(Ovl007E18F0* insect, Game_Play* play);
void func_808E85A0_jp(Ovl007E18F0* insect, Game_Play* play);
void aITT_wait(Ovl007E18F0* insect, Game_Play* play);
void func_808E8868_jp(Ovl007E18F0* insect, Game_Play* play);
void aITT_move_init(Ovl007E18F0* insect, Game_Play* play);
void aITT_wait_init(Ovl007E18F0* insect, Game_Play* play);
void aITT_setupAction(Ovl007E18F0* insect, s32 action,
                      Game_Play* play);
void aITT_actor_move(Actor* actor, Game_Play* play);


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E18F0/ovl__007E18F0/func_808E8220_jp.s")

void aITT_anime_proc(Ovl007E18F0* insect) {
    insect->unk_1DC += 1.0f;

    if (insect->unk_1DC >= 2.0f) {
        insect->unk_1DC -= 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E18F0/ovl__007E18F0/func_808E844C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E18F0/ovl__007E18F0/func_808E85A0_jp.s")

void aITT_wait(Ovl007E18F0* insect, Game_Play* play) {
    if (insect->patience > 90.0f) {
        aITT_setupAction(insect, 0, play);
    } else if (insect->unk_224 == 0) {
        aITT_setupAction(insect, 1, play);
    } else {
        insect->unk_224--;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007E18F0/ovl__007E18F0/func_808E8868_jp.s")

void aITT_move_init(Ovl007E18F0* insect, Game_Play* play) {
    insect->unk_224 = 90 + (s32)(play->unk_1EA0 % 60);
    insect->unk_23C = 0;
    insect->targetSpeed = 0.4f;
    insect->speedStep = 0.1f;
}

void aITT_wait_init(Ovl007E18F0* insect, Game_Play* play) {
    insect->unk_224 = 90 + (s32)(fqrand() * 90.0f);
    insect->actor.speed = 0.0f;
    insect->speedStep = 0.0f;
}

void aITT_setupAction(Ovl007E18F0* insect, s32 action,
                      Game_Play* play) {
    insect->action = action;
    insect->actionProc = D_808E8C78_jp[action];

    D_808E8C6C_jp[action](insect, play);
}

void aITT_actor_move(Actor* actor, Game_Play* play) {
    Ovl007E18F0* insect = (Ovl007E18F0*)actor;
    xyz_t pos;
    f32 dx;
    f32 dz;

    if (func_800B3B74_jp() == actor) {
        return;
    }

    if (insect->action != 0) {
        if (insect->unk_220 > 0) {
            insect->unk_220--;
        }

        dx = common_data.unk_10A6C.x - actor->world.pos.x;
        dz = common_data.unk_10A6C.z - actor->world.pos.z;

        if (sqrtf(dx * dx + dz * dz) < 60.0f ||
            insect->unk_220 == 0) {
            insect->patience = 90.0f;
            aITT_setupAction(insect, 0, play);
            return;
        }

        if (func_800B3B24_jp(&pos) &&
            func_800B3B74_jp() != actor) {
            dx = pos.x - actor->world.pos.x;
            dz = pos.z - actor->world.pos.z;

            if (sqrtf(dx * dx + dz * dz) < 70.0f) {
                insect->patience = 90.0f;
                aITT_setupAction(insect, 0, play);
                return;
            }
        }

        if (func_800B3C64_jp(&pos)) {
            dx = pos.x - actor->world.pos.x;
            dz = pos.z - actor->world.pos.z;

            if (sqrtf(dx * dx + dz * dz) < 60.0f) {
                insect->patience = 90.0f;
                aITT_setupAction(insect, 0, play);
                return;
            }
        }
    }

    insect->actionProc(insect, play);
}
