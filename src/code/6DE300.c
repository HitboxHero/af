#include "global.h"
#include "libu64/gfxprint.h"
#include "m_quest.h"
#include "m_common_data.h"
#include "m_private.h"
#include "m_npc.h"
#include "m_item_name.h"
#include "m_msg_main.h"
#include "m_lib.h"
#include "libc64/qrand.h"

#include "6E3240.h"
#include "m_field_info.h"
#include "m_handbill.h"
#include "m_house.h"
#include "m_mail.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"

// Established GameCube names retain native linker symbols.
#define mQst_CheckFirstJobQuestbyItemIdx func_800BBD00_jp
#define mQst_GetOccuredDeliveryIdx func_800BABE8_jp
#define mQst_GetMailRank func_800BBAB0_jp
#define mQst_BackSnowman func_800BC830_jp
#define mQst_CopyErrand func_800BA8F4_jp
#define mQst_GetPresent func_800BB740_jp
#define mQst_GetGoods_common func_800BC454_jp
#define mQst_GetRemailData func_800BB86C_jp
#define mQst_SendRemail func_800BB990_jp
#define mQst_NextSnowman func_800BC724_jp

struct NpcDemoRequestView;
typedef s32 (*NpcForceCallRequest)(struct NpcDemoRequestView*, s32);

typedef enum QuestType {
    mQst_QUEST_TYPE_DELIVERY,
    mQst_QUEST_TYPE_ERRAND,
    mQst_QUEST_TYPE_CONTEST,
    mQst_QUEST_TYPE_NONE
} QuestType;

typedef enum QuestErrandType {
    mQst_ERRAND_TYPE_NONE,
    mQst_ERRAND_TYPE_CHAIN,
    mQst_ERRAND_TYPE_FIRST_JOB
} QuestErrandType;

typedef enum QuestErrandKind {
    mQst_ERRAND_REQUEST,
    mQst_ERRAND_REQUEST_CONTINUE,
    mQst_ERRAND_REQUEST_FINAL,
    mQst_ERRAND_FIRSTJOB_CHANGE_CLOTH,
    mQst_ERRAND_FIRSTJOB_PLANT_FLOWER,
    mQst_ERRAND_FIRSTJOB_DELIVER_FTR,
    mQst_ERRAND_FIRSTJOB_SEND_LETTER,
    mQst_ERRAND_FIRSTJOB_DELIVER_CARPET,
    mQst_ERRAND_FIRSTJOB_DELIVER_AXE,
    mQst_ERRAND_FIRSTJOB_POST_NOTICE,
    mQst_ERRAND_FIRSTJOB_SEND_LETTER2,
    mQst_ERRAND_FIRSTJOB_DELIVER_AXE2,
    mQst_ERRAND_FIRSTJOB_INTRODUCTIONS,
    mQst_ERRAND_FIRSTJOB_OPEN,
    mQst_ERRAND_FIRSTJOB_START
} QuestErrandKind;

typedef struct QuestGrab {
    /* 0x00 */ u16 item;
    /* 0x04 */ s32 pocketIdx;
    /* 0x08 */ s32 type;
    /* 0x0C */ mQst_delivery_c delivery;
} QuestGrab; // size = 0x30

extern QuestGrab B_80144620_jp;
u16 func_800BB740_jp(s32);
u8 func_800BBAB0_jp(u8*, u16);
s32 func_800BAC84_jp(s32);
s32 func_800BAAA4_jp(QuestBase*);
s32 func_800BADBC_jp(s32);

void func_800BA7E8_jp(QuestBase*, QuestBase*);
void func_800BA8A0_jp(mQst_delivery_c*, mQst_delivery_c*);
s32 func_800BAA7C_jp(QuestBase*);
s32 func_800BACEC_jp(s32);
s32 func_800BBCBC_jp(QuestErrand*);
void func_800BC064_jp(QuestErrand*, AnmPersonalID_c*, s32);
void func_800BC28C_jp(QuestErrand*, AnmPersonalID_c*, u16, s32, s32);
s32 func_8008B66C_jp(s32, s32, u16, u16);

