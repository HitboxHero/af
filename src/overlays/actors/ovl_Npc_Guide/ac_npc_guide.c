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
#include "audio.h"
#include "overlays/actors/ovl_TrainDoor/ac_train_door.h"
#include "m_private.h"
#include "sys_math_atan.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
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
s32 func_809AF72C_jp(Npc_Guide* guide, s32 action);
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

void aNGD_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNGD_actor_dt(Actor* thisx, Game_Play* game_play) {
    mNpc_SetAnimalThisLand(common_data.save.animals, 15);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    sAdo_SysLevStop(0x8D);
}

void aNGD_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809AF1B0_jp(Npc_Guide* guide, s32 action) {
    extern s32 D_809B0CF0_jp[][2];
    extern s32 D_809B0D28_jp[];
    extern s32 D_809B0D30_jp[];
    s32* entry = D_809B0CF0_jp[action];
    s32 animation = entry[0];
    s32 flag = entry[1];
    if (action == 4 || entry == D_809B0D28_jp || entry == D_809B0D30_jp) {
        if (guide->nextAction != 5 && guide->nextAction != 6) {
            animation = 0x38;
            flag = 1;
        }
    }
    ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&guide->actor, animation, flag);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Guide/ac_npc_guide/func_809AF23C_jp.s")

void func_809AF5E4_jp(Npc_Guide* guide) {
    if (guide->cameraEyesFlag == TRUE) {
        guide->headPriority = 3;
        guide->headType = 2;
        guide->headPos.x = 100.0f;
        guide->headPos.y = guide->actor.eye.pos.y;
        guide->headPos.z = 400.0f;
    }
}

void func_809AF628_jp(Npc_Guide* guide) {
    guide->maxSpeed = 1.0f;
    guide->acceleration = 0.1f;
    guide->deceleration = 0.2f;
}

void func_809AF654_jp(Npc_Guide* guide) {
    guide->maxSpeed = 1.5f;
    guide->acceleration = 0.15f;
    guide->deceleration = 0.3f;
}

void func_809AF680_jp(Npc_Guide* guide) {
    guide->actor.speed = 0.0f;
    guide->maxSpeed = 0.0f;
    guide->acceleration = 0.0f;
    guide->deceleration = 0.0f;
}

s32 func_809AF6A0_jp(Npc_Guide* guide, Game_Play* play) {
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

s32 func_809AF72C_jp(Npc_Guide* guide, s32 action) {
    s32 result = FALSE;
    if (common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&guide->actor, guide->rightHandItem, action) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

void func_809AF784_jp(Actor* thisx) {
    if (mDemo_Check(8, thisx) == TRUE) {
        common_data.clip.unk_040->unk_100(thisx);
    }
}

void func_809AF7CC_jp(Npc_Guide* guide) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        s32 msg = func_8009DBB0_jp(mMsg_Get_base_window_p());
        s32 flags;
        switch (msg) {
            case 0x2AC9:
                flags = 8;
                break;
            case 0x2ACD:
                flags = 4;
                break;
            case 0x2ACF:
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

void func_809AF868_jp(Npc_Guide* guide) {
    extern s32 D_809B0E14_jp[2][8];
    extern f32 fqrand(void);
    s32 flags = guide->answerFlags;
    s32 faceType;
    if ((flags & 1) == 0) {
        faceType = (s32)(fqrand() * 8.0f);
    } else {
        faceType = D_809B0E14_jp[common_data.privateInfo->gender][flags >> 1];
    }
    common_data.privateInfo->face = faceType;
}

void func_809AF8E8_jp(Npc_Guide* guide, f32 x, f32 z) {
    f32 dx = x - guide->actor.world.pos.x;
    f32 dz = z - guide->actor.world.pos.z;
    s16 angle = atans_table(dz, dx);
    chase_angle(&guide->actor.shape.rot.y, angle, 0x800);
    guide->actor.world.rot.y = guide->actor.shape.rot.y;
}

void func_809AF94C_jp(void) {
    mDemo_Set_camera(12);
    mDemo_Set_talk_change_player(FALSE);
    mDemo_Set_use_zoom_sound(TRUE);
}

void func_809AF97C_jp(Npc_Guide* guide, Game_Play* play) {
    if (guide->unk_188 == 1) {
        guide->cameraEyesFlag = TRUE;
        func_809B0B94_jp(guide, play, 1);
    } else if (cKF_FrameControl_passCheck_now(&guide->frame, 20.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
    }
}

void func_809AF9E4_jp(Npc_Guide* guide, Game_Play* play) {
    if (guide->actor.world.pos.z >= 290.0f) {
        guide->actor.world.pos.z = 290.0f;
    func_809B0B94_jp(guide, play, 2);
    }
}

void func_809AFA24_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x2AC6);
    func_809AF94C_jp();
    ((Npc_Guide*)thisx)->unk_968 = 1;
}

void func_809AFA58_jp(Npc_Guide* guide, Game_Play* play) {
    extern void func_809AFA24_jp(Actor*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        if (!mDemo_Check_ListenAble() && chase_angle(&guide->actor.shape.rot.y, guide->actor.yawTowardsPlayer, 0x400) == TRUE) {
            guide->cameraEyesFlag = FALSE;
            func_809B0B94_jp(guide, play, 3);
            mDemo_Set_ListenAble();
        }
    } else {
        mDemo_Request(8, &guide->actor, func_809AFA24_jp);
    }
}

void func_809AFAF0_jp(Npc_Guide* guide, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_809B0B94_jp(guide, play, 9);
                break;
            case 1:
                guide->nextAction = 5;
                func_809B0B94_jp(guide, play, 4);
                break;
        }
    }
}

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

