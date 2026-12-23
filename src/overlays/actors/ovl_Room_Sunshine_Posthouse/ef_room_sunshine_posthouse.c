#include "ef_room_sunshine_posthouse.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Ef_Room_Sunshine_Posthouse_actor_ct(Actor* thisx, Game_Play* game_play);
void Ef_Room_Sunshine_PosthouseR_actor_move(Actor* thisx, Game_Play* game_play);
void Ef_Room_Sunshine_PosthouseR_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_time.h"
extern Gfx tol_hata_e_model[];

f32 func_809666C8_jp(s32 flag, s32 sec);
u8 func_80966788_jp(void);
void func_80966898_jp(Actor* actor, Game_Play* play);
void func_809669D0_jp(Actor* actor, Game_Play* play);
void func_80966B40_jp(Actor* actor, Game_Play* play);

#if 0
ActorProfile Room_Sunshine_Posthouse_Profile = {
    /* */ ACTOR_ROOM_SUNSHINE_POSTHOUSE,
    /* */ ACTOR_PART_6,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_43,
    /* */ sizeof(Room_Sunshine_Posthouse),
    /* */ Ef_Room_Sunshine_Posthouse_actor_ct,
    /* */ (void*)none_proc1,
    /* */ Ef_Room_Sunshine_PosthouseR_actor_move,
    /* */ Ef_Room_Sunshine_PosthouseR_actor_draw,
    /* */ NULL,
};
#endif

// clang-format off
void Ef_Room_Sunshine_Posthouse_actor_ct(Actor* actor, Game_Play* play) {
    Room_Sunshine_Posthouse* sunshine = (Room_Sunshine_Posthouse*)actor;
    sunshine->unk_174 = 0;
    if (actor->params == 0) {
        actor->update = func_80966898_jp;
        actor->draw = func_80966B40_jp;
    } else {
        actor->world.pos.x -= 1.0f;
    }
    actor->world.pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f);
    actor->scale.x = 0.05f;
    actor->scale.y = 0.05f;
    actor->scale.z = 0.05f;
    switch (actor->params) {
        case 2:
            actor->update = func_80966898_jp;
            actor->draw = func_80966B40_jp;
            actor->world.pos.x += 5.0f;
            actor->world.pos.y = 1.0f + mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f);
            actor->world.pos.x -= 6.0f;
            break;
        case 3:
            actor->world.pos.x -= 5.0f;
            actor->world.pos.y = 1.0f + mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f);
            actor->world.pos.x += 6.0f;
            break;
    }
}

f32 func_809666C8_jp(s32 flag, s32 sec) {
    if (flag == 0) {
        return 0.05f * (1.5f * sin_s((s32)((u32)sec << 14) / 28800.0f));
    } else {
        return 0.05f * (1.5f * sin_s((s32)((u32)sec << 14) / 14400.0f));
    }
}

u8 func_80966788_jp(void) {
    f32 ret;
    s32 sec;
    if (common_data.time.nowSec < 14400) {
        ret = 120.0f * ((14400 - common_data.time.nowSec) / 14400.0f);
    } else if (common_data.time.nowSec < 72000) {
        sec = (common_data.time.nowSec - 43200) >= 0 ? (common_data.time.nowSec - 43200) : -(common_data.time.nowSec - 43200);
        ret = 255.0f * ((28800 - sec) / 28800.0f);
    } else {
        ret = 120.0f * ((14400 - (86400 - common_data.time.nowSec)) / 14400.0f);
    }
    if (common_data.weather == SUMMER || common_data.weather == FALL) {
        ret *= 0.6f;
    }
    return (s32)ret;
}

void func_80966898_jp(Actor* actor, Game_Play* play) {
    if (common_data.time.nowSec < 14400) {
        actor->scale.x = func_809666C8_jp(1, common_data.time.nowSec);
    } else if (common_data.time.nowSec >= 43200 && common_data.time.nowSec < 72000) {
        actor->scale.x = func_809666C8_jp(0, common_data.time.nowSec - 43200);
    } else {
        actor->scale.x = 0.0f;
    }
}

void Ef_Room_Sunshine_PosthouseR_actor_move(Actor* actor, Game_Play* play) {
    if (common_data.time.nowSec >= 14400 && common_data.time.nowSec < 43200) {
        actor->scale.x = -func_809666C8_jp(0, 43200 - common_data.time.nowSec);
    } else if (common_data.time.nowSec >= 72000) {
        actor->scale.x = -func_809666C8_jp(1, 86400 - common_data.time.nowSec);
    } else {
        actor->scale.x = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Room_Sunshine_Posthouse/ef_room_sunshine_posthouse/func_809669D0_jp.s")

void func_80966B40_jp(Actor* actor, Game_Play* play) {
    GraphicsContext* graph;
    if (!(mKK_windowlight_alpha_get() < 0.0001f)) {
        graph = play->state.gfxCtx;
        func_809669D0_jp(actor, play);
        gSPDisplayList(graph->polyXlu.p++, tol_hata_e_model);
    }
}

void Ef_Room_Sunshine_PosthouseR_actor_draw(Actor* actor, Game_Play* play) {
    GraphicsContext* graph;
    if (!(mKK_windowlight_alpha_get() < 0.0001f)) {
        graph = play->state.gfxCtx;
        func_809669D0_jp(actor, play);
        gSPDisplayList(graph->polyXlu.p++, tol_hata_e_model);
    }
}
// clang-format on
