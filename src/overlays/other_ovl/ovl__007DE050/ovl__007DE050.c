#include "global.h"
#include "m_collision_bg.h"
#include "m_actor.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "libc/stddef.h"

#define aIBT_anime_proc func_808E4B7C_jp

/* Native grasshopper slot view (GameCube counterpart ac_ins_batta). */
typedef struct Batta {
    Actor actor;
    u8 unk_174[0x58];
    s32 type;
    u8 unk_1D0[0xC];
    f32 animeFrame;
    u8 unk_1E0[0x34];
    f32 heightOffset;
    u8 unk_218[0xC];
    s32 timer;
    s32 unk_228;
    u8 unk_22C[8];
    s32 unk_234;
    u8 unk_238[0x20];
    s32 alpha;
} Batta;

typedef char BattaAnimeCheck[(offsetof(Batta, animeFrame) == 0x1DC) ? 1 : -1];
typedef char BattaAlphaCheck[(offsetof(Batta, alpha) == 0x258) ? 1 : -1];

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E4980_jp.s")

/* GameCube aIBT_anime_proc; use original N64 increments. */
void aIBT_anime_proc(Batta* insect) {
    if (insect->type != 17) {
        insect->animeFrame += 0.6f;
        if (insect->animeFrame >= 2.0f) {
            insect->animeFrame -= 2.0f;
        }
    } else {
        insect->animeFrame += 1.0f;
        if (insect->animeFrame >= 2.0f) {
            insect->animeFrame -= 2.0f;
        }
    }
}

/* Native grasshopper jump speed and heading; slope correction is N64-specific. */
void func_808E4C04_jp(Batta* insect, Game_Play* play, s16 angle) {
    Actor* actor = &insect->actor;
    s_xyz groundAngle;

    if (insect->type == 14) {
        actor->speed = 7.5f;
        actor->velocity.y = 9.0f;
        actor->gravity = 0.6f;
    } else {
        actor->speed = 5.0f;
        actor->velocity.y = 3.0f;
        actor->gravity = 0.3f;
        mCoBG_GetBgY_AngleS_FromWpos(&groundAngle, actor->world.pos, 0.0f);
        if (groundAngle.x != 0) {
            actor->velocity.y += groundAngle.x / 10000.0f;
            actor->speed -= groundAngle.x / 10000.0f;
        }
    }
    if ((actor->colCheck.colResult.hitWall & 2) ||
        (actor->colCheck.colResult.unk1 & 2)) {
        actor->world.rot.y += 0x4000;
        actor->shape.rot.y = actor->world.rot.y;
        angle = actor->shape.rot.y;
    }
    actor->world.rot.y = angle;
    actor->shape.rot.y = actor->world.rot.y;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E4D50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E4F40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E541C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E5518_jp.s")

void func_808E5648_jp(Batta* insect, Game_Play* play) {
    insect->timer = 0;
    insect->animeFrame = 0.0f;
    insect->actor.speed = 0.0f;
    insect->unk_234 = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E5668_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E5774_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DE050/ovl__007DE050/func_808E57C0_jp.s")
