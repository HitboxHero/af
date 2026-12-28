#include "ac_npc_rtc.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNRTC_actor_ct(Actor* thisx, Game_Play* game_play);
void aNRTC_actor_dt(Actor* thisx, Game_Play* game_play);
void aNRTC_actor_init(Actor* thisx, Game_Play* game_play);
void aNRTC_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_player_lib.h"

#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_flashrom.h"
#include "sFRm_flashrom.h"
#include "audio.h"
extern s32 func_8009EA18_jp(MessageWindow*);
extern s32 func_8009E94C_jp(MessageWindow*);
extern DoorData D_80AAAD48_jp;
extern Npc_RtcActionFunc D_80AAAD6C_jp[], D_80AAAD74_jp[], D_80AAAD7C_jp[];
extern s32 func_8009D274_jp(MessageWindow*);
extern s32 func_8009D4F0_jp(MessageWindow*);
extern s32 func_8009D620_jp(MessageWindow*);
extern void func_8009E9C0_jp(MessageWindow*), func_8009E9E8_jp(MessageWindow*), func_8009E9F8_jp(MessageWindow*), func_8009EA04_jp(MessageWindow*);
void aNRTC_actor_save(Actor* thisx, Game_Play* play);
void aNRTC_actor_dt(Actor* thisx, Game_Play* play);
void aNRTC_actor_init(Actor* thisx, Game_Play* play);
void func_80AAACD0_jp(Actor* thisx, Game_Play* play);
void func_80AAA3FC_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA438_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA480_jp(Actor* thisx, Game_Play* play);
void func_80AAA68C_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA6AC_jp(Npc_Rtc* npc, Game_Play* play, s32 idx);
void func_80AAA6DC_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA744_jp(Actor* thisx, Game_Play* play);
void func_80AAA7B0_jp(Npc_Rtc* npc, Game_Play* play, s32 idx);
void func_80AAA7E0_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA864_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA8E0_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA94C_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAA9B4_jp(Npc_Rtc* npc, Game_Play* play);
void func_80AAAA64_jp(Npc_Rtc* npc, s32 idx);
void func_80AAAA84_jp(Actor* thisx);
void func_80AAAACC_jp(Actor* thisx, Game_Play* play);
s32 func_80AAAB00_jp(Npc_Rtc* npc, Game_Play* play);

#if 0
ActorProfile Npc_Rtc_Profile = {
    /* */ ACTOR_NPC_RTC,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD066,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Rtc),
    /* */ aNRTC_actor_ct,
    /* */ aNRTC_actor_dt,
    /* */ aNRTC_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNRTC_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rtc/ac_npc_rtc/aNRTC_actor_ct.s")

void aNRTC_actor_save(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(thisx, play);
}

void aNRTC_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
}

void aNRTC_actor_init(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(thisx, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rtc/ac_npc_rtc/func_80AAA31C_jp.s")

void func_80AAA3FC_jp(Npc_Rtc* npc, Game_Play* play) {
    if (npc->timer > 0) {
        npc->timer--;
    } else {
        npc->talkReady = TRUE;
        npc->talkRequest = func_80AAAACC_jp;
        npc->demoFlags = 0x100;
    }
}

void func_80AAA438_jp(Npc_Rtc* npc, Game_Play* play) {
    play->unk_1EE1 = 3;
    play->unk_1EE0 = 4;
    mPlib_request_main_invade_type1(play);
    Actor_info_save_actor(play);
    npc->thinkIndex = 3;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rtc/ac_npc_rtc/func_80AAA480_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rtc/ac_npc_rtc/func_80AAA4F8_jp.s")

void func_80AAA68C_jp(Npc_Rtc* npc, Game_Play* play) {
    npc->requestPriority = 4;
    npc->requestAction = 8;
    npc->requestType = 0;
}

void func_80AAA6AC_jp(Npc_Rtc* npc, Game_Play* play, s32 idx) {
    D_80AAAD6C_jp[idx](npc, play);
}

void func_80AAA6DC_jp(Npc_Rtc* npc, Game_Play* play) {
    npc->unk_72A = 1;
    npc->unk_92C = 0x76;
    npc->unk_958 = -1;
    npc->unk_954 = 0;
    npc->timer = 90;
    npc->thinkProc = func_80AAA6AC_jp;
    npc->thinkIndex = 0;
    common_data.clip.unk_040->unk_110((Actor*)npc, play, 6, 0);
}

void func_80AAA744_jp(Actor* thisx, Game_Play* play) {
    if (common_data.clip.unk_040->unk_110(thisx, play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(thisx, play, -1, 2);
    }
}

void func_80AAA7B0_jp(Npc_Rtc* npc, Game_Play* play, s32 idx) {
    D_80AAAD74_jp[idx](npc, play);
}

void func_80AAA7E0_jp(Npc_Rtc* npc, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_80AAAA64_jp(npc, 2);
                break;
            case 1:
                npc->thinkIndex = 1;
                func_80AAAA64_jp(npc, 5);
                break;
        }
    }
}

void func_80AAA864_jp(Npc_Rtc* npc, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) == TRUE && func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_80AAAA64_jp(npc, 3);
        func_8009D4F0_jp(mMsg_Get_base_window_p());
    }
}

