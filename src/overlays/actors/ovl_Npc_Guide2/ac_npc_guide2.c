#include "ac_npc_guide2.h"
#include "m_lib.h"
#include "m_demo.h"
#include "m_scene.h"
#include "m_bgm.h"
#include "m_kankyo.h"
#include "m_common_data.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_8007D59C_jp(void);
void func_8007D784_jp(void);

s32 func_8009D4F0_jp(MessageWindow* window);
s32 func_8009D620_jp(MessageWindow* window);
void func_8009E9E8_jp(MessageWindow* window);

void func_809B1C58_jp(Npc_Guide2* guide, f32 x, f32 z);

s32 func_8009D274_jp(MessageWindow* window);
void func_8009E9C0_jp(MessageWindow* window);
void func_8009E9F8_jp(MessageWindow* window);
void func_809B13D8_jp(Npc_Guide2* guide, s32 action);
void func_809B1834_jp(Npc_Guide2* guide);
void func_809B1860_jp(Npc_Guide2* guide);
void func_809B190C_jp(Npc_Guide2* guide, s32 action);
void func_809B1BD8_jp(Npc_Guide2* guide);
void func_809B2BE8_jp(Npc_Guide2* guide, Game_Play* play, s32 action);

extern s32 D_809B2E7C_jp[];
extern s32 D_809B2E84_jp[];
extern s32 D_809B2E8C_jp[];
extern Npc_Guide2ActionFunc D_809B2E9C_jp[];
extern Npc_Guide2ActionFunc D_809B2F10_jp[];

void aNG2_actor_ct(Actor* thisx, Game_Play* game_play);
void aNG2_actor_dt(Actor* thisx, Game_Play* game_play);
void aNG2_actor_init(Actor* thisx, Game_Play* game_play);
void aNG2_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Guide2_Profile = {
    /* */ ACTOR_NPC_GUIDE2,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD005,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Guide2),
    /* */ aNG2_actor_ct,
    /* */ aNG2_actor_dt,
    /* */ aNG2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNG2_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/aNG2_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/aNG2_actor_save.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/aNG2_actor_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/aNG2_actor_init.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B13D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B141C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B17C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1808_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1834_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1860_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1880_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B190C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1964_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B19AC_jp.s")

s32 func_809B1A88_jp(void) {
    s32 ok = TRUE;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++) {
        PrivateInfo* priv = &common_data.save.saveFilePrivateInfo[i];

        if (i != common_data.playerNumber &&
            mem_cmp((u8*)common_data.privateInfo->playerId.playerName, (u8*)priv->playerId.playerName, PLAYER_NAME_LEN) == TRUE) {
            ok = FALSE;
            break;
        }
    }

    return ok;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1B3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1BD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1C58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1CBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1CEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1D54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1D94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1DEC_jp.s")

void func_809B1E84_jp(Npc_Guide2* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B2BE8_jp(guide, play, 4);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B1ECC_jp.s")

void func_809B1F3C_jp(Npc_Guide2* guide, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        func_809B2BE8_jp(guide, play, guide->nextAction);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B1FA4_jp(Npc_Guide2* guide, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B2BE8_jp(guide, play, 7);
    }
}

void func_809B1FEC_jp(Npc_Guide2* guide, Game_Play* play) {
    if (play->submenu.unk_DC == FALSE) {
        func_809B2BE8_jp(guide, play, 8);
    }
}

void func_809B2018_jp(Npc_Guide2* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        s32 index = 0;

        func_8009E9F8_jp(window);
        if (func_809B1A88_jp() == FALSE) {
            index = 1;
        }
        func_8009DBA4_jp(window, D_809B2E7C_jp[index]);
        func_8009E9C0_jp(window);
        func_809B2BE8_jp(guide, play, D_809B2E84_jp[index]);
    }
}

void func_809B20BC_jp(Npc_Guide2* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
            case 1:
                func_809B2BE8_jp(guide, play, 11);
                break;
            case 2: // Reopen player name entry
                guide->nextAction = 6;
                func_809B2BE8_jp(guide, play, 5);
                break;
        }
    }
}