typedef char QuestBase_size_check[(sizeof(QuestBase) == 0xC) ? 1 : -1];
typedef char QuestDelivery_size_check[(sizeof(mQst_delivery_c) == 0x24) ? 1 : -1];
typedef char QuestErrand_size_check[(sizeof(QuestErrand) == 0x50) ? 1 : -1];
typedef char QuestErrand_info_offset[(offsetof(QuestErrand, info) == 0x28) ? 1 : -1];
typedef char QuestContest_size_check[(sizeof(QuestContest) == 0x24) ? 1 : -1];
typedef char QuestContest_type_offset[(offsetof(QuestContest, type) == 0x1E) ? 1 : -1];
typedef char QuestGrab_size_check[(sizeof(QuestGrab) == 0x30) ? 1 : -1];
typedef char QuestPrivate_errands_offset[(offsetof(PrivateInfo, errands) == 0x25C) ? 1 : -1];
typedef char QuestPrivate_equipment_offset[(offsetof(PrivateInfo, equipment) == 0x3EC) ? 1 : -1];


void mQst_ClearQuestInfo(QuestBase* quest) {
    bzero(quest, sizeof(*quest));
    quest->questType = mQst_QUEST_TYPE_NONE;
}

void mQst_ClearDelivery(mQst_delivery_c* delivery, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        mQst_ClearQuestInfo(&delivery->base);
        mNpc_ClearAnimalPersonalID(&delivery->recipient);
        mNpc_ClearAnimalPersonalID(&delivery->sender);
        delivery++;
    }
}

void mQst_ClearErrand(QuestErrand* errand, s32 count) {
    s32 i;
    for (i = 0; i < count; i++, errand++) {
        mQst_ClearQuestInfo(&errand->base);
        mNpc_ClearAnimalPersonalID(&errand->recipient);
        mNpc_ClearAnimalPersonalID(&errand->sender);
        errand->item = 0;
        errand->pocketIdx = -1;
        errand->errandType = mQst_ERRAND_TYPE_NONE;
        bzero(&errand->info, sizeof(ErrandInfo));
    }
}

void mQst_ClearContest(QuestContest* contest) {
    mQst_ClearQuestInfo(&contest->base);
    contest->requestedItem = 0;
    mPr_ClearPersonalID(&contest->playerId);
    contest->type = mQst_QUEST_TYPE_NONE;
    bzero(&contest->requiredCount, 4);
}

void mQst_ClearNotSaveQuest(mQst_not_saved_c* quest) {
    bzero(quest, sizeof(*quest));
}

/* GameCube mQst_CopyQuestInfo */
void func_800BA7E8_jp(QuestBase* dst, QuestBase* src) {
    dst->questType = src->questType;
    dst->questKind = src->questKind;
    dst->timeLimitEnabled = src->timeLimitEnabled;
    dst->progress = src->progress;
    dst->giveReward = src->giveReward;
    lbRTC_TimeCopy(&dst->timeLimit, &src->timeLimit);
}

/* GameCube mQst_CopyDelivery */
void func_800BA8A0_jp(mQst_delivery_c* dst, mQst_delivery_c* src) {
    func_800BA7E8_jp(&dst->base, &src->base);
    mNpc_CopyAnimalPersonalID(&dst->recipient, &src->recipient);
    mNpc_CopyAnimalPersonalID(&dst->sender, &src->sender);
}

void mQst_CopyErrand(QuestErrand* dst, QuestErrand* src) {
    u8* infoSrc = (u8*)&src->info;
    u8* infoDst = (u8*)&dst->info;
    s32 size = sizeof(ErrandInfo);
    s32 i;
    func_800BA7E8_jp(&dst->base, &src->base);
    mNpc_CopyAnimalPersonalID(&dst->recipient, &src->recipient);
    mNpc_CopyAnimalPersonalID(&dst->sender, &src->sender);
    dst->item = src->item;
    dst->pocketIdx = src->pocketIdx;
    dst->errandType = src->errandType;
    for (i = 0; i < size; i++) {
        *infoDst = *infoSrc;
        infoSrc++;
        infoDst++;
    }
}

