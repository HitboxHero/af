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
#include "audio.h"
#include "overlays/actors/ovl_TrainDoor/ac_train_door.h"
#include "m_private.h"
#include "sys_math_atan.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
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
s32 func_809B190C_jp(Npc_Guide2* guide, s32 action);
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

void aNG2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNG2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    sAdo_SysLevStop(0x8D);
}

void aNG2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B13D8_jp(Npc_Guide2* guide, s32 index) {
    extern s32 D_809B2D40_jp[][2];
    s32* entry = D_809B2D40_jp[index];
    ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&guide->actor, entry[0], entry[1]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide2/ac_npc_guide2/func_809B141C_jp.s")

void func_809B17C4_jp(Npc_Guide2* guide) {
    if (guide->cameraEyesFlag == TRUE) {
        guide->headPriority = 3;
        guide->headType = 2;
        guide->headPos.x = 100.0f;
        guide->headPos.y = guide->actor.eye.pos.y;
        guide->headPos.z = 400.0f;
    }
}

void func_809B1808_jp(Npc_Guide2* guide) {
    guide->maxSpeed = 1.0f;
    guide->acceleration = 0.1f;
    guide->deceleration = 0.2f;
}

void func_809B1834_jp(Npc_Guide2* guide) {
    guide->maxSpeed = 1.5f;
    guide->acceleration = 0.15f;
    guide->deceleration = 0.3f;
}

void func_809B1860_jp(Npc_Guide2* guide) {
    guide->actor.speed = 0.0f;
    guide->maxSpeed = 0.0f;
    guide->acceleration = 0.0f;
    guide->deceleration = 0.0f;
}

s32 func_809B1880_jp(Npc_Guide2* guide, Game_Play* play) {
    s32 result = FALSE;
    if (guide->rightHandItem == NULL) {
        if (common_data.clip.toolClip != NULL) {
            ToolActor* phone = common_data.clip.toolClip->aTOL_birth_proc(0x20, 0, (ToolActor*)&guide->actor, play, -1, NULL);
            if (phone != NULL) {
                guide->rightHandItem = phone;
                result = TRUE;
            }
        }
    } else {
        result = TRUE;
    }
    return result;
}

s32 func_809B190C_jp(Npc_Guide2* guide, s32 action) {
    s32 result = FALSE;
    if (common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&guide->actor, guide->rightHandItem, action) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

void func_809B1964_jp(Actor* thisx) {
    if (mDemo_Check(8, thisx) == TRUE) {
        common_data.clip.unk_040->unk_100(thisx);
    }
}

u8* func_809B19AC_jp(void) {
    PrivateInfo* priv;
    s32 playerNo = common_data.playerNumber;
    s32 i;
    priv = &common_data.save.saveFilePrivateInfo[playerNo];
    for (i = playerNo; i != 0; i--) {
        priv--;
        if (mPr_NullCheckPersonalID(&priv->playerId) != TRUE) {
            return (u8*)priv->playerId.playerName;
        }
    }
    priv = &common_data.save.saveFilePrivateInfo[playerNo];
    for (i = 3 - playerNo; i != 0; i--) {
        priv++;
        if (mPr_NullCheckPersonalID(&priv->playerId) != TRUE) {
            return (u8*)priv->playerId.playerName;
        }
    }
    return NULL;
}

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

void func_809B1B3C_jp(Npc_Guide2* guide) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        s32 msg = func_8009DBB0_jp(mMsg_Get_base_window_p());
        s32 flags;
        switch (msg) {
            case 0x2AC9:
                flags = 8;
                break;
            case 0x2ADB:
                flags = 4;
                break;
            case 0x2ADD:
                flags = 2;
                break;
            case 0x2AD3:
                flags = 1;
                break;
            default:
                flags = 0;
                break;
        }
        guide->answerFlags |= flags;
    }
}

void func_809B1BD8_jp(Npc_Guide2* guide) {
    extern s32 D_809B2E3C_jp[2][8];
    extern f32 fqrand(void);
    s32 flags = guide->answerFlags;
    s32 faceType;
    if ((flags & 1) == 0) {
        faceType = (s32)(fqrand() * 8.0f);
    } else {
        faceType = D_809B2E3C_jp[common_data.privateInfo->gender][flags >> 1];
    }
    common_data.privateInfo->face = faceType;
}

void func_809B1C58_jp(Npc_Guide2* guide, f32 x, f32 z) {
    f32 dx = x - guide->actor.world.pos.x;
    f32 dz = z - guide->actor.world.pos.z;
    s16 angle = atans_table(dz, dx);
    chase_angle(&guide->actor.shape.rot.y, angle, 0x800);
    guide->actor.world.rot.y = guide->actor.shape.rot.y;
}

void func_809B1CBC_jp(void) {
    mDemo_Set_camera(12);
    mDemo_Set_talk_change_player(FALSE);
    mDemo_Set_use_zoom_sound(TRUE);
}

void func_809B1CEC_jp(Npc_Guide2* guide, Game_Play* play) {
    if (guide->unk_188 == 1) {
        guide->cameraEyesFlag = TRUE;
        func_809B2BE8_jp(guide, play, 1);
    } else if (cKF_FrameControl_passCheck_now(&guide->frame, 20.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
    }
}

void func_809B1D54_jp(Npc_Guide2* guide, Game_Play* play) {
    if (guide->actor.world.pos.z >= 290.0f) {
        guide->actor.world.pos.z = 290.0f;
    func_809B2BE8_jp(guide, play, 2);
    }
}

void func_809B1D94_jp(Actor* thisx) {
    extern u8* func_809B19AC_jp(void);
    u8* name = func_809B19AC_jp();
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0, name, 6);
    mDemo_Set_msg_num(0x2AD5);
    func_809B1CBC_jp();
    ((Npc_Guide2*)thisx)->unk_968 = 1;
}