void func_80AAA8E0_jp(Npc_Rtc* npc, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_80AAAA64_jp(npc, 4);
        mSM_open_submenu(&play->submenu, 3, 1, 0);
        func_8009D620_jp(mMsg_Get_base_window_p());
    }
}

void func_80AAA94C_jp(Npc_Rtc* npc, Game_Play* play) {
    if (play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == TRUE) {
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        npc->thinkIndex = 2;
        func_80AAAA64_jp(npc, 5);
    }
}

void func_80AAA9B4_jp(Npc_Rtc* npc, Game_Play* play) {
    switch (mDemo_Get_OrderValue(4, 9)) {
        case 1:
            mDemo_Set_OrderValue(4, 9, 2);
            func_8009E9E8_jp(mMsg_Get_base_window_p());
            break;
        case 2:
            sFRm_EraseAll();
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_80AAAA64_jp(npc, 5);
            mDemo_Set_OrderValue(4, 9, 0);
            npc->thinkIndex = 1;
            break;
    }
}

void func_80AAAA64_jp(Npc_Rtc* npc, s32 idx) {
    npc->talkIndex = idx;
    npc->talkProc = D_80AAAD7C_jp[idx];
}

void func_80AAAA84_jp(Actor* thisx) {
    mDemo_Set_msg_num(common_data.saveValidationFailed == FALSE ? 0x9CC : 0x9D1);
    mDemo_Set_camera(1);
}

void func_80AAAACC_jp(Actor* thisx, Game_Play* play) {
    mDemo_Request(8, thisx, func_80AAAA84_jp);
}

s32 func_80AAAB00_jp(Npc_Rtc* npc, Game_Play* play) {
    mDemo_Set_ListenAble();
    if (common_data.saveValidationFailed == 0) {
        func_80AAAA64_jp(npc, 1);
    } else {
        func_80AAAA64_jp(npc, 0);
    }
    npc->talkRequest = (ActorFunc)none_proc1;
    func_8009EA04_jp(mMsg_Get_base_window_p());
    return TRUE;
}

/* GameCube aNRTC_talk_end_chk; native half-rate timer. */
#define aNRTC_talk_end_chk func_80AAAB78_jp
s32 aNRTC_talk_end_chk(Actor* actor, Game* game) {
    Npc_Rtc* npc = (Npc_Rtc*)actor;
    Game_Play* play = (Game_Play*)game;
    s32 result = FALSE;
    MessageWindow* window = mMsg_Get_base_window_p();

    npc->talkProc(npc, play);

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_80AAA68C_jp(npc, play);
        npc->talkReady = 0;
        result = TRUE;
        npc->unk_958 = 50;
        npc->unk_954 = 75;
        bzero(&play->unk_220C, sizeof(play->unk_220C));
    } else {
        s32 timer = npc->talkCounter;

        if (func_8009E94C_jp(mMsg_Get_base_window_p()) == TRUE ||
            mChoice_check_main_normal(
                mChoice_Get_base_window_p()) == TRUE) {
            timer++;
            if (timer > 300) {
                timer = 300;
            }
        } else {
            timer = 0;
        }

        if (mDemo_Get_OrderValue(4, 0) == 0) {
            if (timer >= 300) {
                if (npc->animationIndex != 0x76) {
                    mDemo_Set_OrderValue(4, 0, 0xFF);
                }
            } else if (npc->animationIndex == 0x76) {
                mDemo_Set_OrderValue(4, 0, 0xFD);
            }
        }

        npc->talkCounter = timer;
    }

    return result;
}

void func_80AAACD0_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