/* Native contest copy */
void func_800BAA10_jp(QuestContest* dst, QuestContest* src) {
    func_800BA7E8_jp(&dst->base, &src->base);
    dst->requestedItem = src->requestedItem;
    mPr_CopyPersonalID(&dst->playerId, &src->playerId);
    dst->type = src->type;
    mem_copy(&dst->requiredCount, &src->requiredCount, 4);
}

/* GameCube mQst_CheckFreeQuest */
s32 func_800BAA7C_jp(QuestBase* quest) {
    s32 result = FALSE;
    if (quest->questType == mQst_QUEST_TYPE_NONE) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BAAA4_jp.s")

s32 mQst_GetOccuredDeliveryIdx(s32 kind) {
    s32 result = -1;
    s32 i;
    mQst_delivery_c* delivery = common_data.privateInfo->deliveries;
    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
        if (func_800BAA7C_jp(&delivery->base) == FALSE &&
            delivery->base.questType == mQst_QUEST_TYPE_DELIVERY &&
            (u32)delivery->base.questKind == kind) {
            result = i;
            break;
        }
        delivery++;
    }
    return result;
}

/* GameCube mQst_GetDeliveryIdxbyItemIdx */
s32 func_800BAC84_jp(s32 idx) {
    s32 result = -1;
    if (idx >= 0 && idx < mPr_POCKETS_SLOT_COUNT) {
        mQst_delivery_c* d = &common_data.privateInfo->deliveries[idx];
        if (!func_800BAA7C_jp(&d->base)) {
            result = idx;
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BACEC_jp.s")

/* GameCube mQst_ClearQuestbyPossessionIdx */
s32 func_800BADBC_jp(s32 idx) {
    s32 result = FALSE;
    if (idx >= 0 && idx < mPr_POCKETS_SLOT_COUNT) {
        if (func_800BAC84_jp(idx) != -1) {
            mQst_ClearDelivery(&common_data.privateInfo->deliveries[idx], 1);
            result = TRUE;
        } else {
            s32 i = func_800BACEC_jp(idx);
            if (i != -1) {
                mQst_ClearErrand(&common_data.privateInfo->errands[i], 1);
                result = TRUE;
            }
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BAE78_jp.s")

s32 mQst_CheckLimitbyPossessionIdx(s32 idx) {
    s32 result = FALSE;
    if (idx >= 0 && idx < mPr_POCKETS_SLOT_COUNT) {
        mQst_delivery_c* delivery = &common_data.privateInfo->deliveries[idx];
        QuestErrand* errand = common_data.privateInfo->errands;
        u16 item = common_data.privateInfo->inventory.pockets[idx];
        if (item != 0) {
            if (func_800BAA7C_jp(&delivery->base) == FALSE && func_800BAAA4_jp(&delivery->base) == TRUE) {
                result = TRUE;
            }
            if (result == FALSE) {
                s32 i;
                for (i = 0; i < mPr_ERRAND_QUEST_NUM; i++) {
                    if (func_800BAA7C_jp(&errand->base) == FALSE && errand->pocketIdx == idx &&
                        item == errand->item && func_800BAAA4_jp(&errand->base) == TRUE) {
                        result = TRUE;
                        break;
                    }
                    errand++;
                }
            }
        }
    }
    return result;
}

/* GameCube mQst_ClearGrabItemInfo_common */
void func_800BB0A8_jp(QuestGrab* grab) {
    grab->item = 0xFFFF;
    grab->pocketIdx = -1;
    grab->type = mQst_QUEST_TYPE_NONE;
    mQst_ClearDelivery(&grab->delivery, 1);
}

/* GameCube mQst_ClearGrabItemInfo */
void func_800BB0E8_jp(void) {
    func_800BB0A8_jp(&B_80144620_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BB10C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BB270_jp.s")

/* GameCube mQst_CheckNpcExistbyItemIdx */
s32 func_800BB3A4_jp(s32 idx, s32 senderOrRecipient) {
    s32 result = FALSE;

    if (idx >= 0 && idx < mPr_POCKETS_SLOT_COUNT) {
        s32 deliveryIdx = func_800BAC84_jp(idx);

        if (deliveryIdx != -1) {
            mQst_delivery_c* delivery =
                common_data.privateInfo->deliveries + deliveryIdx;

            if (senderOrRecipient == 0) {
                if (mNpc_SearchAnimalPersonalID(&delivery->recipient) != -1) {
                    result = TRUE;
                }
            } else {
                if (mNpc_SearchAnimalPersonalID(&delivery->sender) != -1) {
                    result = TRUE;
                    goto done;
                }
            }
        } else {
            s32 errandIdx = func_800BACEC_jp(idx);

            if (errandIdx != -1) {
                QuestErrand* errand =
                    common_data.privateInfo->errands + errandIdx;

                if (senderOrRecipient == 0) {
                    if (mNpc_SearchAnimalPersonalID(&errand->recipient) != -1) {
                        result = TRUE;
                    }
                } else {
                    if (mNpc_SearchAnimalPersonalID(&errand->sender) != -1) {
                        result = TRUE;
                    }
                }
            }
        }
    }

done:
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DE300/func_800BB4B0_jp.s")

s32 mQst_GetOccuredContestIdx(s32 kind) {
    Animal_c* animal = common_data.save.animals;
    s32 result = -1;
    s32 i;
    for (i = 0; i < ANIMAL_NUM_MAX; i++, animal++) {
        if (animal->contestQuest.base.questType == mQst_QUEST_TYPE_CONTEST &&
            animal->contestQuest.base.questKind == kind) {
            result = i;
            break;
        }
    }
    return result;
}

/* GameCube mQst_GetFlowerSeedNum; native field-item IDs. */
s32 func_800BB634_jp(s32 x, s32 z) {
    return func_8008B66C_jp(x, z, 2108, 2125);
}

/* GameCube mQst_GetFlowerNum; native field-item IDs. */
s32 func_800BB658_jp(s32 x, s32 z) {
    return func_8008B66C_jp(x, z, 2117, 2125);
}

/* GameCube mQst_GetNullNoNum; native field-item IDs. */
s32 func_800BB67C_jp(s32 x, s32 z) {
    return func_8008B66C_jp(x, z, 0, 0);
}

/* GameCube mQst_SetItemNameStr; preserve original ten-byte buffer. */
void func_800BB6A0_jp(u16 item, s32 stringNo) {
    char str[10];
    if (item != 0) {
        mIN_copy_name_str(str, item);
        mMsg_Set_item_str(mMsg_Get_base_window_p(), stringNo, str, sizeof(str));
    }
}

/* GameCube mQst_SetItemNameFreeStr; preserve original ten-byte buffer. */
void func_800BB6F0_jp(u16 item, s32 stringNo) {
    char str[10];
    if (item != 0) {
        mIN_copy_name_str(str, item);
        mMsg_Set_free_str(mMsg_Get_base_window_p(), stringNo, str, sizeof(str));
    }
}

u16 mQst_GetPresent(s32 rank) {
    s32 category = -1;
    s32 list = -1;
    u16 item = 0;

    switch (rank) {
        case 3:
        case 7:
            category = 2;
            list = 8;
            break;

        case 4:
            category = 0;
            list = 8;
            break;

        case 5:
            list = 8;
            if ((mQst_GetRandom(4) & 1) == 0) {
                category = 3;
            } else {
                category = 4;
            }
            break;

        case 6:
            item = common_data.save.fruit;
            break;

        case 8:
            category = 2;
            list = 2;
            break;

        case 9:
            item = mFI_GetOtherFruit();
            break;

        case 10:
            category = 0;
            list = 2;
            break;

        case 11:
            list = 2;
            if ((mQst_GetRandom(4) & 1) == 0) {
                category = 3;
            } else {
                category = 4;
            }
            break;
    }

    if (category != -1 && list != -1) {
        mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0,
                                 category, list);
    }

    return item;
}

void mQst_GetRemailData(Mail_c* letter, PersonalID_c* recipient,
                      AnmPersonalID_c* sender, s32 rank, u16 present) {
    char name[10];
    u8 header[20];
    u8 footer[26];
    s32 handbill;
    s32 back;
    s32 looks = sender->looks;

    mMl_clear_mail(letter);

    handbill = 0x75 + (rank * 6 + looks);

    mNpc_GetNpcWorldNameAnm(name, sender);
    mHandbill_Set_free_str(6, name, 6);

    if (present != 0) {
        mIN_copy_name_str(name, present);
        mHandbill_Set_free_str(0, name, 10);
    }

    mHandbill_Load_HandbillFromRom2(
        header, 20, &back, footer, 26,
        letter->content.body, handbill);

    mem_copy(letter->content.header, header, 10);
    mem_copy(letter->content.footer, footer, 16);

    letter->content.headerBackStart = back;
    letter->content.font = 0;
    letter->content.mailType = 0;

    mPr_CopyPersonalID(&letter->header.recipient.personalID,
                       recipient);
    letter->header.recipient.type = MAIL_NAME_TYPE_PLAYER;

    mMl_set_mail_name_npcinfo(&letter->header.sender, sender);

    letter->content.paperType = 0x16;
    letter->present = present;
}

s32 mQst_SendRemail(QuestContest* contest,
                     AnmPersonalID_c* sender) {
    Mail_c letter;
    PersonalID_c* recipient = &contest->playerId;
    s32 player;
    mHm_hs_c* house;
    s32 slot;
    s32 result = FALSE;

    if (mPr_NullCheckPersonalID(recipient) == FALSE) {
        player = mPr_GetPrivateIdx(recipient);

        if (player != -1) {
            house = &common_data.save.homes[
                mHS_get_arrange_idx(player)];

            if (mPr_CheckCmpPersonalID(
                    recipient, &house->ownerID) == TRUE) {
                slot = mMl_chk_mail_free_space(
                    house->mailbox, HOME_MAILBOX_SIZE);

                if (slot != -1) {
                    func_800BB86C_jp(
                        &letter, recipient, sender,
                        contest->requiredCount,
                        contest->letterPresent);

                    mMl_copy_mail(&house->mailbox[slot], &letter);
                    result = TRUE;
                }
            }
        }
    }

    return result;
}

u8 mQst_GetMailRank(u8* body, u16 present) {
    u8 bonus;
    s32 length = 0;
    u8 rank = 0;
    bonus = mNpc_CheckNormalMail_length(&length, body);
    if (length >= 49) {
        rank = 2;
    } else if (length >= 17) {
        rank = 1;
    }
    if (bonus > 0) {
        rank += 3;
    }
    if (present != 0) {
        rank += 6;
    }
    return rank;
}

void mQst_SetReceiveLetter(QuestContest* contest, PersonalID_c* sender, u8* body, u16 present) {
    if (contest->base.questType == mQst_QUEST_TYPE_CONTEST && contest->base.questKind == 6) {
        PersonalID_c* player = &contest->playerId;
        if (mPr_NullCheckPersonalID(player) == TRUE && contest->base.progress == 2) {
            mPr_CopyPersonalID(player, sender);
            contest->base.progress = 1;
            contest->requiredCount = func_800BBAB0_jp(body, present);
            contest->letterPresent = func_800BB740_jp(contest->requiredCount);
        }
    }
}

QuestErrand* mQst_GetFirstJobData(void) {
    QuestErrand* errand = common_data.privateInfo->errands;
    QuestErrand* p = errand;
    s32 i;
    QuestErrand* selected = NULL;
    for (i = 0; i < mPr_ERRAND_QUEST_NUM; i++) {
        if (p->base.questType == mQst_QUEST_TYPE_ERRAND && p->errandType == mQst_ERRAND_TYPE_FIRST_JOB) {
            selected = p;
            break;
        }
        p++;
    }
    if (selected == NULL) {
        p = errand;
        for (i = 0; i < mPr_ERRAND_QUEST_NUM; i++) {
            if (func_800BAA7C_jp(&p->base) == TRUE) {
                selected = p;
                break;
            }
            p++;
        }
    }
    return selected;
}

/* GameCube mQst_CheckFirstJobQuest */
s32 func_800BBCBC_jp(QuestErrand* errand) {
    if (errand != NULL && errand->base.questType == mQst_QUEST_TYPE_ERRAND &&
        errand->errandType == mQst_ERRAND_TYPE_FIRST_JOB) {
        return TRUE;
    }
    return FALSE;
}

s32 mQst_CheckFirstJobQuestbyItemIdx(s32 idx) {
    s32 errandIdx;
    s32 result = FALSE;
    if (idx >= 0 && idx < mPr_POCKETS_SLOT_COUNT) {
        errandIdx = func_800BACEC_jp(idx);
        if (errandIdx != -1) {
            result = func_800BBCBC_jp(&common_data.privateInfo->errands[errandIdx]);
        }
    }
    return result;
}

/* GameCube mQst_CheckFirstJobFin */
s32 func_800BBD68_jp(QuestErrand* errand) {
    s32 result = FALSE;
    if (errand->base.progress == 0) {
        result = TRUE;
    }
    return result;
}

/* GameCube mQst_CheckRemoveTarget */
s32 func_800BBD90_jp(QuestErrand* errand) {
    s32 result = FALSE;
    if (errand != NULL && mNpc_SearchAnimalinfo(common_data.save.animals, errand->recipient.npcId, ANIMAL_NUM_MAX) == -1) {
        result = TRUE;
    }
    return result;
}

/* GameCube mQst_SetFirstJobStart */
void func_800BBDE0_jp(QuestErrand* errand) {
    s32 i;
    if (errand != NULL) {
        mQst_ClearErrand(errand, 1);
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_START;
        errand->base.progress = 0;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        for (i = 0; i < 2; i++) {
            mNpc_ClearAnimalPersonalID(&errand->info.firstJob.usedId[i]);
        }
    }
}

/* GameCube mQst_SetFirstJobChangeCloth */
void func_800BBE78_jp(QuestErrand* errand, u16 item) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_CHANGE_CLOTH;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        errand->item = item;
    }
}

/* GameCube mQst_SetFirstJobSeed */
void func_800BBEE0_jp(QuestErrand* errand) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_PLANT_FLOWER;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
    }
}

/* GameCube mQst_SetFirstJobHello */
void func_800BBF3C_jp(QuestErrand* errand) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_INTRODUCTIONS;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
    }
}

/* GameCube mQst_SetFirstJobFurniture */
void func_800BBF98_jp(QuestErrand* errand, AnmPersonalID_c* pid, u16 item, s32 slot) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_DELIVER_FTR;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_CopyAnimalPersonalID(&errand->recipient, pid);
        mNpc_CopyAnimalPersonalID(&errand->info.firstJob.usedId[0], pid);
        errand->info.firstJob.usedNum = 1;
        errand->pocketIdx = slot;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        errand->item = item;
    }
}

