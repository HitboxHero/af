#include "ac_quest_manager.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "../ovl_Npc/ac_npc.h"
#include "m_land.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "overlays/gamestates/ovl_play/m_play.h"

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
s32 func_80955DD8_jp(u16 messageId, Quest_Manager* manager);
s32 func_80955E88_jp(void);
s32 func_8009E94C_jp(MessageWindow* window);


s32 func_809553C0_jp(QuestContest* contest);
s32 func_8095619C_jp(QuestContest* contest);
s32 func_80956424_jp(QuestContest* contest, s32 arg1, s32 arg2);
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
extern void func_80955468_jp(Quest_Manager*, s32*, QuestBase*, s32);
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
s32 func_809553C0_jp(QuestContest* contest);
s32 func_80955408_jp(Quest_Manager* manager, s32 start);
void func_80955990_jp(Quest_Manager* manager);
void func_80955AAC_jp(Quest_Manager* manager);
void func_80955B14_jp(Quest_Manager* manager);
void func_80955B6C_jp(Quest_Manager* manager);
s32 func_80955BC0_jp(s32 base, s32 looks);
s32 func_80955BFC_jp(QuestTarget* target, s32 category);
s32 func_80955C14_jp(Quest_Manager* manager);
s32 func_80955D4C_jp(Quest_Manager* manager);
s32 func_80955DD8_jp(u16 messageId, Quest_Manager* manager);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955344_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_809553C0_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955468_jp.s")

void func_80955658_jp(u16* data) {
    data[0] = 0;
    data[1] = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955668_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_8095573C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955814_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955940_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955BC0_jp.s")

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
        msg = func_80955BC0_jp(base, looks);
    } else {
        msg = base;
    }
    manager->message = msg;
    manager->category = 13;
    manager->categoryStart = 0;
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955CA8_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955DD8_jp.s")

s32 func_80955E38_jp(Quest_Manager* manager) {
    func_80955DD8_jp(manager->target.item, manager);
    return TRUE;
}

s32 func_80955E60_jp(Quest_Manager* manager) {
    func_80955DD8_jp(manager->target.reward, manager);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955E88_jp.s")

extern QuestTalkCallback D_80957A0C_jp[];

s32 func_80955F08_jp(Quest_Manager* manager, s32 index) {
    return D_80957A0C_jp[index](manager);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955F38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80955FA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956028_jp.s")

void func_8095613C_jp(Quest_Manager* manager, QuestRegistration* registration) {
    QuestBase* quest = registration->questInfo;
    if (quest->progress == 2 && mNpc_CheckFriendAllAnimal(&common_data.privateInfo->playerId) == TRUE) {
        quest->progress = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_8095619C_jp.s")

s32 func_809561D4_jp(Quest_Manager* manager, QuestRegistration* registration) {
    return func_8095619C_jp((QuestContest*)registration->questInfo);
}

s32 func_809561F8_jp(QuestContest* contest) {
    s32 unused;
    s32 result = FALSE;
    if (contest->base.progress == TRUE) {
        if (func_809553C0_jp(contest) == TRUE) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956278_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956314_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_8095639C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956424_jp.s")

s32 func_809564C8_jp(QuestContest* contest, Animal_c* animal) {
    return func_80956424_jp(contest, animal->homeInfo.blockX, animal->homeInfo.blockZ);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_8095658C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956668_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956760_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_809568F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956974_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956A24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/func_80956AC0_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Quest_Manager/ac_quest_manager/aQMgr_actor_ct.s")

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