void func_809B2154_jp(Npc_Guide2* guide, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order != 0) {
        MessageWindow* window = mMsg_Get_base_window_p();

        if (func_8009E908_jp(window) == TRUE) {
            s32 index = -1;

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
                    index = 0;
                    func_8009DBA4_jp(window, 0x2AD9);
                    func_8009E9C0_jp(window);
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
                    index = 1;
                    break;
            }
            if (index != -1) {
                func_809B2BE8_jp(guide, play, D_809B2E8C_jp[index]);
                mDemo_Set_OrderValue(4, 9, 0);
            }
        }
    }
}

void func_809B2294_jp(Npc_Guide2* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(window)) {
        func_809B2BE8_jp(guide, play, 13);
        func_8009DBA4_jp(window, 0x2AD9);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B230C_jp(Npc_Guide2* guide, Game_Play* play) {
    if (mDemo_Check(8, &guide->actor) == FALSE) {
        guide->unk_968 = 0;
        func_809B2BE8_jp(guide, play, 14);
    }
}

void func_809B2358_jp(Npc_Guide2* guide, Game_Play* play) {
    if (guide->unk_188 == TRUE) {
        func_809B2BE8_jp(guide, play, guide->nextAction);
    }
}

void func_809B2388_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 300.0f;
    func_809B2BE8_jp(guide, play, 16);
}

void func_809B23C0_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B1C58_jp(guide, 140.0f, 290.0f);
    if (guide->actor.world.pos.x > 140.0f) {
        func_809B2BE8_jp(guide, play, 17);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2418_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B24A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B24F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B25D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2650_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B26DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2728_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B275C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B27F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2844_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B287C_jp.s")

void func_809B28BC_jp(Npc_Guide2* guide, Game_Play* play) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809B28EC_jp(Npc_Guide2* guide, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    func_8009E9E8_jp(window);
    func_8009D4F0_jp(window);
}

void func_809B2928_jp(Npc_Guide2* guide, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_LEDIT, 0, 0);
}

void func_809B2960_jp(Npc_Guide2* guide, Game_Play* play) {
    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809B2990_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->nextAction = 6;
}

void func_809B29A4_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->nextAction = 15;
}

void func_809B29B8_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->morphCounter = 0.0f;
}

void func_809B29D0_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B1834_jp(guide);
}

void func_809B29F4_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B1860_jp(guide);
    guide->actor.world.pos.x = 140.0f;
    guide->actor.world.pos.z = 130.0f;
    guide->nextAction = 19;
}

void func_809B2A3C_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B190C_jp(guide, 1);
    guide->nextAction = 22;
}

void func_809B2A70_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->nextAction = 23;
}

void func_809B2A84_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->cameraEyesFlag = TRUE;
    func_809B1834_jp(guide);
    guide->morphCounter = 0.0f;
}

void func_809B2ABC_jp(Npc_Guide2* guide, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809B2AEC_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->morphCounter = 0.0f;
    guide->nextAction = 27;
}

void func_809B2B08_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B190C_jp(guide, 2);
    guide->rightHandItem = NULL;
}

void func_809B2B38_jp(Npc_Guide2* guide, Game_Play* play) {
    goto_next_scene(play, 0, 1);
    play->unk_1EE1 = 3;
    common_data.unk_1014B = 4;
    func_8007D59C_jp();
    func_8007D784_jp();
    mEnv_DecideWeather_NormalGameStart();
    func_809B1BD8_jp(guide);
    mPr_SetNowPrivateCloth();
    common_data.unk_104AD = TRUE;
    mBGMPsComp_make_ps_wipe(0x128A);
}

void func_809B2BB8_jp(Npc_Guide2* guide, Game_Play* play, s32 action) {
    D_809B2E9C_jp[action](guide, play);
}

void func_809B2BE8_jp(Npc_Guide2* guide, Game_Play* play, s32 action) {
    guide->action = action;
    guide->actionFunc = D_809B2F10_jp[action];
    func_809B13D8_jp(guide, action);
    func_809B2BB8_jp(guide, play, action);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2C3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B2CD4_jp.s")
