#include "global.h"
#define aQMgr_talk_fj_select_talk func_8091CD9C_jp
#define aQMgr_talk_fj_hint_or_fj func_8091D008_jp
#define aQMgr_talk_fj_get_item func_8091D13C_jp
#define aQMgr_fj_check_own_quest func_8091CC88_jp
#define aQMgr_talk_fj_thanks_letter_open_msg func_8091D484_jp
#define aQMgr_talk_fj_reward_to func_8091D2D0_jp
#define aQMgr_talk_fj_hint_or_hint func_8091CF64_jp
#define aQMgr_fj_set_msg_no func_8091CB58_jp
#define aQMgr_talk_fj_get_item_wait func_8091D224_jp
#define aQMgr_talk_fj_letter_before func_8091D37C_jp
#define aQMgr_talk_fj_hand_reward func_8091D0F0_jp
#define aQMgr_talk_fj_wait_button func_8091D28C_jp
#define aQMgr_talk_fj_finish func_8091D550_jp
#define aQMgr_get_select_hellow_no func_8091CD60_jp
#define aQMgr_actor_decide_fj_message_no func_8091CB40_jp
#define aQMgr_fj_get_my_msg func_8091CB30_jp
#define aQMgr_talk_fj_wait_nothing func_8091D544_jp
#include "overlays/actors/ovl_Quest_Manager/ac_quest_manager.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_npc.h"
#include "m_common_data.h"
#include "m_private.h"
#include "m_mail.h"
#include "m_submenu.h"
#include "m_quest.h"


extern s32 D_8091D610_jp[4];

extern s32 func_8009D510_jp(MessageWindow*);
extern s32 func_8009D620_jp(MessageWindow*);
extern void func_8009DBA4_jp(MessageWindow*, s32);
extern s32 func_8009E658_jp(MessageWindow*, s32);
extern void func_8009E9C0_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
extern void func_8009E9F8_jp(MessageWindow*);
extern void func_800BB6A0_jp(u16, s32);

s32 aQMgr_fj_get_my_msg(s32 baseMessage, s32 looks);
s32 aQMgr_actor_decide_fj_message_no(QuestTarget* target, s32 category);
void aQMgr_fj_set_msg_no(Quest_Manager* manager);
s32 func_8091CBE8_jp(Quest_Manager* manager);
s32 aQMgr_fj_check_own_quest(Quest_Manager* manager);
s32 aQMgr_get_select_hellow_no(Quest_Manager* manager, s32 hour);
void aQMgr_talk_fj_select_talk(Quest_Manager* manager);
void aQMgr_talk_fj_hint_or_hint(Quest_Manager* manager);
void aQMgr_talk_fj_hint_or_fj(Quest_Manager* manager);
void aQMgr_talk_fj_hand_reward(Quest_Manager* manager);
void aQMgr_talk_fj_get_item(Quest_Manager* manager);
void aQMgr_talk_fj_get_item_wait(Quest_Manager* manager);
void aQMgr_talk_fj_wait_button(Quest_Manager* manager);
void aQMgr_talk_fj_reward_to(Quest_Manager* manager);
void aQMgr_talk_fj_letter_before(Quest_Manager* manager);
void aQMgr_talk_fj_thanks_letter_open_msg(Quest_Manager* manager);
void aQMgr_talk_fj_wait_nothing(Quest_Manager* manager);
void aQMgr_talk_fj_finish(Quest_Manager* manager);

s32 aQMgr_fj_get_my_msg(s32 baseMessage, s32 looks) {
    s32 message = baseMessage + looks * 2;

    return message;
}

s32 aQMgr_actor_decide_fj_message_no(QuestTarget* target, s32 category) {
    QuestSetData* setData = target->setData;

    return setData->messageStart[category];
}

