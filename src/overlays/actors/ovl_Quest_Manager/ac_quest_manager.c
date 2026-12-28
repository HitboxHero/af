#include "ac_quest_manager.h"
#include "m_lib.h"
#include "m_name_table.h"
#include "m_choice_main.h"
extern s32 func_800BAAA4_jp(QuestBase*);
extern s32 func_800BB634_jp(s32, s32);
extern s32 func_800B5E30_jp(struct Game*);
extern QuestSetData* D_80957940_jp[];
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "../ovl_Npc/ac_npc.h"
#include "m_land.h"
#include "m_demo.h"
#include "m_msg_main.h"
extern s32 func_8009E908_jp(MessageWindow*);
extern void func_8009E9F8_jp(MessageWindow*);
#include "overlays/gamestates/ovl_play/m_play.h"

// Native linker names retained; community names confirmed against the original instructions.
#define aQMgr_actor_clear_regist func_80955344_jp
#define aQMgr_talk_common_clear_talk_info func_80955668_jp
#define aQMgr_talk_common_get_item_idx func_8095573C_jp
#define aQMgr_talk_common_set_choice_str func_80955814_jp
#define aQMgr_talk_common_get_set_data_p func_80955940_jp
#define aQMgr_actor_get_my_msg func_80955BC0_jp
#define aQMgr_talk_common_regist_set_target func_80955CA8_jp
#define aQMgr_move_own_errand_cloth func_80955F38_jp
#define aQMgr_move_own_errand_seed func_80955FA4_jp
#define aQMgr_move_own_errand_letter func_80956028_jp
#define aQMgr_actor_contest_snowman_clear func_80956278_jp
#define aQMgr_actor_check_fin_snowman func_80956314_jp
#define aQMgr_actor_contest_flower_clear func_8095639C_jp
#define aQMgr_actor_check_flower func_80956424_jp
#define aQMgr_actor_contest_insect_clear func_8095658C_jp
#define aQMgr_save_contest_flower func_80956668_jp
#define aQMgr_actor_move_talk_sub_wait func_80956760_jp
#define aQMgr_actor_move_talk_sub_demo_order_wait func_809568F0_jp
#define aQMgr_actor_move_talk_sub_npc_hand_wait_msg_wait func_80956974_jp
#define aQMgr_actor_move_talk_sub_item_wait_end func_80956A24_jp
#define aQMgr_actor_move_talk_sub_item_player_wait func_80956AC0_jp

#define aQMgr_actor_check_fin_item func_809553C0_jp
#define aQMgr_talk_common_set_npc_takeout func_80955DD8_jp
#define aQMgr_actor_check_limit_and_clear_quest func_8095619C_jp
extern Anmmem_c* D_809571A8_jp;
extern s32 D_809571B0_jp;
void func_8009D1A8_jp(Actor* actor);
extern Quest_Manager* D_809571AC_jp;
s32 func_80954E90_jp(Quest_Manager* manager);
extern Actor* D_809571A0_jp;
extern u8 D_809571A4_jp;
void func_80954F5C_jp(Actor* actor);

typedef s32 (*QuestTalkCallback)(Quest_Manager*);
typedef void (*QuestTalkCommon)(Quest_Manager*, s32);
void func_809552E8_jp(Quest_Manager* manager);
void func_80955658_jp(u16* data);
extern QuestTalkCallback D_80957A50_jp[];
void func_80956E4C_jp(Quest_Manager* manager, u8 step);
s32 func_80955D8C_jp(void);
s32 aQMgr_talk_common_set_npc_takeout(u16 item);
s32 func_80955E88_jp(void);
s32 func_8009E94C_jp(MessageWindow* window);


s32 aQMgr_actor_check_fin_item(QuestBase* questInfo, Animal_c* animal);
void aQMgr_actor_check_limit_and_clear_quest(QuestContest* contest);
s32 aQMgr_actor_check_flower(QuestContest* contest, s32 arg1, s32 arg2);
s32 func_809564F0_jp(QuestContest* contest, u8 category);
extern void (*D_80957A34_jp[])(QuestRegistration* registration);

void aQMgr_actor_ct(Actor* thisx, Game_Play* game_play);
void aQMgr_actor_dt(Actor* thisx, Game_Play* game_play);
void aQMgr_actor_move_main(Actor* thisx, Game_Play* game_play);
void aQMgr_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_event.h"
#include "m_malloc.h"
#include "m_common_data.h"

extern void (*D_80957A88_jp[])(Quest_Manager*);
extern void (*D_80957AA0_jp[])(QuestRegistration*);
extern void (*D_8095794C_jp[])(
    Quest_Manager*, QuestRegistration*);

extern void (*D_809579C4_jp[7])(
    Quest_Manager*, QuestRegistration*);

extern s32 (*D_809579E0_jp[7])(
    QuestBase*, Animal_c*);

extern s32 D_809579FC_jp[3];
// Established GameCube names retain native linker symbols.
#define aQMgr_actor_regist_quest func_80955468_jp

