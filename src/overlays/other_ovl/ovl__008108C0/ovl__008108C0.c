#include "global.h"
#include "overlays/actors/ovl_Quest_Manager/ac_quest_manager.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_npc.h"
#include "m_common_data.h"
#include "m_private.h"

#include "m_land.h"
#include "m_event.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "6E3240.h"
#include "libc64/qrand.h"
extern void func_800BA7E8_jp(QuestBase*, QuestBase*);
extern s32 func_800BAA7C_jp(QuestBase*);
extern void func_800BB6A0_jp(u16, s32);
extern void func_8009D820_jp(MessageWindow*, s32, char*, s32, s32);
extern u16 D_8091C4D0_jp[10];
void func_809190F0_jp(s32, QuestFlowerWork*, Animal_c*);
void func_80919864_jp(QuestTarget*, AnmPersonalID_c*);
void func_809198DC_jp(QuestTarget*, AnmPersonalID_c*);
void func_80919A30_jp(QuestTarget*);

typedef char QuestTargetLimitCheck[
    offsetof(QuestTarget, limit) == 0x28 ? 1 : -1];
typedef char QuestTargetWorkCheck[
    offsetof(QuestTarget, work) == 0x40 ? 1 : -1];
typedef char QuestTargetSizeCheck[
    sizeof(QuestTarget) == 0x4C ? 1 : -1];

extern s32 func_800BAAA4_jp(QuestBase*);
extern void func_8009DBA4_jp(MessageWindow*, s32);
extern void func_8009E9C0_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
extern s32 func_8009D510_jp(MessageWindow*);
extern void func_8091A660_jp(void);
extern void func_80919AE0_jp(Quest_Manager*);
extern void func_80919B94_jp(Quest_Manager*);
typedef void (*QuestStepProc)(Quest_Manager*);
extern QuestStepProc D_8091C708_jp[];
#include "overlays/actors/ovl_Npc/ac_npc.h"
extern s32 func_800BB634_jp(s32,s32);
extern s32 D_8091C6B4_jp[];
#define aQMgr_talk_quest_open_menu func_8091BA84_jp
#define aQMgr_talk_quest_contest_hoka_or_normal func_8091C1A4_jp
#define aQMgr_actor_check_fin_step func_809185E4_jp
#define aQMgr_actor_check_limit func_80918660_jp
#define aQMgr_actor_get_errand_next func_80918858_jp
#define aQMgr_actor_check_free_quest func_8091889C_jp
#define aQMgr_talk_quest_clear_quest func_8091A278_jp
#define aQMgr_talk_quest_start_choice_random func_8091A380_jp
#define aQMgr_talk_quest_change_normal_or_hint func_8091A788_jp
#define aQMgr_actor_talk_reconf_or_normal func_8091AF64_jp
#define aQMgr_actor_talk_root_reconf_or_normal func_8091AFEC_jp
#define aQMgr_actor_talk_no_or_normal func_8091B074_jp
#define aQMgr_actor_talk_full_item_or_normal func_8091B108_jp
#define aQMgr_actor_talk_renew_errand_irai_end_give_item func_8091B2A0_jp
#define aQMgr_actor_talk_renew_errand_irai_end func_8091B31C_jp
#define aQMgr_actor_talk_new_quest_or_normal func_8091B37C_jp
#define aQMgr_actor_talk_fin_quest_thanks func_8091BF30_jp
#define aQMgr_actor_talk_after_reward_thanks func_8091C134_jp
#define aQMgr_talk_quest_change_wait func_8091C2FC_jp
#define aQMgr_actor_talk_finish_letter func_8091C34C_jp
#define aQMgr_talk_quest_get_contest_hoka_msg_no func_8091A808_jp
#define aQMgr_actor_talk_renew_errand_or_normal func_8091B1A8_jp

