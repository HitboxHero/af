#include "6C97F0.h"
#include "ac_npc_restart.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNRST_actor_ct(Actor* thisx, Game_Play* game_play);
void aNRST_actor_dt(Actor* thisx, Game_Play* game_play);
void aNRST_actor_init(Actor* thisx, Game_Play* game_play);
void aNRST_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_player_lib.h"

#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_house.h"
#include "m_bgm.h"
#include "m_npc.h"
extern s16 D_80AACA28_jp[], D_80AACA30_jp[];
extern u8 D_80AACA38_jp[];
extern Npc_RestartActionFunc D_80AACA3C_jp[], D_80AACA4C_jp[], D_80AACA54_jp[], D_80AACA5C_jp[];
extern s32 D_80AACA6C_jp[];
extern s32 func_800965F4_jp(s32, s32, s32);
extern void func_8009E9F8_jp(MessageWindow*);
void aNRST_actor_save(Actor* thisx, Game_Play* play);
void aNRST_actor_dt(Actor* thisx, Game_Play* play);
void aNRST_actor_init(Actor* thisx, Game_Play* play);
void func_80AAC42C_jp(Actor* thisx, Game_Play* play);
void func_80AAC9A8_jp(Actor* thisx, Game_Play* play);
void func_80AAC458_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC470_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC4B8_jp(Actor* thisx, Game_Play* play);
void func_80AAC574_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC5B8_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC5D4_jp(Npc_Restart* npc, Game_Play* play, s32 idx);
void func_80AAC604_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC648_jp(Actor* thisx, Game_Play* play);
void func_80AAC6B4_jp(Npc_Restart* npc, Game_Play* play, s32 idx);
void func_80AAC6E4_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC7EC_jp(Npc_Restart* npc, Game_Play* play);
void func_80AAC860_jp(Npc_Restart* npc, s32 idx);
void func_80AAC880_jp(Actor* thisx);
void func_80AAC8BC_jp(Actor* thisx, Game_Play* play);
s32 func_80AAC8F0_jp(Npc_Restart* npc, Game_Play* play);
s32 func_80AAC938_jp(Actor* actor, Game* game);

#if 0
ActorProfile Npc_Restart_Profile = {
    /* */ ACTOR_NPC_RESTART,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD06A,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Restart),
    /* */ aNRST_actor_ct,
    /* */ aNRST_actor_dt,
    /* */ aNRST_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNRST_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Restart/ac_npc_restart/aNRST_actor_ct.s")

void aNRST_actor_save(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(thisx, play);
}

void aNRST_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
}

void aNRST_actor_init(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(thisx, play);
}

void func_80AAC42C_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_D0(thisx, play);
}

void func_80AAC458_jp(Npc_Restart* npc, Game_Play* play) {
    npc->talkRequest = func_80AAC8BC_jp;
}

void func_80AAC470_jp(Npc_Restart* npc, Game_Play* play) {
    play->unk_1EE1 = 3;
    play->unk_1EE0 = 4;
    mPlib_request_main_invade_type1(play);
    Actor_info_save_actor(play);
    npc->thinkIndex = 3;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Restart/ac_npc_restart/func_80AAC4B8_jp.s")

void func_80AAC574_jp(Npc_Restart* npc, Game_Play* play) {
    if (npc->actionStep == 0xFF) {
        D_80AACA3C_jp[npc->thinkIndex](npc, play);
    }
}

void func_80AAC5B8_jp(Npc_Restart* npc, Game_Play* play) {
    npc->requestPriority = 4;
    npc->requestAction = 0;
    npc->requestType = 0;
}

void func_80AAC5D4_jp(Npc_Restart* npc, Game_Play* play, s32 idx) {
    D_80AACA4C_jp[idx](npc, play);
}

void func_80AAC604_jp(Npc_Restart* npc, Game_Play* play) {
    npc->thinkProc = func_80AAC5D4_jp;
    npc->thinkIndex = 0;
    common_data.clip.unk_040->unk_110((Actor*)npc, play, 6, 0);
}

void func_80AAC648_jp(Actor* thisx, Game_Play* play) {
    if (common_data.clip.unk_040->unk_110(thisx, play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(thisx, play, -1, 2);
    }
}

void func_80AAC6B4_jp(Npc_Restart* npc, Game_Play* play, s32 idx) {
    D_80AACA54_jp[idx](npc, play);
}

void func_80AAC6E4_jp(Npc_Restart* npc, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 1: npc->thinkIndex = 2; break;
            case 0: npc->thinkIndex = 1; break;
        }
        func_80AAC860_jp(npc, 1);
        Actor_info_save_actor(play);
    }
}

extern void func_8009E9E8_jp(MessageWindow*);

void func_80AAC76C_jp(Npc_Restart* npc, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0) {
        func_800A65C4_jp();

        if (npc->thinkIndex == 1) {
            common_data.save.unk_0F88A[8] = 0;
        }

        mDemo_Set_OrderValue(4, 9, 0);
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        func_80AAC860_jp(npc, 2);
    }
}

void func_80AAC7EC_jp(Npc_Restart* npc, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 door = FALSE;

    if (npc->thinkIndex == 2) {
        door = TRUE;
    } else {
        door = FALSE;
    }

    if (func_800965F4_jp(1, 1, door) == TRUE) {
        func_80AAC860_jp(npc, 3);
        func_8009E9F8_jp(window);
    }
}

void func_80AAC860_jp(Npc_Restart* npc, s32 idx) {
    npc->talkIndex = idx;
    npc->talkProc = D_80AACA5C_jp[idx];
}

void func_80AAC880_jp(Actor* thisx) {
    mDemo_Set_msg_num(D_80AACA6C_jp[mNpc_GetNpcLooks(thisx)]);
    mDemo_Set_camera(1);
}

void func_80AAC8BC_jp(Actor* thisx, Game_Play* play) {
    mDemo_Request(8, thisx, func_80AAC880_jp);
}

s32 func_80AAC8F0_jp(Npc_Restart* npc, Game_Play* play) {
    mDemo_Set_ListenAble();
    func_80AAC860_jp(npc, 0);
    npc->talkRequest = (ActorFunc)none_proc1;
    return TRUE;
}

s32 func_80AAC938_jp(Actor* actor, Game* game) {
    Npc_Restart* npc = (Npc_Restart*)actor;
    Game_Play* play = (Game_Play*)game;
    s32 result = 0;
    npc->talkProc(npc, play);
    if (!mDemo_Check(8, &npc->actor)) {
        func_80AAC5B8_jp(npc, play);
        npc->talkFinished = 1;
        result = 1;
    }
    return result;
}

void func_80AAC9A8_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
