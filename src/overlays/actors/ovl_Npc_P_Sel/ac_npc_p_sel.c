#include "ac_npc_p_sel.h"
#include "audio.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

// Original N64 linker symbols retain the corresponding GameCube source names.
#define aNPS_setup_sound_option func_809BDFA4_jp
#define aNPS_setup_voice_option func_809BE04C_jp

void aNPS_actor_ct(Actor* thisx, Game_Play* game_play);
void aNPS_actor_dt(Actor* thisx, Game_Play* game_play);
void aNPS_actor_init(Actor* thisx, Game_Play* game_play);
void aNPS_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_player_lib.h"

#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_flashrom.h"
extern s32 func_8009EA18_jp(MessageWindow*);
extern s32 func_8009E94C_jp(MessageWindow*);
extern s32 func_8009D4F0_jp(MessageWindow*);
extern DoorData D_809BE5C8_jp;
extern Npc_P_SelActionFunc D_809BE5DC_jp[], D_809BE5E4_jp[], D_809BE5F4_jp[];
extern u8 D_809BE5EC_jp[], D_809BE5F0_jp[], D_809BE5A4_jp[], D_809BE5A8_jp[];
extern s32 func_80095BC4_jp(s32, s32, s32, s32);
extern void func_8009EA04_jp(MessageWindow*), func_8009FCE0_jp(MessageWindow*);
void aNPS_actor_save(Actor* thisx, Game_Play* play);
void aNPS_actor_dt(Actor* thisx, Game_Play* play);
void aNPS_actor_init(Actor* thisx, Game_Play* play);
void func_809BE548_jp(Actor* thisx, Game_Play* play);
s32 func_809BDC54_jp(Game_Play* play);
void func_809BDE58_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BDE78_jp(Npc_P_Sel* npc, Game_Play* play, s32 idx);
void func_809BDEA8_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BDF08_jp(Actor* thisx, Game_Play* play);
void func_809BDF74_jp(Npc_P_Sel* npc, Game_Play* play, s32 idx);
s32 aNPS_setup_sound_option(void);
s32 aNPS_setup_voice_option(void);
void func_809BE104_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BE194_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BE1D0_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BE20C_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BE27C_jp(Npc_P_Sel* npc, Game_Play* play);
void func_809BE2EC_jp(Npc_P_Sel* npc, s32 idx);
void func_809BE30C_jp(Actor* thisx);
void func_809BE350_jp(Actor* thisx, Game_Play* play);
s32 func_809BE384_jp(Npc_P_Sel* npc, Game_Play* play);

#if 0
ActorProfile Npc_P_Sel_Profile = {
    /* */ ACTOR_NPC_P_SEL,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD018,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_P_Sel),
    /* */ aNPS_actor_ct,
    /* */ aNPS_actor_dt,
    /* */ aNPS_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNPS_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel/ac_npc_p_sel/aNPS_actor_ct.s")

void aNPS_actor_save(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(thisx, play);
}

void aNPS_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
}