void func_809AFE70_jp(Npc_Guide* guide, Game_Play* play) {
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 280.0f;
    if (guide->unk_188 == 1) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        guide->nextAction = 11;
        common_data.sunlightFlag = 1;
        sAdo_TrgSeEcho(0);
        sAdo_LevSeEcho(0);
    func_809B0B94_jp(guide, play, 4);
    }
}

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

void func_809B0248_jp(Npc_Guide* guide, Game_Play* play) {
    func_809AF8E8_jp(guide, 140.0f, 130.0f);
    if (guide->actor.world.pos.z < 130.0f) {
        func_809B0B94_jp(guide, play, 23);
    }
    if (guide->shadowZ < 140.0f) {
        guide->cameraTiltGoal = 0x4000;
        guide->cameraTiltStep = 0x200;
    }
}

void func_809B02D4_jp(Npc_Guide* guide, Game_Play* play) {
    extern void func_809B0188_jp(Npc_Guide* guide, Game_Play* play);
    if (cKF_FrameControl_passCheck_now(&guide->frame, 9.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
    }
    func_809B0188_jp(guide, play);
}

void func_809B0324_jp(Actor* thisx UNUSED) {
    mDemo_Set_msg_num(0x2ad0);
    func_809AF94C_jp();
}

void func_809B0350_jp(Npc_Guide* guide, Game_Play* play) {
    extern f32 D_FLT_809B0E6C_jp[];
    s32 index = func_809AF6A0_jp(guide, play);
    guide->frame.speed = D_FLT_809B0E6C_jp[index];
    if (index != 0) {
        if (mDemo_Check(8, &guide->actor) == TRUE) {
            if (!mDemo_Check_ListenAble()) {
                mDemo_Set_ListenAble();
            }
        } else {
            mDemo_Request(8, &guide->actor, func_809B0324_jp);
        }
    }
    if (guide->unk_188 == 1) {
        func_809B0B94_jp(guide, play, 25);
    }
}

void func_809B0400_jp(Npc_Guide* guide, Game_Play* play) {
    if (!mDemo_Check(8, &guide->actor)) {
        func_809B0B94_jp(guide, play, 26);
    } else if (guide->unk_188 == 1) {
        ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&guide->actor, 0x3E, 1);
    }
}

void func_809B0480_jp(Npc_Guide* guide, Game_Play* play) {
    extern void func_809B0188_jp(Npc_Guide* guide, Game_Play* play);
    chase_angle(&guide->actor.shape.rot.y, -0x8000, 0x80);
    if (cKF_FrameControl_passCheck_now(&guide->frame, 22.0f) == TRUE) {
        TrainDoor* door = (TrainDoor*)guide->trainDoor;
        door->idle = TRUE;
        if (guide->shadowZ < 140.0f) {
            guide->cameraTiltGoal = 0;
            guide->cameraTiltStep = 0x600;
        }
    }
    func_809B0188_jp(guide, play);
}

void func_809B050C_jp(Npc_Guide* guide, Game_Play* play) {
    guide->actor.world.rot.y = 0;
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 140.0f;
    if (guide->actor.world.pos.z > 290.0f) {
        func_809B0B94_jp(guide, play, 29);
    }
}

void func_809B0558_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x2AD1);
    func_809AF94C_jp();
    ((Npc_Guide*)thisx)->unk_968 = 1;
}

void func_809B058C_jp(Npc_Guide* guide, Game_Play* play) {
    extern void func_809B0558_jp(Actor*);
    if (mDemo_Check(8, &guide->actor) == TRUE) {
        if (!mDemo_Check_ListenAble() && chase_angle(&guide->actor.shape.rot.y, guide->actor.yawTowardsPlayer, 0x400) == TRUE) {
            guide->cameraEyesFlag = FALSE;
            func_809B0B94_jp(guide, play, 30);
            mDemo_Set_ListenAble();
        }
    } else {
        mDemo_Request(8, &guide->actor, func_809B0558_jp);
    }
}

void func_809B0624_jp(Npc_Guide* guide, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0) {
        func_809B0B94_jp(guide, play, 31);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809B0674_jp(Npc_Guide* guide, Game_Play* play) {
    extern void func_809B0188_jp(Npc_Guide* guide, Game_Play* play);
    guide->actor.shape.rot.y = 0;
    guide->actor.world.pos.x = 100.0f;
    guide->actor.world.pos.z = 280.0f;
    func_809B0188_jp(guide, play);
}

void func_809B06AC_jp(Npc_Guide* guide, Game_Play* play) {
    if (!mDemo_Check(8, &guide->actor)) {
        func_809B0B94_jp(guide, play, 33);
    }
}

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

void func_809B0BE8_jp(Actor* thisx, Game_Play* game_play) {
    extern void func_809AF23C_jp(Npc_Guide* guide, Game_Play* play);
    Npc_Guide* guide = (Npc_Guide*)thisx;
    common_data.clip.unk_040->unk_D4(thisx, game_play);
    func_809AF784_jp(thisx);
    func_809AF7CC_jp(guide);
    guide->actionFunc(guide, game_play);
    common_data.clip.unk_040->unk_D8(thisx, game_play);
    func_809AF23C_jp(guide, game_play);
    func_809AF5E4_jp(guide);
}

void func_809B0C80_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