/* GameCube mQst_SetFirstJobLetter_common; native ID layout unchanged. */
void func_800BC064_jp(QuestErrand* errand, AnmPersonalID_c* pid, s32 kind) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = kind;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_CopyAnimalPersonalID(&errand->recipient, pid);
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        mNpc_CopyAnimalPersonalID(&errand->info.firstJob.usedId[1], pid);
        errand->info.firstJob.usedNum = 2;
    }
}

/* GameCube mQst_SetFirstJobLetter */
void func_800BC10C_jp(QuestErrand* errand, AnmPersonalID_c* pid) {
    func_800BC064_jp(errand, pid, mQst_ERRAND_FIRSTJOB_SEND_LETTER);
}

/* GameCube mQst_SetFirstJobLetter2 */
void func_800BC12C_jp(QuestErrand* errand, AnmPersonalID_c* pid) {
    func_800BC064_jp(errand, pid, mQst_ERRAND_FIRSTJOB_SEND_LETTER2);
}

/* GameCube mQst_SetFirstJobOpenQuest */
void func_800BC14C_jp(QuestErrand* errand) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_OPEN;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_ClearAnimalPersonalID(&errand->recipient);
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        func_8007D25C_jp(0x20000012 + common_data.playerNumber);
    }
}

/* GameCube mQst_SetFirstJobCarpet */
void func_800BC1E4_jp(QuestErrand* errand, AnmPersonalID_c* pid, u16 item, s32 slot) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_DELIVER_CARPET;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_CopyAnimalPersonalID(&errand->recipient, pid);
        errand->pocketIdx = slot;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        errand->item = item;
    }
}