s32 aQMgr_actor_check_fin_step(QuestBase* quest);
s32 aQMgr_actor_check_limit(QuestRegistration* registration);
s32 func_809187C8_jp(QuestRegistration* registration);
s32 aQMgr_actor_get_errand_next(QuestRegistration* registration, u8* flags);
s32 aQMgr_actor_check_free_quest(QuestBase* quest);
void aQMgr_talk_quest_start_choice_random(s32* dest, s32 start, s32 count);
void aQMgr_talk_quest_clear_quest(Quest_Manager* manager);
void func_8091A308_jp(Quest_Manager* manager);
void func_8091A600_jp(Quest_Manager* manager);
void func_8091A724_jp(Quest_Manager* manager);
void aQMgr_talk_quest_change_normal_or_hint(Quest_Manager* manager);
void func_8091B90C_jp(Quest_Manager* manager);
void func_8091BCB4_jp(Quest_Manager* manager);
void aQMgr_actor_talk_fin_quest_thanks(Quest_Manager* manager);
void aQMgr_talk_quest_change_wait(Quest_Manager* manager);
void aQMgr_actor_talk_reconf_or_normal(Quest_Manager* manager);
void aQMgr_actor_talk_root_reconf_or_normal(Quest_Manager* manager);
void aQMgr_actor_talk_no_or_normal(Quest_Manager* manager);
void aQMgr_actor_talk_full_item_or_normal(Quest_Manager* manager);
void aQMgr_actor_talk_renew_errand_irai_end_give_item(Quest_Manager* manager);
void aQMgr_actor_talk_renew_errand_irai_end(Quest_Manager* manager);
void func_8091B610_jp(Quest_Manager* manager);
void func_8091B698_jp(Quest_Manager* manager);
void func_8091B700_jp(Quest_Manager* manager);
void func_8091B784_jp(Quest_Manager* manager);
void func_8091B9F4_jp(Quest_Manager* manager);
void aQMgr_actor_talk_after_reward_thanks(Quest_Manager* manager);
void aQMgr_actor_talk_new_quest_or_normal(Quest_Manager* manager);
void func_8091B93C_jp(Quest_Manager* manager);
void func_8091C42C_jp(Quest_Manager* manager);
s32 func_80918450_jp(Quest_Manager* manager, s32 from);
s32 func_80918508_jp(Quest_Manager* manager);
s32 func_80918698_jp(Quest_Manager* manager);
s32 aQMgr_talk_quest_get_contest_hoka_msg_no(QuestContest* contest, Animal_c* animal);
void aQMgr_actor_talk_finish_letter(Quest_Manager* manager);
void aQMgr_actor_talk_renew_errand_or_normal(Quest_Manager* manager);