void aQMgr_fj_set_msg_no(Quest_Manager* manager) {
    s32 baseMessage;
    s32 message;

    if (manager->category != 13) {
        manager->categoryStart =
            aQMgr_actor_decide_fj_message_no(&manager->target, manager->category);
    }

    baseMessage = manager->categoryStart;

    if (baseMessage != 15 && baseMessage != 0) {
        s32 looks = mNpc_GetNpcLooks(*manager->client);

        message = aQMgr_fj_get_my_msg(baseMessage, looks);
    } else {
        message = baseMessage;
    }

    manager->message = message;
    manager->category = 13;
    manager->categoryStart = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00814FA0/ovl__00814FA0/func_8091CBE8_jp.s")

s32 aQMgr_fj_check_own_quest(Quest_Manager* manager) {
    s32 registIdx = func_8091CBE8_jp(manager);

    if (registIdx != -1) {
        QuestBase* quest = manager->registrations[registIdx].questInfo;

        if (quest != NULL) {
            if (quest->progress == 0 || quest->progress == 1) {
                registIdx = -1;
            } else {
                u16 item = ((QuestErrand*)quest)->item;

                if (item != 0) {
                    s32 idx = mPr_GetPossessionItemIdxWithCond(
                        common_data.privateInfo, item, 2);

                    if (idx == -1) {
                        registIdx = -1;
                    } else {
                        ((QuestErrand*)quest)->pocketIdx = idx;
                    }
                }
            }
        } else {
            registIdx = -1;
        }
    }

    return registIdx;
}

s32 aQMgr_get_select_hellow_no(Quest_Manager* manager, s32 hour) {
    s32 result;
    s32 timeIdx = manager->getTimeKind(hour);

    result = D_8091D610_jp[timeIdx];
    return result;
}

void aQMgr_talk_fj_select_talk(Quest_Manager* manager) {
    lbRTC_time_c* time = &common_data.time.rtcTime;
    QuestChoice* choice = &manager->choice;
    s32 registIdx;

    func_8009E9F8_jp(mMsg_Get_base_window_p());
    registIdx = aQMgr_fj_check_own_quest(manager);

    if (registIdx != -1) {
        QuestRegistration* registration =
            &manager->registrations[registIdx];

        if (registration->questInfo != NULL) {
            if (registration->questInfo->questType == 1 &&
                registration->questInfo->questKind == 6) {
                registIdx = -1;
            } else {
                choice->ids[0] = 0x68;
                choice->ids[1] =
                    aQMgr_get_select_hellow_no(manager, time->hour);
                choice->count = 3;
                choice->action = -1;
                manager->talkStep = 2;
                manager->registIdx = registIdx;
                manager->talkCommon(manager, 0);
                manager->target.itemIdx =
                    manager->talkCommon(manager, 1);
            }
        }
    }

    if (registIdx == -1) {
        choice->ids[0] = aQMgr_get_select_hellow_no(manager, time->hour);
        choice->ids[1] = 0x2F;
        choice->count = 3;
        choice->action = -1;
        manager->talkStep = 1;
        manager->registIdx = registIdx;
    }

    choice->ids[2] = 0x16A + mQst_GetRandom(5);
    manager->categoryStart = 0x2A6;
    mChoice_no_b_set(mChoice_Get_base_window_p());
    manager->talkCommon(manager, 2);
    manager->talkCommon(manager, 4);
    manager->subTalkState = 0;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_hint_or_hint(Quest_Manager* manager) {
    if (manager->choice.action == 0 ||
        manager->choice.action == 1) {
        manager->talkCommon(manager, 9);
    } else {
        manager->category = 13;
        manager->categoryStart = 0x254A;
        manager->choice.action = -1;
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
    }

    manager->subTalkState = 0;
}

void aQMgr_talk_fj_hint_or_fj(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        func_8009D510_jp(mMsg_Get_base_window_p());
        manager->category = 4;
        aQMgr_fj_set_msg_no(manager);
        manager->subTalkState = 1;
        manager->talkStep = 3;
        func_8009E9C0_jp(mMsg_Get_base_window_p());
    } else if (manager->choice.action == 1) {
        manager->talkCommon(manager, 9);
        manager->subTalkState = 0;
    } else {
        manager->category = 13;
        manager->categoryStart = 0x254A;
        manager->choice.action = -1;
        manager->talkCommon(manager, 2);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
    }

    manager->choice.action = -1;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_hand_reward(Quest_Manager* manager) {
    Submenu* submenu = manager->submenu;
    s32 itemIdx = manager->target.itemIdx;

    mSM_open_submenu_new2(submenu, 1, 4, itemIdx, 0, 1);
    manager->subTalkState = 4;
    manager->talkStep = 4;
}

void aQMgr_talk_fj_get_item(Quest_Manager* manager) {
    if (manager->handoverItem) {
        manager->category = 4;
        manager->talkStep = 6;
        func_800BB6A0_jp(manager->handoverItem, 0);
        manager->subTalkState = 2;
        aQMgr_fj_set_msg_no(manager);
    } else {
        manager->registIdx = -1;
        manager->target.freeData = NULL;
        manager->category = 13;
        manager->categoryStart = 0x4AB;
        manager->subTalkState = 0;
        manager->talkCommon(manager, 2);
    }

    func_8009E658_jp(mMsg_Get_base_window_p(), manager->message);
    func_8009D620_jp(mMsg_Get_base_window_p());
    func_8009E9F8_jp(mMsg_Get_base_window_p());
    func_8009E9C0_jp(mMsg_Get_base_window_p());
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_get_item_wait(Quest_Manager* manager) {
    if (manager->target.questInfo.questKind == 8 ||
        manager->target.questInfo.questKind == 11) {
        manager->talkStep = 5;
    } else {
        manager->talkStep = 7;
    }

    manager->subTalkState = 9;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_wait_button(Quest_Manager* manager) {
    manager->talkStep = 8;
    manager->subTalkState = 3;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_reward_to(Quest_Manager* manager) {
    s32 itemIdx = manager->target.itemIdx;
    s32 registIdx = manager->registIdx;

    manager->registrations[registIdx].questInfo->progress = 0;
    mNpc_ClearAnimalPersonalID(
        &((QuestErrand*)manager->registrations[registIdx].questInfo)
             ->recipient);

    mPr_SetPossessionItem(common_data.privateInfo, itemIdx,
                          manager->target.item, 0);

    manager->category = 5;
    aQMgr_fj_set_msg_no(manager);
    manager->talkCommon(manager, 6);
    manager->subTalkState = 0;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_letter_before(Quest_Manager* manager) {
    func_8009D510_jp(mMsg_Get_base_window_p());
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 1;
    manager->talkStep = 9;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00814FA0/ovl__00814FA0/func_8091D3E0_jp.s")

void aQMgr_talk_fj_thanks_letter_open_msg(Quest_Manager* manager) {
    s32 registIdx = manager->registIdx;

    manager->registrations[registIdx].questInfo->progress = 0;
    mNpc_ClearAnimalPersonalID(
        &((QuestErrand*)manager->registrations[registIdx].questInfo)
             ->recipient);

    manager->category = 5;
    manager->talkStep = 12;
    func_8009D620_jp(mMsg_Get_base_window_p());
    aQMgr_fj_set_msg_no(manager);
    func_8009E658_jp(mMsg_Get_base_window_p(), manager->message);
    func_8009E9C0_jp(mMsg_Get_base_window_p());
    func_8009E9F8_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 0;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_fj_wait_nothing(Quest_Manager* manager) {
}

void aQMgr_talk_fj_finish(Quest_Manager* manager) {
    manager->talkCommon(manager, 3);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00814FA0/ovl__00814FA0/func_8091D594_jp.s")