void aNPS_actor_init(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(thisx, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel/ac_npc_p_sel/func_809BDB74_jp.s")

s32 func_809BDC54_jp(Game_Play* play) {
    s32 result = FALSE;
    if (func_80095BC4_jp(0, 0, 0, 0) == TRUE) {
        goto_other_scene(play, &D_809BE5C8_jp, 1);
        common_data.unk_1014B = 3;
        common_data.mapFlag = 0;
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_P_Sel/ac_npc_p_sel/func_809BDCC4_jp.s")

void func_809BDE58_jp(Npc_P_Sel* npc, Game_Play* play) {
    npc->requestPriority = 4;
    npc->requestAction = 8;
    npc->requestType = 0;
}

void func_809BDE78_jp(Npc_P_Sel* npc, Game_Play* play, s32 idx) {
    D_809BE5DC_jp[idx](npc, play);
}

void func_809BDEA8_jp(Npc_P_Sel* npc, Game_Play* play) {
    npc->unk_72A = 1;
    npc->thinkProc = func_809BDE78_jp;
    npc->unk_92C = 0x76;
    npc->timer = 220;
    npc->unk_950 = -1;
    common_data.clip.unk_040->unk_110((Actor*)npc, play, 6, 0);
}

void func_809BDF08_jp(Actor* thisx, Game_Play* play) {
    if (common_data.clip.unk_040->unk_110(thisx, play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(thisx, play, -1, 2);
    }
}

void func_809BDF74_jp(Npc_P_Sel* npc, Game_Play* play, s32 idx) {
    D_809BE5E4_jp[idx](npc, play);
}

s32 aNPS_setup_sound_option(void) {
    extern u8 D_809BE5EC_jp[];
    extern u8 D_809BE5A4_jp[];
    s32 order = mDemo_Get_OrderValue(4, 9);
    s32 result = FALSE;

    if (order) {
        s32 index = 0;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                index = 0;
                break;
            case 1:
                index = 1;
                break;
            case 2:
                index = 2;
                break;
        }
        common_data.save.unk_F430[0] = D_809BE5EC_jp[index];
        sAdo_SetOutMode(D_809BE5A4_jp[index]);
        mDemo_Set_OrderValue(4, 9, 0);
        result = TRUE;
    }
    return result;
}

s32 aNPS_setup_voice_option(void) {
    extern u8 D_809BE5F0_jp[];
    extern u8 D_809BE5A8_jp[];
    s32 order = mDemo_Get_OrderValue(4, 9);
    s32 result = FALSE;

    if (order) {
        s32 index = 0;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                index = 0;
                break;
            case 1:
                index = 1;
                break;
            case 2:
                index = 2;
                break;
        }
        common_data.save.unk_F430[1] = D_809BE5F0_jp[index];
        sAdo_SetVoiceMode(D_809BE5A8_jp[index]);
        func_8009FCE0_jp(mMsg_Get_base_window_p());
        mDemo_Set_OrderValue(4, 9, 0);
        result = TRUE;
    }
    return result;
}

void func_809BE104_jp(Npc_P_Sel* npc, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 action = -1;

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                action = 5;
                break;
            case 1:
                action = 1;
                npc->afterVoice = 3;
                break;
        }
        if (action != -1) {
            func_809BE2EC_jp(npc, action);
        }
    }
}

void func_809BE194_jp(Npc_P_Sel* npc, Game_Play* play) {
    if (aNPS_setup_sound_option() == TRUE) {
        func_809BE2EC_jp(npc, 2);
    }
}

void func_809BE1D0_jp(Npc_P_Sel* npc, Game_Play* play) {
    if (aNPS_setup_voice_option() == TRUE) {
        func_809BE2EC_jp(npc, npc->afterVoice);
    }
}

void func_809BE20C_jp(Npc_P_Sel* npc, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) func_809BE2EC_jp(npc, 4);
        else func_809BE2EC_jp(npc, 2);
    }
}

void func_809BE27C_jp(Npc_P_Sel* npc, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) func_809BE2EC_jp(npc, 5);
        else func_809BE2EC_jp(npc, 1);
    }
}

void func_809BE2EC_jp(Npc_P_Sel* npc, s32 idx) {
    npc->talkIndex = idx;
    npc->talkProc = D_809BE5F4_jp[idx];
}

void func_809BE30C_jp(Actor* thisx) {
    s32 msg;
    if (mFRm_CheckSaveData() == 0) msg = 0x9C7;
    else msg = 0x9CA;
    mDemo_Set_msg_num(msg);
    mDemo_Set_camera(1);
}

void func_809BE350_jp(Actor* thisx, Game_Play* play) {
    mDemo_Request(8, thisx, func_809BE30C_jp);
}

s32 func_809BE384_jp(Npc_P_Sel* npc, Game_Play* play) {
    mDemo_Set_ListenAble();
    func_809BE2EC_jp(npc, 0);
    npc->talkRequest = (ActorFunc)none_proc1;
    func_8009EA04_jp(mMsg_Get_base_window_p());
    return TRUE;
}

s32 func_809BE3D8_jp(Actor* actor, Game* game) {
    Npc_P_Sel* npc = (Npc_P_Sel*)actor;
    Game_Play* play = (Game_Play*)game;
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 result = FALSE;

    npc->talkProc(npc, play);

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        npc->timer = 75;
        npc->unk_950 = 40;
        bzero(&play->unk_220C, sizeof(play->unk_220C));
        func_809BDE58_jp(npc, play);
        npc->unk_944 = 1;
        result = TRUE;
    } else {
        s32 timer = npc->talkCounter;

        if (func_8009E94C_jp(window) == TRUE ||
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

void func_809BE548_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
