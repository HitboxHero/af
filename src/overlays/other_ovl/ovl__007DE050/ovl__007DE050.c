#include "global.h"
#include "m_field_info.h"
#include "m_common_data.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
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
    s32 collisionMode;
    u16 item;
    u8 unk_21E[6];
    s32 timer;
    s32 unk_228;
    u8 unk_22C[8];
    s32 unk_234;
    u8 unk_238[0x20];
    s32 alpha;
} Batta;

typedef char BattaAnimeCheck[(offsetof(Batta, animeFrame) == 0x1DC) ? 1 : -1];
typedef char BattaAlphaCheck[(offsetof(Batta, alpha) == 0x258) ? 1 : -1];

extern void func_808E57C0_jp(Actor*, Game_Play*);
extern s32 func_80072C60_jp(xyz_t);
extern void func_808E5774_jp(Batta*, s32, Game_Play*);

/* GameCube aIBT_actor_init; retain the original N64 item IDs and habitat checks. */
void func_808E4980_jp(Actor* actor, Game_Play* play) {
    Batta* insect = (Batta*)actor;
    u16* fg;
    Player* player;

    actor->gravity = 0.2f;
    actor->update = func_808E57C0_jp;
    insect->collisionMode = 2;
    actor->terminalVelocity = -20.0f;

    switch (insect->type) {
        case 13: insect->item = 0x2D0D; break;
        case 14: insect->item = 0x2D0E; break;
        case 15: insect->item = 0x2D0F; break;
        case 16: insect->item = 0x2D10; break;
        case 17: insect->item = 0x2D11; break;
        case 18: insect->item = 0x2D12; break;
    }

    if (actor->params == 0) {
        fg = mFI_GetUnitFG(actor->world.pos);
        if (func_80072C60_jp(actor->world.pos) == 1 ||
            common_data.weather == 1 || fg == NULL ||
            *fg == 0xFFFF || ((*fg & 0xF000) >> 12) == 5 ||
            ((*fg & 0xF000) >> 12) == 1 || ((*fg & 0xF000) >> 12) == 2 ||
            (*fg >= 0x11 && *fg < 0x2A)) {
            actor->params = 2;
        } else {
            actor->world.pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f);
            func_808E5774_jp(insect, 1, play);
        }
    } else {
        player = get_player_actor_withoutCheck(play);
        if (player != NULL) {
            actor->world.pos.y = player->actor.world.pos.y + 40.0f;
        }
        func_808E5774_jp(insect, 0, play);
    }
}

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