extern void func_80955468_jp(Quest_Manager*, s32*, QuestBase*, s32);
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
s32 aQMgr_actor_check_fin_item(QuestBase* questInfo, Animal_c* animal);
s32 func_80955408_jp(Quest_Manager* manager, s32 start);
void func_80955990_jp(Quest_Manager* manager);
void func_80955AAC_jp(Quest_Manager* manager);
void func_80955B14_jp(Quest_Manager* manager);
void func_80955B6C_jp(Quest_Manager* manager);
s32 aQMgr_actor_get_my_msg(s32 base, s32 looks);
s32 func_80955BFC_jp(QuestTarget* target, s32 category);
s32 func_80955C14_jp(Quest_Manager* manager);
s32 func_80955D4C_jp(Quest_Manager* manager);
s32 aQMgr_talk_common_set_npc_takeout(u16 item);
void func_8095613C_jp(Quest_Manager* manager, QuestRegistration* registration);
s32 func_809567C0_jp(Quest_Manager* manager);
s32 func_8095687C_jp(Quest_Manager* manager);
void func_80956B58_jp(Quest_Manager* manager);
void aQMgr_actor_move_main(Actor* thisx, Game_Play* play);
void aQMgr_actor_dt(Actor* thisx, Game_Play* play);
void aQMgr_actor_save(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Quest_Manager_Profile = {
    /* */ ACTOR_QUEST_MANAGER,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Quest_Manager),
    /* */ aQMgr_actor_ct,
    /* */ aQMgr_actor_dt,
    /* */ aQMgr_actor_move_main,
    /* */ (void*)none_proc1,
    /* */ aQMgr_actor_save,
};
#endif

void func_80954D80_jp(Actor* client) {
    Animal_c* animal;
    if (client != NULL && client->part == ACTOR_PART_NPC) {
        animal = ((Npc*)client)->npcInfo.animal;
    } else {
        animal = NULL;
    }
    if (animal != NULL) {
        PersonalID_c* id = &common_data.privateInfo->playerId;
        Anmmem_c* memory = animal->memories;
        s32 index = mNpc_GetAnimalMemoryIdx(id, memory, ANIMAL_MEMORY_NUM);
        if (index != -1) {
            memory += index;
            D_809571A8_jp = memory;
        } else {
            D_809571A8_jp = NULL;
        }
    }
}