/* GameCube mQst_SetFirstJobAxe_common */
void func_800BC28C_jp(QuestErrand* errand, AnmPersonalID_c* pid, u16 item, s32 slot, s32 kind) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = kind;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_CopyAnimalPersonalID(&errand->recipient, pid);
        errand->pocketIdx = slot;
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
        errand->item = item;
    }
}

/* GameCube mQst_SetFirstJobAxe */
void func_800BC33C_jp(QuestErrand* errand, AnmPersonalID_c* pid, u16 item, s32 slot) {
    func_800BC28C_jp(errand, pid, item, slot, mQst_ERRAND_FIRSTJOB_DELIVER_AXE);
}

/* GameCube mQst_SetFirstJobAxe2 */
void func_800BC368_jp(QuestErrand* errand, AnmPersonalID_c* pid, u16 item, s32 slot) {
    func_800BC28C_jp(errand, pid, item, slot, mQst_ERRAND_FIRSTJOB_DELIVER_AXE2);
}

/* GameCube mQst_SetFirstJobNotice */
void func_800BC394_jp(QuestErrand* errand) {
    if (errand != NULL) {
        errand->base.questType = mQst_QUEST_TYPE_ERRAND;
        errand->base.questKind = mQst_ERRAND_FIRSTJOB_POST_NOTICE;
        errand->base.timeLimitEnabled = FALSE;
        errand->base.progress = 2;
        errand->base.giveReward = FALSE;
        mNpc_ClearAnimalPersonalID(&errand->recipient);
        errand->errandType = mQst_ERRAND_TYPE_FIRST_JOB;
    }
}