void func_809B1DEC_jp(Npc_Guide2* guide, Game_Play* play) {
    extern void func_809B1D94_jp(Actor*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        if (!mDemo_Check_ListenAble() && chase_angle(&guide->actor.shape.rot.y, guide->actor.yawTowardsPlayer, 0x400) == TRUE) {
            guide->cameraEyesFlag = FALSE;
            func_809B2BE8_jp(guide, play, 3);
            mDemo_Set_ListenAble();
        }
    } else {
        mDemo_Request(8, &guide->actor, func_809B1D94_jp);
    }
}

void func_809B1E84_jp(Npc_Guide2* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B2BE8_jp(guide, play, 4);
    }
}

void func_809B1ECC_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 280.0f;
    if (guide->unk_188 == 1) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        guide->nextAction = 6;
    func_809B2BE8_jp(guide, play, 5);
    }
}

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

void func_809B2418_jp(Npc_Guide2* guide, Game_Play* play) {
    func_809B1C58_jp(guide, 140.0f, 130.0f);
    if (guide->actor.world.pos.z < 130.0f) {
        func_809B2BE8_jp(guide, play, 18);
    }
    if (guide->shadowZ < 140.0f) {
        guide->cameraTiltGoal = 0x4000;
        guide->cameraTiltStep = 0x200;
    }
}

void func_809B24A4_jp(Npc_Guide2* guide, Game_Play* play) {
    extern void func_809B2358_jp(Npc_Guide2* guide, Game_Play* play);
    if (cKF_FrameControl_passCheck_now(&guide->frame, 9.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
    }
    func_809B2358_jp(guide, play);
}

void func_809B24F4_jp(Actor* thisx UNUSED) {
    mDemo_Set_msg_num(0x2ade);
    func_809B1CBC_jp();
}

void func_809B2520_jp(Npc_Guide2* guide, Game_Play* play) {
    extern f32 D_FLT_809B2E94_jp[];
    s32 index = func_809B1880_jp(guide, play);
    guide->frame.speed = D_FLT_809B2E94_jp[index];
    if (index != 0) {
        if (mDemo_Check(8, &guide->actor) == TRUE) {
            if (!mDemo_Check_ListenAble()) {
                mDemo_Set_ListenAble();
            }
        } else {
            mDemo_Request(8, &guide->actor, func_809B24F4_jp);
        }
    }
    if (guide->unk_188 == 1) {
        func_809B2BE8_jp(guide, play, 20);
    }
}

void func_809B25D0_jp(Npc_Guide2* guide, Game_Play* play) {
    if (!mDemo_Check(8, &guide->actor)) {
        func_809B2BE8_jp(guide, play, 21);
    } else if (guide->unk_188 == 1) {
        ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&guide->actor, 0x3E, 1);
    }
}

void func_809B2650_jp(Npc_Guide2* guide, Game_Play* play) {
    extern void func_809B2358_jp(Npc_Guide2* guide, Game_Play* play);
    chase_angle(&guide->actor.shape.rot.y, -0x8000, 0x80);
    if (cKF_FrameControl_passCheck_now(&guide->frame, 22.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
        if (guide->shadowZ < 140.0f) {
            guide->cameraTiltGoal = 0;
            guide->cameraTiltStep = 0x600;
        }
    }
    func_809B2358_jp(guide, play);
}

void func_809B26DC_jp(Npc_Guide2* guide, Game_Play* play) {
    guide->actor.world.rot.y = 0;
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 140.0f;
    if (guide->actor.world.pos.z > 290.0f) {
        func_809B2BE8_jp(guide, play, 24);
    }
}

void func_809B2728_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x2AD1);
    func_809B1CBC_jp();
    ((Npc_Guide2*)thisx)->unk_968 = 1;
}

void func_809B275C_jp(Npc_Guide2* guide, Game_Play* play) {
    extern void func_809B2728_jp(Actor*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        if (!mDemo_Check_ListenAble() && chase_angle(&guide->actor.shape.rot.y, guide->actor.yawTowardsPlayer, 0x400) == TRUE) {
            guide->cameraEyesFlag = FALSE;
            func_809B2BE8_jp(guide, play, 25);
            mDemo_Set_ListenAble();
        }
    } else {
        mDemo_Request(8, &guide->actor, func_809B2728_jp);
    }
}

void func_809B27F4_jp(Npc_Guide2* guide, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0) {
        func_809B2BE8_jp(guide, play, 26);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B2844_jp(Npc_Guide2* guide, Game_Play* play) {
    extern void func_809B2358_jp(Npc_Guide2* guide, Game_Play* play);
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 280.0f;
    func_809B2358_jp(guide, play);
}

void func_809B287C_jp(Npc_Guide2* guide, Game_Play* play) {
    if (!mDemo_Check(8, &guide->actor)) {
        func_809B2BE8_jp(guide, play, 28);
    }
}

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

void func_809B2C3C_jp(Actor* thisx, Game_Play* game_play) {
    extern void func_809B141C_jp(Npc_Guide2* guide, Game_Play* play);
    Npc_Guide2* guide = (Npc_Guide2*)thisx;
    common_data.clip.unk_040->unk_D4(thisx, game_play);
    func_809B1964_jp(thisx);
    func_809B1B3C_jp(guide);
    guide->actionFunc(guide, game_play);
    common_data.clip.unk_040->unk_D8(thisx, game_play);
    func_809B141C_jp(guide, game_play);
    func_809B17C4_jp(guide);
}

void func_809B2CD4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