void func_80954E0C_jp(Animal_c* animal) {
    s32 index = mNpc_GetAnimalMemoryIdx(&common_data.privateInfo->playerId, animal->memories, ANIMAL_MEMORY_NUM);

    if (index != -1) {
        mLd_SetFreeStrLandMuraName(animal->memories[index].land.name, 6);
    }
    mLd_SetFreeStrLandMuraName(animal->previousLandName, 10);
    mLd_SetFreeStrLandMuraName(animal->id.landName, 11);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80954E90_jp.s")

void func_80954F5C_jp(Actor* actor) {
    Quest_Manager* manager = D_809571AC_jp;
    Animal_c* animal = ((Npc*)actor)->npcInfo.animal;

    D_809571A0_jp = actor;
    mDemo_Set_msg_num(func_80954E90_jp(manager));
    if (animal->mood == 4) {
        animal->mood = 0;
        *(s32*)((u8*)actor + 0x804) = 0;
    }
    ((u8*)actor)[0x934] = animal->mood;
    func_80954E0C_jp(animal);
    if (animal != NULL) {
        manager->cloth = animal->cloth;
    }
    mNpc_SetTalkAnimalIdx_fdebug(&animal->id);
}

s32 func_80954FE8_jp(Actor* actor) {
    s32 result = FALSE;

    if (actor != NULL && D_809571A4_jp == 0) {
        if (!mDemo_Check(7, actor)) {
            mDemo_Request(7, actor, func_80954F5C_jp);
        } else if (!mDemo_Check_ListenAble()) {
            result = TRUE;
        }
    }
    return result;
}

s32 func_80955060_jp(Actor* actor) {
    s32 result = FALSE;

    if (actor != NULL && D_809571A4_jp == 0 && mDemo_Check(7, actor) == TRUE &&
        mDemo_Check_ListenAble() == FALSE && mDemo_Check_SpeakerAble() == TRUE && actor == D_809571A0_jp) {
        mDemo_Set_ListenAble();
        if (actor->fgName == 0xD05E) {
            if (D_809571B0_jp == TRUE) {
                D_809571A4_jp = 4;
            } else {
                D_809571A4_jp = 5;
            }
        } else {
            D_809571A4_jp = 1;
        }
        func_80954D80_jp(actor);
        func_8009D1A8_jp(actor);
        result = TRUE;
    }
    return result;
}

s32 func_80955150_jp(Actor* actor) {
    s32 result = FALSE;

    if (actor != NULL && actor == D_809571A0_jp && D_809571A4_jp == 3) {
        if (mDemo_Get_talk_actor() != actor) {
            D_809571A0_jp = NULL;
            D_809571A4_jp = 0;
            result = TRUE;
        }
    }
    return result;
}

s32 func_809551C8_jp(s32 value) {
    s32 result = 0;

    if (value >= 10 && value < 17) {
        result = 1;
    } else if (value >= 17 && value < 24) {
        result = 2;
    } else if (value >= 0 && value < 5) {
        result = 3;
    }
    return result;
}

void func_80955224_jp(Quest_Manager* manager) {
    if (*(void* volatile*)((char*)manager + 0x8B0) != NULL) {
        bzero(*(void* volatile*)((char*)manager + 0x8B0), 0x8800);
    }
    *(QuestTalkCallback*)((char*)manager + 0x8B4) = NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955264_jp.s")

void func_809552E8_jp(Quest_Manager* manager) {
    u8 state = manager->talkChangeType;
    if (state < 3) {
        manager->talkType = state;
        if ((*(s32 (**)(Quest_Manager*, s32))((char*)manager + 0x8B8))(manager, 8) == TRUE) {
            manager->talkChangeType = 3;
            manager->subTalkState = 8;
        }
    }
}

void aQMgr_actor_clear_regist(QuestRegistration* regist, s32 count) {
    for (; count != 0; count--) {
        regist->checkLimit = (void*)none_proc1;
        regist->checkFinish = NULL;
        regist->questInfo = NULL;
        regist->player = NULL;

        mNpc_ClearAnimalPersonalID(&regist->fromId);
        mNpc_ClearAnimalPersonalID(&regist->toId);

        regist->animalIdx = -1;
        regist++;
    }
}

s32 aQMgr_actor_check_fin_item(QuestBase* questInfo, UNUSED Animal_c* animal) {
    QuestContest* contest = (QuestContest*)questInfo;
    u16 requestedItem = contest->requestedItem;
    PrivateInfo* privateInfo = common_data.privateInfo;
    s32 result = FALSE;
    if (mPr_GetPossessionItemIdx(privateInfo, requestedItem) != -1) {
        result = TRUE;
    }
    return result;
}

s32 func_80955408_jp(Quest_Manager* manager, s32 start) {
    QuestRegistration* registration = &manager->registrations[start];
    s32 result = -1;
    if (manager->registCount < 35) {
        s32 i;
        for (i = start; i < 35; i++, registration++) {
            if (registration->questInfo == NULL) {
                result = i;
                break;
            }
        }
    }
    return result;
}

void aQMgr_actor_regist_quest(
    Quest_Manager* manager,
    s32* idx,
    QuestBase* quest,
    s32 animalIdx) {
    s32 kind;
    u32 type = quest->questType;

    if (type < 3) {
        *idx = func_80955408_jp(manager, *idx);

        if (*idx != -1) {
            s32 maxKind;
            kind = quest->questKind;
            maxKind = D_809579FC_jp[type];

            if (kind >= 0 && kind < maxKind) {
                Animal_c* animal;
                QuestRegistration* registration =
                    &manager->registrations[*idx];
                AnmPersonalID_c* from;
                AnmPersonalID_c* to;

                if (type == 2) {
                    QuestContest* contest =
                        (QuestContest*)quest;

                    animal = &common_data.save.animals[animalIdx];

                    registration->player = &contest->playerId;
                    registration->checkLimit =
                        D_809579C4_jp[kind];
                    registration->checkFinish =
                        D_809579E0_jp[kind];

                    from = &animal->id;
                    to = &animal->id;
                } else {
                    mQst_delivery_c* delivery =
                        (mQst_delivery_c*)quest;

                    if (type == 1) {
                        registration->checkLimit =
                            D_8095794C_jp[kind];
                    }

                    from = &delivery->sender;
                    to = &delivery->recipient;
                    registration->player =
                        &common_data.privateInfo->playerId;
                }

                mNpc_CopyAnimalPersonalID(
                    &registration->fromId, from);
                mNpc_CopyAnimalPersonalID(
                    &registration->toId, to);

                registration->questInfo = quest;

                switch (type) {
                    case 0:
                        registration->item =
                            common_data.privateInfo->
                                inventory.pockets[animalIdx];
                        break;

                    case 1:
                        registration->item =
                            ((QuestErrand*)quest)->item;
                        break;

                    case 2:
                        registration->item =
                            ((QuestContest*)quest)->requestedItem;
                        break;
                }

                registration->animalIdx = animalIdx;
                manager->registCount++;
            }
        }
    }
}

void func_80955658_jp(u16* data) {
    data[0] = 0;
    data[1] = 0;
}

s32 aQMgr_talk_common_clear_talk_info(Quest_Manager* this) {
    QuestTarget* target = &this->target;
    QuestChoice* choice = &this->choice;
    s32 i;

    *this->memory = NULL;
    this->talkStep = 0;
    this->subTalkState = 0;
    this->handoverItem = EMPTY_NO;
    this->message = 0;
    this->categoryStart = 0;
    this->category = 13;

    mQst_ClearQuestInfo(&target->questInfo);
    target->fromId = NULL;
    target->toId = NULL;
    target->itemIdx = -1;
    target->item = EMPTY_NO;
    target->rewardKind = -1;
    target->reward = EMPTY_NO;
    target->pay = 0;
    target->setData = NULL;
    target->freeDataIdx = -1;
    target->freeData = NULL;
    target->errandType = 0;

    bzero(&target->work, sizeof(target->work));

    choice->count = 0;
    choice->action = -1;

    for (i = 0; i < 4; i++) {
        choice->ids[i] = -1;
    }

    this->registIdx = -1;
    this->talkType = 0;
    this->talkChangeType = 3;

    func_80955658_jp(this->order);
    return TRUE;
}

s32 aQMgr_talk_common_get_item_idx(Quest_Manager* this) {
    s32 regist_index = this->registIdx;
    s32 index = -1;
    QuestRegistration* regist = &this->registrations[regist_index];
    QuestBase* questInfo = regist->questInfo;

    if (questInfo != NULL) {
        s32 quest_type = questInfo->questType;
        s32 quest_kind = questInfo->questKind;

        if (quest_type == 0) {
            index = regist->animalIdx;
        } else if (quest_type == 1) {
            index = ((QuestErrand*)questInfo)->pocketIdx;
        } else if (quest_type == 2) {
            u16 item = ((QuestContest*)questInfo)->requestedItem;
            PrivateInfo* private_info = common_data.privateInfo;

            switch (quest_kind) {
                case 4:
                    index = mPr_GetPossessionItemIdxItem1Category(private_info, 3);
                    break;

                case 5:
                    index = mPr_GetPossessionItemIdxItem1Category(private_info, 13);
                    break;

                default:
                    index = mPr_GetPossessionItemIdx(private_info, item);
                    break;
            }
        }
    }

    return index;
}

s32 aQMgr_talk_common_set_choice_str(Quest_Manager* this) {
    QuestChoice* choice_p = &this->choice;
    char str[4][10];
    char* str_p_tbl[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        str_p_tbl[i] = NULL;
    }

    for (i = 0; i < choice_p->count; i++) {
        if (i >= 4) {
            break;
        }

        mChoice_Load_ChoseStringFromRom((s32)mChoice_Get_base_window_p(), str[i], choice_p->ids[i], NULL);
        str_p_tbl[i] = str[i];
    }

    mChoice_Set_choice_data(mChoice_Get_base_window_p(), str_p_tbl[0], 10, str_p_tbl[1],
                            10, str_p_tbl[2], 10, str_p_tbl[3],
                            10);
    return TRUE;
}

s32 aQMgr_talk_common_get_set_data_p(Quest_Manager* this) {
    QuestTarget* target = &this->target;
    QuestBase* questInfo = &target->questInfo;
    QuestSetData* set_data = NULL;

    if (target != NULL) {
        s32 quest_type = questInfo->questType;
        s32 quest_kind = questInfo->questKind;

        QuestSetData* temp = D_80957940_jp[quest_type];
        set_data = &temp[quest_kind];
    }

    this->target.setData = set_data;
    return TRUE;
}

void func_80955990_jp(Quest_Manager* manager) {
    mQst_delivery_c* delivery = common_data.privateInfo->deliveries;
    QuestErrand* errand = common_data.privateInfo->errands;
    Animal_c* animal = common_data.save.animals;
    s32 idx = 0;
    s32 i;
    for (i = 0; i < 15; i++, delivery++) {
        if (idx == -1) {
            break;
        }
        func_80955468_jp(manager, &idx, &delivery->base, i);
    }
    for (i = 0; i < 5; i++, errand++) {
        if (idx == -1) {
            break;
        }
        func_80955468_jp(manager, &idx, &errand->base, i);
    }
    for (i = 0; i < 15; i++, animal++) {
        if (idx == -1) {
            break;
        }
        func_80955468_jp(manager, &idx, &animal->contestQuest.base, i);
    }
}

void func_80955AAC_jp(Quest_Manager* manager) {
    QuestRegistration* registration = manager->registrations;
    s32 i;
    for (i = 35; i != 0; i--, registration++) {
        if (registration->questInfo != NULL && registration->checkLimit != NULL) {
            registration->checkLimit(manager, registration);
        }
    }
}

void func_80955B14_jp(Quest_Manager* manager) {
    func_80955990_jp(manager);
    func_80955AAC_jp(manager);
    manager->clearRegist(manager->registrations, 35);
    manager->registIdx = -1;
    manager->registCount = 0;
    mNpc_TalkInfoMove();
}

void func_80955B6C_jp(Quest_Manager* manager) {
    func_80955990_jp(manager);
    func_80955AAC_jp(manager);
    manager->clearRegist(manager->registrations, 35);
    manager->registIdx = -1;
    manager->registCount = 0;
}

s32 aQMgr_actor_get_my_msg(s32 base_msg, s32 looks) {
    s32 sp18 = base_msg + looks * 3;

    sp18 = sp18 + mQst_GetRandom(3);
    return sp18;
}

s32 func_80955BFC_jp(QuestTarget* target, s32 category) {
    QuestSetData* data = target->setData;
    return data->messageStart[category];
}

s32 func_80955C14_jp(Quest_Manager* manager) {
    s32 base, msg;
    if (manager->category != 13) {
        manager->categoryStart = func_80955BFC_jp(&manager->target, manager->category);
    }
    base = manager->categoryStart;
    if (base != 15 && base != 0) {
        s32 looks = mNpc_GetNpcLooks(*manager->client);
        msg = aQMgr_actor_get_my_msg(base, looks);
    } else {
        msg = base;
    }
    manager->message = msg;
    manager->category = 13;
    manager->categoryStart = 0;
    return TRUE;
}

s32 aQMgr_talk_common_regist_set_target(Quest_Manager* this) {
    QuestTarget* target = &this->target;
    s32 regist_index = this->registIdx;
    QuestRegistration* regist = &this->registrations[regist_index];
    QuestBase* src_info = regist->questInfo;

    target->questInfo.questType = src_info->questType;
    target->questInfo.questKind = src_info->questKind;

    this->talkCommon(this, 5);

    target->item = regist->item;
    target->toId = &regist->toId;
    target->fromId = &regist->fromId;

    return TRUE;
}

s32 func_80955D4C_jp(Quest_Manager* manager) {
    manager->talkState = 0;
    manager->talkChangeType = 2;
    manager->talkStep = 0;
    manager->choice.action = -1;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    return TRUE;
}

s32 func_80955D8C_jp(void) {
    s32 result = FALSE;
    if ((*(const u8**)((char*)&common_data + 0x10094))[0xC] == 2) {
        mDemo_Set_OrderValue(4, 1, 3);
        result = TRUE;
    }
    return result;
}

s32 aQMgr_talk_common_set_npc_takeout(u16 item) {
    mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 1, 2);
    mDemo_Set_OrderValue(DEMO_ORDER_NPC1, 0, item);
    mDemo_Set_OrderValue(DEMO_ORDER_NPC1, 1, 7);
    mDemo_Set_OrderValue(DEMO_ORDER_NPC1, 2, 0);
    return TRUE;
}

s32 func_80955E38_jp(Quest_Manager* manager) {
    aQMgr_talk_common_set_npc_takeout(manager->target.item);
    return TRUE;
}

s32 func_80955E60_jp(Quest_Manager* manager) {
    aQMgr_talk_common_set_npc_takeout(manager->target.reward);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955E88_jp.s")

extern QuestTalkCallback D_80957A0C_jp[];

s32 func_80955F08_jp(Quest_Manager* manager, s32 index) {
    return D_80957A0C_jp[index](manager);
}

void aQMgr_move_own_errand_cloth(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    u16 player_cloth = common_data.privateInfo->cloth.item;
    QuestErrand* errand = (QuestErrand*)regist->questInfo;
    u16 cloth = errand->item;

    switch (errand->base.progress) {
        case 2:
            if (cloth == player_cloth) {
                errand->base.progress = 0;
            }
            break;

        case 0:
            if (cloth != player_cloth) {
                errand->base.progress = 2;
            }
            break;
    }
}

void aQMgr_move_own_errand_seed(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    u16* item_p = &common_data.privateInfo->inventory.pockets[0];
    QuestErrand* errand = (QuestErrand*)regist->questInfo;

    if (errand->base.progress == 2) {
        s32 i;

        for (i = 0; i < 15; i++, item_p++) {
            if (GET_NAME_ITEM_TYPE(*item_p) == 2 && GET_NAME_ITEM_CATEGORY(*item_p) == 9) {
                break;
            }
        }

        if (i >= 15) {
            errand->base.progress = 0;
        }
    }
}

void aQMgr_move_own_errand_letter(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    QuestErrand* errand = (QuestErrand*)regist->questInfo;
    PrivateInfo* private_info = common_data.privateInfo;
    Animal_c* animal = common_data.save.animals;
    s32 i;
    Anmmem_c* memory;
    s32 idx;

    if ((errand->base.progress == 2) || (errand->base.progress == 3)) {
        for (i = 0; i < 15; i++, animal++) {
            if (mNpc_CheckCmpAnimalPersonalID(&errand->recipient, &animal->id) == TRUE) {
                memory = animal->memories;
                idx = mNpc_GetAnimalMemoryIdx(&private_info->playerId, memory, ANIMAL_MEMORY_NUM);

                if (idx != -1) {
                    memory += idx;
                    if (memory->letterInfo.exists == TRUE) {
                        errand->base.progress = 0;
                        break;
                    }
                }
            }
        }
    }
}

void func_8095613C_jp(Quest_Manager* manager, QuestRegistration* registration) {
    QuestBase* quest = registration->questInfo;
    if (quest->progress == 2 && mNpc_CheckFriendAllAnimal(&common_data.privateInfo->playerId) == TRUE) {
        quest->progress = 0;
    }
}

void aQMgr_actor_check_limit_and_clear_quest(QuestContest* contest) {
    if (func_800BAAA4_jp(&contest->base) == TRUE) {
        mQst_ClearContest(contest);
    }
}

void func_809561D4_jp(UNUSED Quest_Manager* manager, QuestRegistration* registration) {
    aQMgr_actor_check_limit_and_clear_quest((QuestContest*)registration->questInfo);
}

s32 func_809561F8_jp(QuestContest* contest, Animal_c* animal) {
    QuestBase* base = &contest->base;
    s32 result = FALSE;
    if (base->progress == TRUE) {
        if (aQMgr_actor_check_fin_item(base, animal) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

s32 func_80956248_jp(QuestContest* contest, s32 unused) {
    s32 result = FALSE;

    if (contest->base.progress == TRUE) {
        result = TRUE;
    }
    return result;
}

void aQMgr_actor_contest_snowman_clear(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    lbRTC_time_c* rtc_time = &common_data.time.rtcTime;

    if (regist != NULL) {
        if (regist->questInfo != NULL) {
            QuestBase* questInfo = regist->questInfo;

            if (((rtc_time->month == lbRTC_FEBRUARY) && (rtc_time->day >= 18)) ||
                ((rtc_time->month >= lbRTC_MARCH) && (rtc_time->month <= lbRTC_NOVEMBER)) ||
                ((rtc_time->month == lbRTC_DECEMBER) && (rtc_time->day < 25)) ||
                (func_800BAAA4_jp(questInfo) == TRUE)) {
                mQst_ClearContest((QuestContest*)questInfo);
            }
        }
    }
}

s32 aQMgr_actor_check_fin_snowman(QuestBase* questInfo, Animal_c* animal) {
    QuestContest* contest = (QuestContest*)questInfo;
    s32 ret = FALSE;

    if ((animal != NULL) && (questInfo != NULL)) {
        if (questInfo->progress == 1) {
            if ((mPr_NullCheckPersonalID(&contest->playerId) == FALSE) &&
                (mPr_CheckCmpPersonalID(&contest->playerId, &common_data.privateInfo->playerId) == TRUE)) {
                ret = TRUE;
            }
        }
    }

    return ret;
}

void aQMgr_actor_contest_flower_clear(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    lbRTC_time_c* rtc_time = &common_data.time.rtcTime;

    if (regist != NULL) {
        if (regist->questInfo != NULL) {
            QuestBase* questInfo = regist->questInfo;

            if ((rtc_time->month == lbRTC_JANUARY) || ((rtc_time->month == lbRTC_FEBRUARY) && (rtc_time->day < 25)) ||
                (rtc_time->month >= lbRTC_SEPTEMBER) || (func_800BAAA4_jp(questInfo) == TRUE)) {
                mQst_ClearContest((QuestContest*)questInfo);
            }
        }
    }
}

s32 aQMgr_actor_check_flower(QuestContest* contest, s32 bx, s32 bz) {
    s32 flower_num;
    s32 ret = FALSE;

    flower_num = func_800BB634_jp(bx, bz);

    if (contest->base.progress == 1) {
        if (flower_num >= contest->requiredCount) {
            if ((mPr_NullCheckPersonalID(&contest->playerId) == TRUE) ||
                (mPr_CheckCmpPersonalID(&contest->playerId, &common_data.privateInfo->playerId) == TRUE)) {
                ret = TRUE;
            }
        } else {
            mPr_ClearPersonalID(&contest->playerId);
        }
    }
    return ret;
}

s32 func_809564C8_jp(QuestContest* contest, Animal_c* animal) {
    return aQMgr_actor_check_flower(contest, animal->homeInfo.blockX, animal->homeInfo.blockZ);
}

s32 func_809564F0_jp(QuestContest* contest, u8 category) {
    s32 result = FALSE;

    if (contest->base.progress == TRUE && mPr_NullCheckPersonalID(&contest->playerId) == TRUE &&
        mPr_GetPossessionItemIdxItem1Category(common_data.privateInfo, category) != -1) {
        result = TRUE;
    }
    return result;
}

s32 func_80956568_jp(QuestContest* contest, s32 unused) {
    return func_809564F0_jp(contest, 3);
}

void aQMgr_actor_contest_insect_clear(UNUSED Quest_Manager* this, QuestRegistration* regist) {
    lbRTC_time_c* rtc_time = &common_data.time.rtcTime;

    if (regist != NULL) {
        if (regist->questInfo != NULL) {
            QuestBase* questInfo = regist->questInfo;

            if ((rtc_time->month < lbRTC_MARCH) || ((rtc_time->month == lbRTC_NOVEMBER) && (rtc_time->day > 28)) ||
                (rtc_time->month == lbRTC_DECEMBER) || (func_800BAAA4_jp(questInfo) == TRUE)) {
                mQst_ClearContest((QuestContest*)questInfo);
            }
        }
    }
}

s32 func_80956614_jp(QuestContest* contest, s32 unused) {
    return func_809564F0_jp(contest, 13);
}

s32 func_80956638_jp(QuestContest* contest, s32 unused) {
    s32 result = FALSE;

    if (contest->base.progress == TRUE) {
        result = TRUE;
    }
    return result;
}

void aQMgr_save_contest_flower(QuestRegistration* regist) {
    QuestContest* contest = (QuestContest*)regist->questInfo;
    Animal_c* animal = common_data.save.animals;
    Anmhome_c* home = &animal[regist->animalIdx].homeInfo;

    if (aQMgr_actor_check_flower(contest, home->blockX, home->blockZ) == TRUE) {
        mPr_ClearPersonalID(&contest->playerId);
        mPr_CopyPersonalID(&contest->playerId, &common_data.privateInfo->playerId);
    }
}

void func_809566F4_jp(QuestRegistration* registration) {
    s32 kind = registration->questInfo->questKind;
    (*D_80957A34_jp[kind])(registration);
}

void func_80956730_jp(void* state) {
    bzero(state, 12);
}

s32 func_80956750_jp(Quest_Manager* manager) {
    return TRUE;
}

s32 aQMgr_actor_move_talk_sub_wait(Quest_Manager* this) {
    s32* wait_info = this->waitFlags;
    s32 ret = FALSE;

    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        if (wait_info[2] == FALSE) {
            wait_info[2] = TRUE;
            ret = TRUE;
        }
    } else {
        wait_info[2] = FALSE;
    }

    return ret;
}

s32 func_809567C0_jp(Quest_Manager* manager) {
    s32 result = FALSE;
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        result = TRUE;
    }
    return result;
}

s32 func_80956800_jp(Quest_Manager* manager) {
    s32 result = FALSE;
    if (mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == TRUE) {
        result = TRUE;
    }
    return result;
}

s32 func_80956840_jp(Quest_Manager* manager) {
    s32 result = FALSE;
    if (func_8009E94C_jp(mMsg_Get_base_window_p()) == FALSE) {
        result = TRUE;
    }
    return result;
}

s32 func_8095687C_jp(Quest_Manager* manager) {
    Submenu* submenu = manager->submenu;
    s32 result = FALSE;
    if (submenu->unk_DC == 0) {
        manager->handoverItem = submenu->unk_E0;
        result = TRUE;
    }
    return result;
}

void func_809568A8_jp(Quest_Manager* manager) {
    func_80955D8C_jp();
}

void func_809568CC_jp(Quest_Manager* manager) {
    func_80955E88_jp();
}

s32 aQMgr_actor_move_talk_sub_demo_order_wait(Quest_Manager* this) {
    UNUSED s32 pad; // Required by original IDO frame; removal tested and changes output.
    s32 i;
    s32 ret = FALSE;
    u16* order = this->order;

    for (i = 0; i < DEMO_ORDER_VALUE_MAX; i++) {
        u16 value = mDemo_Get_OrderValue(DEMO_ORDER_QUEST, i);

        if (value != 0) {
            order[0] = i;
            order[1] = value;
            mDemo_Set_OrderValue(DEMO_ORDER_QUEST, i, 0);
            ret = TRUE;
            break;
        }
    }

    return ret;
}

s32 aQMgr_actor_move_talk_sub_npc_hand_wait_msg_wait(Quest_Manager* this) {
    s32* wait_info = this->waitFlags;
    s32 ret = FALSE;

    if (wait_info[0] == FALSE) {
        wait_info[0] = func_80955D8C_jp();
        func_8009E9E8_jp(mMsg_Get_base_window_p());
    }

    if (wait_info[1] == FALSE) {
        if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
            wait_info[1] = TRUE;
        }
    }

    if ((wait_info[0] == TRUE) && (wait_info[1] == TRUE)) {
        wait_info[0] = FALSE;
        wait_info[1] = FALSE;
        ret = TRUE;
    }

    return ret;
}

s32 aQMgr_actor_move_talk_sub_item_wait_end(Quest_Manager* this) {
    s32* wait_info = this->waitFlags;
    s32 ret = FALSE;

    if (wait_info[0] == FALSE) {
        wait_info[0] = func_80955D8C_jp();
    }

    if (wait_info[0] == TRUE) {
        wait_info[1] = func_80955E88_jp();
    }

    if ((wait_info[0] == TRUE) && (wait_info[1] == TRUE)) {
        wait_info[0] = FALSE;
        wait_info[1] = FALSE;
        ret = TRUE;
    }

    return ret;
}

s32 aQMgr_actor_move_talk_sub_item_player_wait(Quest_Manager* this) {
    UNUSED s32 pad; // Required by original IDO frame; removal tested and changes output.
    s32* wait_info = this->waitFlags;
    s32 ret = FALSE;

    if (wait_info[0] == FALSE) {
        wait_info[0] = func_80955E88_jp();
    }

    func_8009E9E8_jp(mMsg_Get_base_window_p());

    if ((wait_info[0] == TRUE) && (func_800B5E30_jp(gamePT) == FALSE)) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        ret = TRUE;
        wait_info[0] = FALSE;
    }

    return ret;
}

void func_80956B58_jp(Quest_Manager* manager) {
    u32 event = common_data.playerNumber + 0x20000012U;
    func_80955990_jp(manager);
    func_80956730_jp(manager->waitFlags);
    if (mLd_PlayerManKindCheck() == 0 && func_8007D318_jp(event) == TRUE) {
        manager->talkType = 0;
    } else if (mEv_CheckFirstJob() == TRUE) {
        manager->talkType = 1;
    } else {
        manager->talkType = 0;
    }
    *manager->mode = 2;
    manager->talkCommon(manager, 8);
}

s32 func_80956C10_jp(Quest_Manager* manager) {
    QuestTalkCallback callback = *(QuestTalkCallback*)((char*)manager + 0x8B4);
    s32 result = FALSE;
    if (callback != NULL) {
        callback(manager);
        result = TRUE;
    }
    return result;
}

s32 func_80956C48_jp(Quest_Manager* manager) {
    s32 index = manager->subTalkState;
    s32 result = D_80957A50_jp[index](manager);
    if (result == TRUE) {
        manager->talkState = 0;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956C98_jp.s")

void func_80956E4C_jp(Quest_Manager* manager, u8 step) {
    func_80956730_jp(manager->waitFlags);
    *manager->mode = 2;
    manager->talkStep = step;
    manager->talkType = 2;
    (*(QuestTalkCommon*)((char*)manager + 0x8B8))(manager, 8);
    func_80956C10_jp(manager);
}

void func_80956EA8_jp(Quest_Manager* manager) {
    func_80956E4C_jp(manager, 8);
}

void func_80956EC8_jp(Quest_Manager* manager) {
    func_80956E4C_jp(manager, 9);
}

void aQMgr_actor_move_main(Actor* thisx, Game_Play* play) {
    Quest_Manager* manager = (Quest_Manager*)thisx;
    u8 mode = *manager->mode;
    if (mEv_CheckTitleDemo() <= 0) {
        D_80957A88_jp[mode](manager);
    }
}

typedef struct QuestClipNative {
    s32 (*talkRequest)(Actor*);
    s32 (*talkStart)(Actor*);
    s32 (*talkCheck)(Actor*);
} QuestClipNative;

void aQMgr_actor_ct(Actor* thisx, Game_Play* play) {
    Quest_Manager* manager = (Quest_Manager*)thisx;

    if (common_data.clip.unk_06C == NULL) {
        common_data.clip.unk_06C =
            zelda_malloc(sizeof(QuestClipNative));
    }

    ((QuestClipNative*)common_data.clip.unk_06C)->talkRequest =
        func_80954FE8_jp;
    ((QuestClipNative*)common_data.clip.unk_06C)->talkStart =
        func_80955060_jp;
    ((QuestClipNative*)common_data.clip.unk_06C)->talkCheck =
        func_80955150_jp;

    manager->client = &D_809571A0_jp;
    manager->memory = &D_809571A8_jp;
    manager->submenu = &play->submenu;
    manager->mode = &D_809571A4_jp;
    manager->talkState = 0;
    manager->subTalkState = 0;

    aQMgr_talk_common_clear_talk_info(manager);
    aQMgr_actor_clear_regist(manager->registrations, 35);
    manager->registIdx = -1;
    manager->registCount = 0;
    func_80955990_jp(manager);

    manager->talkCommon = func_80955F08_jp;
    manager->clearRegist = aQMgr_actor_clear_regist;
    manager->registerQuest = aQMgr_actor_regist_quest;
    manager->getTimeKind = func_809551C8_jp;

    bzero(manager->unk8CC, 5);

    if (!mEv_CheckTitleDemo() ||
        common_data.save.sceneNo != 0x21) {
        manager->overlay = zelda_malloc(0x8800);
    } else {
        manager->overlay = NULL;
    }

    func_80955224_jp(manager);
    func_80956730_jp(manager->waitFlags);
    D_809571AC_jp = manager;
}

void aQMgr_actor_dt(Actor* thisx, Game_Play* play) {
    Quest_Manager* manager = (Quest_Manager*)thisx;
    if (common_data.clip.unk_06C != NULL) {
        zelda_free(common_data.clip.unk_06C);
        common_data.clip.unk_06C = NULL;
    }
    if (manager->overlay != NULL) {
        zelda_free(manager->overlay);
    }
}

void aQMgr_actor_save(Actor* thisx, Game_Play* play) {
    Quest_Manager* manager = (Quest_Manager*)thisx;
    QuestRegistration* registration = manager->registrations;
    s32 i;
    func_80955990_jp(manager);
    for (i = 0; i < 35; i++, registration++) {
        if (registration->questInfo != NULL) {
            s32 type = registration->questInfo->questType;
            if (type >= 0 && type < 3) D_80957AA0_jp[type](registration);
        }
    }
}