s32 mQst_GetRandom(s32 max) {
    return fqrand() * max;
}

void mQst_GetGoods_common(u16* item, AnmPersonalID_c* pid,
                      s32 category, u16* existing, s32 count) {
    s32 randomItem = 1;

    if (category == 0) {
        randomItem = (s32)(fqrand() * 10.0f);
    }

    if (randomItem != 0) {
        mSP_SelectRandomItem_New(
            NULL, item, 1, existing, count, category, 8);
    } else {
        *item = mNpc_GetNpcFurniture(pid);

        if (*item == 0) {
            mSP_SelectRandomItem_New(
                NULL, item, 1, existing, count, category, 8);
        }
    }
}

s32 mQst_CheckSoccerTarget(Actor* actor) {
    Npc* npc = (Npc*)actor;
    s32 idx;
    Animal_c* animal;
    s32 result = FALSE;

    if (actor != NULL && actor->part == ACTOR_PART_NPC) {
        idx = mQst_GetOccuredContestIdx(1);

        if (idx != -1) {
            animal = &common_data.save.animals[idx];

            if (animal->contestQuest.base.progress == 2) {
                result = mNpc_CheckCmpAnimalPersonalID(
                    &animal->id,
                    &npc->npcInfo.animal->id);
            }
        }
    }

    return result;
}

