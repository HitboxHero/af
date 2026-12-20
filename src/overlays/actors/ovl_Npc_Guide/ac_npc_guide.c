#include "ac_npc_guide.h"
#include "m_lib.h"
#include "m_scene.h"
#include "m_bgm.h"
#include "m_kankyo.h"
#include "m_time.h"
#include "m_land.h"
#include "6BA500.h"
#include "m_demo.h"
#include "m_common_data.h"
#include "m_choice_main.h"
#include "m_msg_main.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_800B7700_jp(void);
void func_800C1F5C_jp(s32 value);
void func_800A5BC4_jp(void);
void func_8007D59C_jp(void);
void func_8007D784_jp(void);
void func_809AF868_jp(Npc_Guide* guide);

void func_809AF8E8_jp(Npc_Guide* guide, f32 x, f32 z);

s32 func_8009D274_jp(MessageWindow* window);
s32 func_8009D4F0_jp(MessageWindow* window);
s32 func_8009D620_jp(MessageWindow* window);
void func_8009E9C0_jp(MessageWindow* window);
void func_8009E9E8_jp(MessageWindow* window);
void func_8009E9F8_jp(MessageWindow* window);
void func_809AF1B0_jp(Npc_Guide* guide, s32 action);
void func_809AF654_jp(Npc_Guide* guide);
void func_809AF680_jp(Npc_Guide* guide);
void func_809AF72C_jp(Npc_Guide* guide, s32 action);
void func_809B0B94_jp(Npc_Guide* guide, Game_Play* play, s32 action);

extern s32 D_809B0E54_jp[];
extern s32 D_809B0E60_jp[];
extern Npc_GuideActionFunc D_809B0E74_jp[];
extern Npc_GuideActionFunc D_809B0EFC_jp[];

void aNGD_actor_ct(Actor* thisx, Game_Play* game_play);
void aNGD_actor_dt(Actor* thisx, Game_Play* game_play);
void aNGD_actor_init(Actor* thisx, Game_Play* game_play);
void aNGD_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Guide_Profile = {
    /* */ ACTOR_NPC_GUIDE,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD004,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Guide),
    /* */ aNGD_actor_ct,
    /* */ aNGD_actor_dt,
    /* */ aNGD_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNGD_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/aNGD_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/aNGD_actor_save.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/aNGD_actor_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/aNGD_actor_init.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF1B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF23C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF5E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF628_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF680_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF6A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF72C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF784_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF7CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF868_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF8E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF94C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF97C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF9E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AFA24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AFA58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AFAF0_jp.s")

void func_809AFB80_jp(Npc_Guide* guide, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        func_809B0B94_jp(guide, play, guide->nextAction);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809AFBE8_jp(Npc_Guide* guide, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B0B94_jp(guide, play, guide->action + 1);
    }
}

void func_809AFC34_jp(Npc_Guide* guide, Game_Play* play) {
    if (play->submenu.unk_DC == FALSE) {
        func_809B0B94_jp(guide, play, 7);
    }
}

void func_809AFC60_jp(Npc_Guide* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        s32 index = -1;

        switch (guide->nextAction) {
            case 6:
                index = 0;
                break;
            case 12:
                index = 1;
                break;
            case 17:
                index = 2;
                break;
        }

        if (index >= 0) {
            func_8009E9F8_jp(window);
            func_8009DBA4_jp(window, D_809B0E54_jp[index]);
            func_8009E9C0_jp(window);
            func_809B0B94_jp(guide, play, D_809B0E60_jp[index]);
        }
    }
}

void func_809AFD38_jp(Npc_Guide* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                switch (guide->nextAction) {
                    case 6:
                        func_809B0B94_jp(guide, play, 9);
                        break;
                    case 17:
                        func_809B0B94_jp(guide, play, 18);
                        break;
                }
                break;
            case 1:
                switch (guide->nextAction) {
                    case 6:
                        guide->nextAction = 5;
                        break;
                    case 17:
                        guide->nextAction = 16;
                        break;
                }
                func_809B0B94_jp(guide, play, 4);
                break;
        }
    }
}

void func_809AFE28_jp(Npc_Guide* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B0B94_jp(guide, play, 10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AFE70_jp.s")

void func_809AFF04_jp(Npc_Guide* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
            case 1:
                func_809B0B94_jp(guide, play, 14);
                break;
            case 2: // Reopen player name entry
                guide->nextAction = 11;
                func_809B0B94_jp(guide, play, 4);
                break;
        }
    }
}

