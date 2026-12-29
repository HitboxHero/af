#include "ef_room_sunshine_police.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Ef_Room_Sunshine_Police_actor_ct(Actor* thisx, Game_Play* game_play);
void Ef_Room_Sunshine_PoliceR_actor_move(Actor* thisx, Game_Play* game_play);
void Ef_Room_Sunshine_PoliceR_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_time.h"

f32 func_80966ED0_jp(s32 flag, s32 sec);
u8 func_80966F90_jp(void);
void func_809670A0_jp(Actor* actor, Game_Play* play);
void func_8096739C_jp(Actor* actor, Game_Play* play);

#include "m_kankyo.h"
#include "gfx.h"
extern Gfx D_60000C0[];
s32 func_809671D8_jp(Actor*, Game_Play*, s32);
void func_8096722C_jp(Actor*, Game_Play*);

#if 0
ActorProfile Room_Sunshine_Police_Profile = {
    /* */ ACTOR_ROOM_SUNSHINE_POLICE,
    /* */ ACTOR_PART_6,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_44,
    /* */ sizeof(Room_Sunshine_Police),
    /* */ Ef_Room_Sunshine_Police_actor_ct,
    /* */ (void*)none_proc1,
    /* */ Ef_Room_Sunshine_PoliceR_actor_move,
    /* */ Ef_Room_Sunshine_PoliceR_actor_draw,
    /* */ NULL,
};
#endif

// clang-format off
void Ef_Room_Sunshine_Police_actor_ct(Actor* actor, Game_Play* play) {
    Room_Sunshine_Police* sunshine = (Room_Sunshine_Police*)actor;
    sunshine->unk_174 = 0;
    if (actor->params == 0) {
        actor->update = func_809670A0_jp;
        actor->draw = func_8096739C_jp;
    } else {
        actor->world.pos.x -= 1.0f;
    }
    actor->world.pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f);
    actor->scale.x = 0.01f;
    actor->scale.y = 0.01f;
    actor->scale.z = 0.01f;
    switch (actor->params) {
        case 2:
            actor->update = func_809670A0_jp;
            actor->draw = func_8096739C_jp;
            actor->world.pos.x += 5.0f;
            actor->world.pos.y = 1.0f + mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f) - 40.0f;
            actor->world.pos.x -= 6.0f;
            break;
        case 3:
            actor->world.pos.x -= 5.0f;
            actor->world.pos.y = 1.0f + mCoBG_GetBgY_OnlyCenter_FromWpos(actor->world.pos, 0.0f) - 40.0f;
            actor->world.pos.x += 6.0f;
            break;
    }
}

f32 func_80966ED0_jp(s32 flag, s32 sec) {
    if (flag == 0) {
        return 0.01f * (1.5f * sin_s((s32)((u32)sec << 14) / 28800.0f));
    } else {
        return 0.01f * (1.5f * sin_s((s32)((u32)sec << 14) / 14400.0f));
    }
}

u8 func_80966F90_jp(void) {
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

void func_809670A0_jp(Actor* actor, Game_Play* play) {
    if (common_data.time.nowSec < 14400) {
        actor->scale.x = func_80966ED0_jp(1, common_data.time.nowSec);
    } else if (common_data.time.nowSec >= 43200 && common_data.time.nowSec < 72000) {
        actor->scale.x = func_80966ED0_jp(0, common_data.time.nowSec - 43200);
    } else {
        actor->scale.x = 0.0f;
    }
}

void Ef_Room_Sunshine_PoliceR_actor_move(Actor* actor, Game_Play* play) {
    if (common_data.time.nowSec >= 14400 && common_data.time.nowSec < 43200) {
        actor->scale.x = -func_80966ED0_jp(0, 43200 - common_data.time.nowSec);
    } else if (common_data.time.nowSec >= 72000) {
        actor->scale.x = -func_80966ED0_jp(1, 86400 - common_data.time.nowSec);
    } else {
        actor->scale.x = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Room_Sunshine_Police/ef_room_sunshine_police/func_809671D8_jp.s")

void func_8096722C_jp(Actor* actor, Game_Play* play) {

    OPEN_DISPS(play->state.gfxCtx);
    Matrix_translate(actor->world.pos.x, actor->world.pos.y, actor->world.pos.z, MTXMODE_NEW);
    Matrix_scale(actor->scale.x, actor->scale.y, actor->scale.z, MTXMODE_APPLY);
    gDPPipeSync(POLY_XLU_DISP++);
    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    {
        u8* color;
        s32 calc;
        if (common_data.time.nowSec >= 14400 && common_data.time.nowSec < 72000) {
            color = play->kankyo.baseLight.sunColorWindow;
        } else {
            color = play->kankyo.baseLight.moonColorWindow;
        }
        calc = func_80966F90_jp() * mKK_windowlight_alpha_get();
        gDPSetPrimColor(POLY_XLU_DISP++, 0, (u8)calc, color[0], color[1], color[2], 255);
    }
    CLOSE_DISPS(play->state.gfxCtx);
}


void func_8096739C_jp(Actor* actor, Game_Play* play) {
    GraphicsContext* graph;

    if (mKK_windowlight_alpha_get() < 0.0001f) {
        return;
    }

    if (func_809671D8_jp(actor, play, 0) == 0) {
        graph = play->state.gfxCtx;
        func_8096722C_jp(actor, play);
        gSPDisplayList(graph->polyXlu.p++, D_60000C0);
    }
}

void Ef_Room_Sunshine_PoliceR_actor_draw(Actor* actor,
                                         Game_Play* play) {
    GraphicsContext* graph;

    if (mKK_windowlight_alpha_get() < 0.0001f) {
        return;
    }

    if (func_809671D8_jp(actor, play, 1) == 0) {
        graph = play->state.gfxCtx;
        func_8096722C_jp(actor, play);
        gSPDisplayList(graph->polyXlu.p++, D_60000C0);
    }
}
// clang-format on