void mQst_NextSoccer(Actor* actor) {
    QuestContest* contest;
    Npc* npc = (Npc*)actor;
    s32 idx;
    s32 looks = 0;
    idx = mQst_GetOccuredContestIdx(1);

    if (idx != -1 && npc != NULL) {
        contest = &common_data.save.animals[idx].contestQuest;

        if (contest->base.progress == 2) {
            contest->base.progress = 1;

            mPr_CopyPersonalID(
                &contest->playerId,
                &common_data.privateInfo->playerId);

            if (common_data.clip.unk_040 != NULL) {
                Animal_c* animal = npc->npcInfo.animal;

                if (animal != NULL) {
                    looks = animal->id.looks;
                }

                /* The native producer installs this callback at clip +0x114.
                 * Keep a local typed view until the shared clip alignment is recovered.
                 */
                (*(NpcForceCallRequest*)common_data.clip.unk_040->unk_114)(
                    (struct NpcDemoRequestView*)npc,
                    0xD8B + looks);
            }
        }
    }
}

s32 func_800BC6B0_jp(void) {
    QuestContest* contest;
    Animal_c* animal;
    s32 result = FALSE;
    s32 idx = mQst_GetOccuredContestIdx(1);
    if (idx != -1) {
        animal = &common_data.save.animals[idx];
        contest = &animal->contestQuest;
        if (contest->base.progress == 1) {
            result = TRUE;
        }
    }
    return result;
}