void func_809AFF9C_jp(Npc_Guide* guide, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order != 0 && func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                switch (order) {
                    case 1:
                        common_data.privateInfo->gender = mPr_SEX_MALE;
                        break;
                    case 2:
                        common_data.privateInfo->gender = mPr_SEX_FEMALE;
                        break;
                }
                guide->nextAction = 16;
                func_809B0B94_jp(guide, play, 4);
                break;
            case 1:
                switch (order) {
                    case 1:
                        common_data.privateInfo->gender = mPr_SEX_FEMALE;
                        break;
                    case 2:
                        common_data.privateInfo->gender = mPr_SEX_MALE;
                        break;
                }
                func_809B0B94_jp(guide, play, 15);
                break;
        }
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B00B4_jp(Npc_Guide* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(window)) {
        func_8009DBA4_jp(window, 0x2AD8);
        func_8009E9C0_jp(window);
        guide->nextAction = 16;
        func_809B0B94_jp(guide, play, 4);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B013C_jp(Npc_Guide* guide, Game_Play* play) {
    if (mDemo_Check(8, &guide->actor) == FALSE) {
        guide->unk_968 = 0;
        func_809B0B94_jp(guide, play, 19);
    }
}

void func_809B0188_jp(Npc_Guide* guide, Game_Play* play) {
    if (guide->unk_188 == TRUE) {
        func_809B0B94_jp(guide, play, guide->nextAction);
    }
}

void func_809B01B8_jp(Npc_Guide* guide, Game_Play* play) {
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 300.0f;
    func_809B0B94_jp(guide, play, 21);
}

void func_809B01F0_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF8E8_jp(guide, 140.0f, 290.0f);
    if (guide->actor.world.pos.x > 140.0f) {
        func_809B0B94_jp(guide, play, 22);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0248_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B02D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0324_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0350_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0400_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0480_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B050C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0558_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B058C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0624_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0674_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B06AC_jp.s")

void func_809B06EC_jp(Npc_Guide* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009E9E8_jp(window);
    func_8009D4F0_jp(window);
    guide->nextAction = 6;
}

void func_809B0730_jp(Npc_Guide* guide, Game_Play* play) {
    Submenu* submenu = &play->submenu;

    switch (guide->nextAction) {
        case 6: // Clock setup
            mSM_open_submenu(submenu, SUBMENU_PROGRAM_3, 1, 0);
            break;
        case 12: // Player name entry
            mSM_open_submenu(submenu, SUBMENU_PROGRAM_LEDIT, 0, 0);
            break;
        case 17: // Town name entry
            mSM_open_submenu(submenu, SUBMENU_PROGRAM_LEDIT, 1, 0);
            break;
    }
}

void func_809B07C8_jp(Npc_Guide* guide, Game_Play* play) {
    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809B07F8_jp(Npc_Guide* guide, Game_Play* play) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809B0828_jp(Npc_Guide* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009E9E8_jp(window);
    func_8009D4F0_jp(window);
    guide->nextAction = 12;
}

void func_809B086C_jp(Npc_Guide* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009E9E8_jp(window);
    func_8009D4F0_jp(window);
    guide->nextAction = 17;
}

void func_809B08B0_jp(Npc_Guide* guide, Game_Play* play) {
    guide->nextAction = 20;
}

void func_809B08C4_jp(Npc_Guide* guide, Game_Play* play) {
    guide->morphCounter = 0.0f;
}

void func_809B08DC_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF654_jp(guide);
}

void func_809B0900_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF680_jp(guide);
    guide->actor.world.pos.x = 140.0f;
    guide->actor.world.pos.z = 130.0f;
    guide->nextAction = 24;
}

void func_809B0948_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF72C_jp(guide, 1);
    guide->nextAction = 27;
}

void func_809B097C_jp(Npc_Guide* guide, Game_Play* play) {
    guide->nextAction = 28;
}

void func_809B0990_jp(Npc_Guide* guide, Game_Play* play) {
    guide->cameraEyesFlag = TRUE;
    func_809AF654_jp(guide);
    guide->morphCounter = 0.0f;
}

void func_809B09C8_jp(Npc_Guide* guide, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809B09F8_jp(Npc_Guide* guide, Game_Play* play) {
    guide->morphCounter = 0.0f;
    guide->nextAction = 32;
}

void func_809B0A14_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF72C_jp(guide, 2);
    guide->rightHandItem = NULL;
}

void func_809B0A44_jp(Npc_Guide* guide, Game_Play* play) {
    goto_next_scene(play, 0, 1);
    play->unk_1EE1 = 3;
    common_data.unk_1014B = 4;
    common_data.save.allGrowRenewTime = mTM_rtcTime_clear_code;
    if (common_data.privateInfo != NULL) {
        mLd_CopyLandName(common_data.privateInfo->playerId.landName, common_data.save.landInfo.name);
    }
    lbRTC_TimeCopy(&common_data.save.lastGrowTime, &common_data.time.rtcTime);
    mTM_set_renew_time(&common_data.save.renewTime, &common_data.time.rtcTime);
    mTM_set_season();
    func_800968C0_jp();
    func_800B7700_jp();
    func_800C1F5C_jp(0);
    func_800A5BC4_jp();
    mPr_SetNowPrivateCloth();
    func_8007D59C_jp();
    func_8007D784_jp();
    mEnv_DecideWeather_FirstGameStart();
    mNpc_SetParentNameAllAnimal();
    func_809AF868_jp(guide);
    common_data.unk_104AD = TRUE;
    mBGMPsComp_make_ps_wipe(0x128A);
}

void func_809B0B64_jp(Npc_Guide* guide, Game_Play* play, s32 action) {
    D_809B0E74_jp[action](guide, play);
}

void func_809B0B94_jp(Npc_Guide* guide, Game_Play* play, s32 action) {
    guide->action = action;
    guide->actionFunc = D_809B0EFC_jp[action];
    func_809AF1B0_jp(guide, action);
    func_809B0B64_jp(guide, play, action);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0BE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809B0C80_jp.s")