s32 func_80918450_jp(Quest_Manager* manager, s32 from) {
    Npc* npc = (Npc*)*manager->client;
    Animal_c* animal = npc->npcInfo.animal;
    QuestRegistration* registration = manager->registrations;
    AnmPersonalID_c* id;
    s32 i;
    s32 result = -1;

    if (animal != NULL) {
        for (i = 0; i < 35; i++, registration++) {
            if (registration->questInfo != NULL) {
                id = from == 0 ? &registration->toId : &registration->fromId;
                if (mNpc_CheckCmpAnimalPersonalID(&animal->id, id) == TRUE) {
                    result = i;
                    break;
                }
            }
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80918508_jp.s")

s32 aQMgr_actor_check_fin_step(QuestBase* quest) {
    s32 result = FALSE;
    if (quest->progress == 0) {
        result = TRUE;
    }
    return result;
}

s32 func_8091860C_jp(QuestRegistration* r, Animal_c* animal) {
    s32 (*check)(QuestBase*, Animal_c*) = r->checkFinish;
    QuestBase* quest = r->questInfo;
    s32 result = 0;
    if (quest != NULL) {
        if (check != NULL) {
            result = check(quest, animal);
        } else {
            result = aQMgr_actor_check_fin_step(quest);
        }
    }
    return result;
}

s32 aQMgr_actor_check_limit(QuestRegistration* registration) {
    QuestBase* quest = registration->questInfo;
    s32 result = FALSE;
    if (quest != NULL) {
        result = func_800BAAA4_jp(quest);
    }
    return result;
}

s32 func_80918698_jp(Quest_Manager* manager) {
    s32 result = -1;
    Npc* npc = (Npc*)*manager->client;
    Animal_c* animal = npc->npcInfo.animal;
    QuestRegistration* registration = manager->registrations;
    s32 count = 0;
    s32 i;

    if (animal != NULL) {
        for (i = 0; i < 35; i++, registration++) {
            QuestBase* quest;

            if (count >= manager->registCount) {
                break;
            }

            quest = registration->questInfo;
            if (quest != NULL) {
                if (quest->questType == 1) {
                    QuestErrand* errand = (QuestErrand*)quest;

                    if (errand->errandType == 1 &&
                        mNpc_CheckCmpAnimalPersonalID(
                            &animal->id,
                            &errand->info.chain.usedId[0]) == TRUE) {
                        result = i;
                        break;
                    }
                }

                count++;
            }
        }
    }

    return result;
}

s32 func_80918794_jp(Quest_Manager* manager) {
    s32 result = FALSE;
    if (((Npc*)*manager->client)->npcInfo.list->questInfo.questType != 3) {
        result = TRUE;
    }
    return result;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_809187C8_jp.s")

void func_80918814_jp(u8* next, QuestRegistration* registration,
                      u8 kind) {
    s32 index = func_809187C8_jp(registration);
    if (index >= 0 && index < 5) {
        next[index] = kind;
    }
}


s32 aQMgr_actor_get_errand_next(QuestRegistration* registration, u8* flags) {
    s32 index;
    u8 result = 0;
    index = func_809187C8_jp(registration);
    if (index >= 0 && index < 5) {
        result = flags[index];
    }
    return result;
}

s32 aQMgr_actor_check_free_quest(QuestBase* quest) {
    s32 result = FALSE;
    if (quest != NULL && quest->questType == 3) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_809188C8_jp.s")

void func_80918A48_jp(Quest_Manager* manager) {
    func_800BA7E8_jp(
        &((Npc*)*manager->client)->npcInfo.list->questInfo,
        &manager->target.questInfo);
}


void func_80918A7C_jp(Quest_Manager* manager) {
    func_800BA7E8_jp(
        &manager->target.questInfo,
        &((Npc*)*manager->client)->npcInfo.list->questInfo);
}


typedef struct {
    s32* typeTable;
    s32 typeCount;
    s32* kindTable[3];
    s32 kindCount[3];
} QuestTypeInfo;
extern QuestTypeInfo* D_8091C674_jp[];
void func_80918AB0_jp(s32* type, s32* kind) {
    QuestTypeInfo* table;
    s32* kinds;
    u32 event;
    s32 typeIndex;
    s32 choice = 1;
    s32 kindIndex;
    event = 0x20000002 + common_data.playerNumber;
    if (mLd_PlayerManKindCheck() == FALSE && func_8007D318_jp(event) == TRUE) {
        choice = 0;
    }
    table = D_8091C674_jp[choice];
    typeIndex = mQst_GetRandom(table->typeCount);
    *type = table->typeTable[typeIndex];
    kinds = table->kindTable[*type];
    kindIndex = mQst_GetRandom(table->kindCount[*type]);
    *kind = kinds[kindIndex];
}

s32 func_80918B7C_jp(s32 type, s32 kind) {
    NpcList* list = common_data.npclist;
    s32 i;
    s32 result = -1;

    for (i = 0; i < 15; i++, list++) {
        if (func_800BAA7C_jp(&list->questInfo) == FALSE &&
            list->questInfo.questType == type &&
            list->questInfo.questKind == kind) {
            result = i;
            break;
        }
    }
    return result;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80918C20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80918EF4_jp.s")

void func_80919054_jp(u16* item) {
    *item = D_8091C4D0_jp[(s32)(fqrand() * 10.0f)];
}


void func_809190A4_jp(u16* item, u16 excludeItem) {
    mSP_SelectRandomItem_New(NULL, item, 1, &excludeItem, 1, 2, 8);
}


void func_809190F0_jp(s32 kind, QuestFlowerWork* work,
                      Animal_c* animal) {
    switch (kind) {
        case 3:
            work->existing = func_800BB634_jp(
                animal->homeInfo.blockX, animal->homeInfo.blockZ);
            work->goal = work->existing + 4;
            work->remaining = 4;
            break;
    }
}


void func_80919140_jp(Quest_Manager* manager) {
    QuestTarget* target = &manager->target;
    QuestBase* quest = &target->questInfo;

    switch (quest->questType) {
        case 2:
            func_809190F0_jp(
                quest->questKind, &target->work,
                ((Npc*)*manager->client)->npcInfo.animal);
            break;
        case 0:
        case 1:
            break;
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_809191A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80919544_jp.s")

void func_80919864_jp(QuestTarget* target, AnmPersonalID_c* from) {
    mQst_delivery_c* delivery = target->freeData;

    func_800BA7E8_jp(&delivery->base, &target->questInfo);
    mNpc_CopyAnimalPersonalID(&delivery->sender, from);
    mNpc_CopyAnimalPersonalID(&delivery->recipient, target->toId);
    delivery->base.timeLimit = target->limit;
}


void func_809198DC_jp(QuestTarget* target, AnmPersonalID_c* from) {
    QuestErrand* errand = target->freeData;
    AnmPersonalID_c* ids = errand->info.chain.usedId;
    s32 i;

    func_800BA7E8_jp(&errand->base, &target->questInfo);
    mNpc_CopyAnimalPersonalID(&errand->sender, from);
    mNpc_CopyAnimalPersonalID(&errand->recipient, target->toId);
    errand->base.timeLimit = target->limit;
    errand->item = target->item;
    errand->pocketIdx = target->itemIdx;
    errand->errandType = target->errandType;

    switch (target->errandType) {
        case 1:
            if (target->questInfo.questKind == 0) {
                for (i = 0; i < 3; i++) {
                    mNpc_ClearAnimalPersonalID(&ids[i]);
                    errand->info.chain.usedNum = 0;
                }
            }
            for (i = 0; i < 3; i++, ids++) {
                if (mNpc_CheckFreeAnimalPersonalID(ids) == TRUE) {
                    mNpc_CopyAnimalPersonalID(ids, from);
                    break;
                }
            }
            errand->info.chain.usedNum++;
            break;
    }
}


void func_80919A30_jp(QuestTarget* target) {
    QuestContest* contest = target->freeData;

    func_800BA7E8_jp(&contest->base, &target->questInfo);
    contest->base.timeLimit = target->limit;
    contest->requestedItem = target->item;

    switch (target->questInfo.questKind) {
        case 1:
        case 2:
            break;
        case 3:
            contest->type = 1;
            contest->requiredCount = target->work.goal;
            break;
        case 6:
            contest->type = 2;
            contest->requiredCount = 0;
            contest->letterPresent = 0;
            break;
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80919AE0_jp.s")

void func_80919B94_jp(Quest_Manager* manager) {
    mQst_ClearQuestInfo(
        &((Npc*)*manager->client)->npcInfo.list->questInfo);
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80919BC4_jp.s")

void func_80919D44_jp(QuestTarget* target) {
    char str[10];

    if (target->rewardKind == 5) {
        mFont_UnintToString(str, target->pay, 10, TRUE, FALSE);
        mMsg_Set_free_str(mMsg_Get_base_window_p(), 9, str, 10);
    } else {
        func_800BB6A0_jp(target->reward, 0);
    }
}


extern f32 D_FLT_8091C67C_jp[];
u32 func_80919DBC_jp(u32 basePay) {
    f32 scale = 100.0f;
    s32 direction = (s32)(fqrand() * 2.0f);
    f32 percent = fqrand();
    scale += D_FLT_8091C67C_jp[direction] * 10.0f * percent;
    scale = ((f32)mPr_GetMoneyPower() + 100.0f) * scale / 10000.0f;
    return basePay * scale;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_80919F04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091A02C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091A0E0_jp.s")

void aQMgr_talk_quest_clear_quest(Quest_Manager* manager) {
    if (manager->registIdx != -1) {
        QuestBase* quest = manager->registrations[manager->registIdx].questInfo;
        switch (quest->questType) {
            case 0: mQst_ClearDelivery((mQst_delivery_c*)quest, 1); break;
            case 1: mQst_ClearErrand((QuestErrand*)quest, 1); break;
            case 2: mQst_ClearContest((QuestContest*)quest); break;
        }
    }
}

void func_8091A308_jp(Quest_Manager* manager) {
    s32 freeIndex;
    QuestBase* info = manager->target.freeData;
    s32 index;
    if (manager->registIdx != -1) {
        aQMgr_talk_quest_clear_quest(manager);
        manager->clearRegist(manager->registrations, 35);
    }
    if (info != NULL) {
        index = 0;
        freeIndex = manager->target.freeDataIdx;
        manager->registerQuest(manager, &index, info, freeIndex);
    }
}

void aQMgr_talk_quest_start_choice_random(s32* dest, s32 start, s32 count) {
    *dest = start + mQst_GetRandom(count);
}

#define aQMgr_talk_quest_select_get_choice func_8091A3B4_jp
void aQMgr_talk_quest_select_get_choice(Quest_Manager* manager) {
    QuestChoice* choice = &manager->choice;
    s32 step = manager->talkStep;
    QuestTarget* target = &manager->target;
    s32 type = target->questInfo.questType;
    s32 kind = target->questInfo.questKind;
    switch (step) {
        case 5:
            choice->ids[0] = 0x97;
            choice->ids[1] = 0x32;
            break;
        case 14:
            choice->ids[0] = 0x94;
            if (type == 0) {
                if (kind == 0) {
                    choice->ids[0] = 0x94;
                } else if (kind == 1) {
                    choice->ids[0] = 0x95;
                } else if (kind == 2) {
                    choice->ids[0] = 0x95;
                }
            } else if (type == 1) {
                if (kind != 2) {
                    choice->ids[0] = 0x97;
                }
            } else if (type == 2) {
                switch (kind) {
                    case 0:
                        choice->ids[0] = 0x96;
                        break;
                    case 4:
                        choice->ids[0] = 0xEA;
                        break;
                    case 5:
                        choice->ids[0] = 0xEB;
                        break;
                }
            }
            aQMgr_talk_quest_start_choice_random(&choice->ids[1], 0x89, 10);
            break;
        case 15:
            if (type == 2) {
                if (kind == 1) {
                    choice->ids[0] = 0x98;
                } else if (kind == 2) {
                    choice->ids[0] = 0x99;
                } else if (kind == 3) {
                    choice->ids[0] = 0x9A;
                }
                choice->ids[1] = 0x9B;
            }
            break;
        case 4:
            if (type == 1) {
                if (kind == 0) {
                    choice->ids[0] = 0x97;
                } else if (kind == 1) {
                    choice->ids[0] = 0x97;
                } else if (kind == 2) {
                    choice->ids[0] = 0x97;
                }
            } else {
                aQMgr_talk_quest_start_choice_random(&choice->ids[0], 0x7F, 10);
            }
            aQMgr_talk_quest_start_choice_random(&choice->ids[1], 0x89, 10);
            break;
        default:
            aQMgr_talk_quest_start_choice_random(&choice->ids[0], 0x7F, 10);
            aQMgr_talk_quest_start_choice_random(&choice->ids[1], 0x89, 10);
            break;
    }
    aQMgr_talk_quest_start_choice_random(&choice->ids[2], 0x16A, 5);
    choice->action = -1;
    choice->count = 3;
}

void func_8091A600_jp(Quest_Manager* manager) {
    QuestChoice* choice = &manager->choice;
    aQMgr_talk_quest_start_choice_random(&choice->ids[0], 0x43, 10);
    aQMgr_talk_quest_start_choice_random(&choice->ids[1], 0x4D, 10);
    choice->count = 2;
    choice->action = -1;
}

void func_8091A660_jp(void) {
    QuestErrand* errand = mQst_GetFirstJobData();
    u32 event = 0x20000002 + common_data.playerNumber;

    if (mLd_PlayerManKindCheck() == FALSE &&
        func_8007D318_jp(event) == TRUE &&
        errand != NULL &&
        errand->base.questType == 1 &&
        errand->base.questKind == 13 &&
        errand->base.progress == 2 &&
        errand->errandType == 2) {
        errand->base.progress = 0;
    }
}


void func_8091A724_jp(Quest_Manager* manager) {
    manager->category = 13;
    manager->categoryStart = 0x254A;
    manager->choice.action = -1;
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    manager->subTalkState = 0;
}

void aQMgr_talk_quest_change_normal_or_hint(Quest_Manager* manager) {
    if (manager->choice.action == 2) {
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        func_8091A724_jp(manager);
    } else {
        if (*manager->memory != NULL) {
            mNpc_AddFriendship(*manager->memory, 1);
        }
        manager->talkCommon(manager, 9);
    }
}

s32 aQMgr_talk_quest_get_contest_hoka_msg_no(QuestContest* contest, Animal_c* animal) {
    s32 kind = contest->base.questKind;
    s32 result = 0;
    if (kind == 3) {
        if (func_800BB634_jp(animal->homeInfo.blockX, animal->homeInfo.blockZ) < contest->requiredCount) {
            result = 0x1069;
        }
    }
    if (result == 0) {
        result = D_8091C6B4_jp[kind];
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091A88C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091A8B0_jp.s")

void aQMgr_actor_talk_reconf_or_normal(Quest_Manager* manager) {
    manager->subTalkState = 0;
    if (manager->choice.action == 0) {
        manager->category = 2;
        manager->choice.action = -1;
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

void aQMgr_actor_talk_root_reconf_or_normal(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        manager->categoryStart = 0x3D4;
        manager->choice.action = -1;
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

void aQMgr_actor_talk_no_or_normal(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        func_8091A660_jp();
        manager->target.freeData = NULL;
        manager->categoryStart = 0x282;
        manager->choice.action = -1;
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

void aQMgr_actor_talk_full_item_or_normal(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        if (manager->target.setData == NULL) {
            manager->categoryStart = 0x440;
        } else {
            manager->category = 8;
        }
        manager->choice.action = -1;
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

void aQMgr_actor_talk_renew_errand_or_normal(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        manager->category = 0;
        func_80919AE0_jp(manager);
        func_80919B94_jp(manager);
        manager->clearRegist(manager->registrations, 35);
        manager->registIdx = -1;
        func_8091A600_jp(manager);
        mChoice_no_b_set(mChoice_Get_base_window_p());
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        if (((QuestBase*)manager->target.freeData)->questType == 1 &&
            ((QuestBase*)manager->target.freeData)->progress == 0) {
            manager->talkStep = 26;
        } else {
            manager->talkStep = 25;
        }
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

void aQMgr_actor_talk_renew_errand_irai_end_give_item(Quest_Manager* manager) {
    manager->talkCommon(manager, 6);
    manager->talkStep = 24;
    manager->subTalkState = 0;
    manager->category = 1;
    func_8091A308_jp(manager);
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_actor_talk_renew_errand_irai_end(Quest_Manager* manager) {
    manager->subTalkState = 0;
    manager->category = 1;
    func_8091A308_jp(manager);
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_actor_talk_new_quest_or_normal(Quest_Manager* manager) {
    if (manager->choice.action == 0) {
        func_8091A660_jp();
        manager->talkStep = 8;
        manager->category = 0;
        if (manager->target.questInfo.questType == 2) {
            func_80919AE0_jp(manager);
            func_80919B94_jp(manager);
        }
        func_8091A600_jp(manager);
        mChoice_no_b_set(mChoice_Get_base_window_p());
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }
    manager->subTalkState = 0;
}

extern void sAdo_SysTrgStart(u16 id);
#define aQMgr_actor_talk_occur_quest func_8091B444_jp
void aQMgr_actor_talk_occur_quest(Quest_Manager* manager) {
    s32 action;
    if ((action = manager->choice.action) == 0) {
        QuestBase* quest;

        manager->category = 1;
        func_80919AE0_jp(manager);
        func_80919B94_jp(manager);

        quest = manager->target.freeData;

        if (quest->questType != 1 ||
            (quest->questType == 1 && quest->progress == 0)) {
            manager->talkStep = 20;
            manager->subTalkState = 8;

            if (quest->questType != 1) {
                sAdo_SysTrgStart(0x12E);
            }
        } else {
            manager->talkStep = 30;
            manager->subTalkState = 0;

            if (quest->questType == 1 && quest->questKind == 0) {
                sAdo_SysTrgStart(0x12E);
            }
        }

        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else if (action == 1) {
        func_80918A48_jp(manager);
        manager->category = 3;
        manager->subTalkState = 0;

        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);

        if (*manager->memory != NULL) {
            mNpc_AddFriendship(*manager->memory, -3);
        }
    } else if (manager->choice.action == 2) {
        func_8091A724_jp(manager);
    } else {
        manager->category = 1;
        func_80919AE0_jp(manager);
        func_80919B94_jp(manager);
        manager->subTalkState = 0;

        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    }

    func_8009E9C0_jp(mMsg_Get_base_window_p());
}


void func_8091B610_jp(Quest_Manager* manager) {
    manager->talkCommon(manager, 6);
    manager->subTalkState = 11;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    manager->category = 1;
    func_8091A308_jp(manager);
    manager->talkStep = 24;
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void func_8091B698_jp(Quest_Manager* manager) {
    if (manager->target.itemIdx != -1) {
        manager->subTalkState = 3;
        manager->talkStep = 10;
    }
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void func_8091B700_jp(Quest_Manager* manager) {
    manager->talkStep = 11;
    func_8009D510_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 1;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    func_8009E9C0_jp(mMsg_Get_base_window_p());
}

void func_8091B784_jp(Quest_Manager* manager) {
    mSM_open_submenu_new2(manager->submenu, 1, 4, manager->target.itemIdx, 0, 1);
    manager->subTalkState = 4;
    manager->talkStep = 12;
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091B7FC_jp.s")

void func_8091B90C_jp(Quest_Manager* manager) {
    manager->subTalkState = 9;
    func_8091A308_jp(manager);
    manager->talkStep = 24;
}

void func_8091B93C_jp(Quest_Manager* manager) {
    s32 action = manager->choice.action;
    if (action == 0) {
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        func_8009D510_jp(mMsg_Get_base_window_p());
        manager->subTalkState = 1;
        manager->talkStep = 21;
        manager->choice.action = -1;
        manager->category = 4;
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
        manager->subTalkState = 0;
    }
}

void func_8091B9F4_jp(Quest_Manager* manager) {
    if (manager->choice.action == 2) {
        func_8091A724_jp(manager);
    } else {
        manager->talkStep = 16;
        manager->choice.action = -1;
        manager->category = 4;
        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    }
    func_8009E9C0_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 0;
}

void aQMgr_talk_quest_open_menu(Quest_Manager* manager) {
    s32 itemIdx;
    Submenu* submenu = manager->submenu;
    itemIdx = manager->target.itemIdx;

    if (manager->target.questInfo.questType == 2) {
        switch (manager->target.questInfo.questKind) {
            case 4:
                mSM_open_submenu(submenu, 1, 8, 1);
                break;

            case 5:
                mSM_open_submenu(submenu, 1, 8, 2);
                break;

            default:
                mSM_open_submenu_new2(
                    submenu, 1, 4, itemIdx, 0, 1);
                break;
        }
    } else {
        u16 item = manager->target.item;
        s32 flag;

        if (((item & 0xF000) >> 12) == 2 &&
            ((item & 0x0F00) >> 8) == 4) {
            flag = 0;
        } else {
            flag = 1;
        }

        mSM_open_submenu_new2(
            submenu, 1, 4, itemIdx, 0, flag);
    }

    manager->talkStep = 22;
    manager->subTalkState = 4;

    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091BBBC_jp.s")

void func_8091BCB4_jp(Quest_Manager* manager) {
    manager->talkStep = 16;
    manager->subTalkState = 9;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091BCCC_jp.s")

void aQMgr_actor_talk_fin_quest_thanks(Quest_Manager* manager) {
    manager->category = 5;
    manager->talkCommon(manager, 7);
    manager->subTalkState = 0;
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008108C0/ovl__008108C0/func_8091BF94_jp.s")

void aQMgr_actor_talk_after_reward_thanks(Quest_Manager* manager) {
    manager->category = 10;
    manager->talkCommon(manager, 7);
    manager->subTalkState = 0;
    func_8091A308_jp(manager);
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_talk_quest_contest_hoka_or_normal(Quest_Manager* manager) {
    QuestRegistration* regist =
        &manager->registrations[manager->registIdx];

    if (manager->choice.action == 0) {
        QuestContest* contest;

        func_8091A660_jp();
        manager->target.freeData = NULL;

        mMsg_Set_free_str(
            mMsg_Get_base_window_p(), 12,
            ((QuestContest*)regist->questInfo)->playerId.playerName, PLAYER_NAME_LEN);

        contest = (QuestContest*)regist->questInfo;

        if (contest->base.questType == 2 &&
            contest->base.questKind == 6) {
            if (mPr_CheckCmpPersonalID(
                    &contest->playerId,
                    &common_data.privateInfo->playerId) == FALSE) {
                manager->categoryStart = aQMgr_talk_quest_get_contest_hoka_msg_no(
                    (QuestContest*)regist->questInfo,
                    ((Npc*)*manager->client)->npcInfo.animal);
            } else {
                manager->categoryStart = 0x1B05;
            }
        } else {
            manager->categoryStart = aQMgr_talk_quest_get_contest_hoka_msg_no(
                contest, ((Npc*)*manager->client)->npcInfo.animal);
            manager->target.freeData = NULL;
            func_8091A308_jp(manager);
        }

        manager->choice.action = -1;

        func_8009E9C0_jp(mMsg_Get_base_window_p());

        manager->talkCommon(manager, 2);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    } else {
        aQMgr_talk_quest_change_normal_or_hint(manager);
    }

    manager->subTalkState = 0;
}

void aQMgr_talk_quest_change_wait(Quest_Manager* manager) {
    manager->subTalkState = 0;
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
}

void aQMgr_actor_talk_finish_letter(Quest_Manager* manager) {
    QuestRegistration* registration = &manager->registrations[manager->registIdx];
    QuestContest* contest = (QuestContest*)registration->questInfo;
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 12, contest->playerId.playerName, PLAYER_NAME_LEN);
    if (mPr_CheckCmpPersonalID(&contest->playerId, &common_data.privateInfo->playerId) == TRUE) {
        manager->categoryStart = 0x1B17;
    } else {
        manager->categoryStart = 0x1B29;
    }
    manager->talkCommon(manager, 2);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    manager->talkStep = 24;
    manager->subTalkState = 0;
    manager->target.freeData = NULL;
    func_8091A308_jp(manager);
    func_8009E9C0_jp(mMsg_Get_base_window_p());
}

void func_8091C42C_jp(Quest_Manager* manager) {
    s32 step = manager->talkStep;
    s32 action = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
    mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
    manager->choice.action = action;
    D_8091C708_jp[step](manager);
    manager->talkCommon(manager, 4);
    if (manager->talkChangeType >= 3) {
        manager->talkState = 1;
    }
}