void mQst_NextSnowman(xyz_t position) {
    QuestContest* contest;
    Animal_c* animal;
    s32 bx;
    s32 bz;
    s32 idx = mQst_GetOccuredContestIdx(2);

    if (idx != -1) {
        animal = &common_data.save.animals[idx];

        contest = &animal->contestQuest;

        if (contest->base.progress == 1) {
            if (mFI_Wpos2BlockNum(&bx, &bz, position) == TRUE &&
                animal->homeInfo.blockX == bx &&
                animal->homeInfo.blockZ == bz) {
                mPr_CopyPersonalID(
                    &contest->playerId,
                    &common_data.privateInfo->playerId);
            }
        }
    }
}

void mQst_BackSnowman(xyz_t position) {
    QuestContest* contest;
    Animal_c* animal;
    s32 bx;
    s32 bz;
    s32 idx = mQst_GetOccuredContestIdx(2);

    if (idx != -1) {
        animal = &common_data.save.animals[idx];

        contest = &animal->contestQuest;

        if (contest->base.progress == 1) {
            if (mFI_Wpos2BlockNum(&bx, &bz, position) == TRUE &&
                animal->homeInfo.blockX == bx &&
                animal->homeInfo.blockZ == bz) {
                mPr_ClearPersonalID(&contest->playerId);
            }
        }
    }
}

void mQst_PrintQuestInfo(gfxprint* print) {
    mQst_delivery_c* delivery;
    QuestErrand* errand;
    s32 i;

    {
        PrivateInfo* priv = common_data.privateInfo;

        if (priv != NULL) {
            delivery = priv->deliveries;
            errand = priv->errands;
        } else {
            delivery = common_data.save.saveFilePrivateInfo[0].deliveries;
            errand = common_data.save.saveFilePrivateInfo[0].errands;
        }
    }

    gfxprint_color(print, 220, 50, 50, 255);
    gfxprint_locate8x8(print, 3, 4);

    for (i = 0; i < mPr_DELIVERY_QUEST_NUM; i++) {
        if (i < 5 || i >= 10) {
            gfxprint_color(print, 220, 50, 50, 255);
        } else {
            gfxprint_color(print, 50, 50, 220, 255);
        }

        if (delivery[i].base.questType == mQst_QUEST_TYPE_DELIVERY) {
            gfxprint_printf(print, "%x", delivery[i].base.questKind);
        } else {
            gfxprint_printf(print, "*");
        }
    }

    gfxprint_color(print, 50, 50, 220, 255);

    for (i = 0; i < mPr_ERRAND_QUEST_NUM; i++) {
        if (errand[i].base.questType == mQst_QUEST_TYPE_ERRAND) {
            gfxprint_printf(print, "%x", errand[i].base.questKind);
        } else {
            gfxprint_printf(print, "*");
        }
    }

    {
        Animal_c* animal = common_data.save.animals;
        for (i = 0; i < ANIMAL_NUM_MAX; i++) {
            if (i < 5 || i >= 10) {
                gfxprint_color(print, 220, 50, 50, 255);
            } else {
                gfxprint_color(print, 50, 50, 220, 255);
            }

            if (animal[i].contestQuest.base.questType ==
                mQst_QUEST_TYPE_CONTEST) {
                gfxprint_printf(print, "%x",
                                animal[i].contestQuest.base.questKind);
            } else {
                gfxprint_printf(print, "*");
            }
        }
    }
}
