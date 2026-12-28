#include "global.h"

#include "6B3DC0.h"
#include "m_msg_main.h"
#include "m_quest.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "libc64/qrand.h"

void func_8092CD00_jp(s32 day, s32 strNo) {
    char str[10];

    if (day >= 0) {
        mFont_UnintToString(str, day, 10, 1, 0);
        mMsg_Set_free_str(mMsg_Get_base_window_p(), strNo, str, 10);
    }
}

s32 func_8092CD5C_jp(s32 (*getTimeKind)(s32), s32 base, s32 looks, s32 hour) {
    s32 msg;
    s32 timeKind = getTimeKind(hour);

    msg = looks * 12 + base + timeKind * 3;
    msg = mQst_GetRandom(3) + msg;
    return msg;
}

s32 func_8092CDC8_jp(s32 base, s32 looks, s32 count) {
    return mQst_GetRandom(count) + base + looks * count;
}

extern s32* D_8092DAA8_jp[];

s32 func_8092CE10_jp(s32 feel, s32 looks) {
    s32* table;
    s32 random;
    s32 msg;

    feel -= 2;
    if (feel < 0 || feel >= 3) {
        feel = 0;
    }

    table = D_8092DAA8_jp[feel];
    random = mQst_GetRandom(5);
    msg = table[looks] + random;
    return msg;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092CE7C_jp.s")
void func_8092D078_jp(Anmmem_c* memory) {
    PersonalID_c* pid = &common_data.privateInfo->playerId;

    if (memory != NULL) {
        s32 index = mNpc_GetAnimalMemoryIdx(pid, memory, ANIMAL_MEMORY_NUM);
        if (index == -1) {
            index = mNpc_ForceGetFreeAnimalMemoryIdx(memory, ANIMAL_MEMORY_NUM);
            if (index != -1) {
                memory = index + memory;
                mNpc_SetAnimalMemory(pid, memory);
            }
        }
    }
}

void func_8092D100_jp(Anmmem_c* memory) {
    PersonalID_c* pid = &common_data.privateInfo->playerId;
    s32 index;

    if (memory != NULL) {
        index = mNpc_GetAnimalMemoryIdx(pid, memory, ANIMAL_MEMORY_NUM);
        if (index != -1) {
            mNpc_ClearAnimalMemory(&memory[index], 1);
        }
    }
}

extern s32 D_8092DA40_jp[];
extern s32* D_8092DAB4_jp[];

s32 func_8092D16C_jp(Animal_c* animal, s32 looks, s32 lastMeetTimeType, s32 (*getTimeKind)(s32)) {
    s32* table;
    lbRTC_time_c* rtcTime = &common_data.time.rtcTime;
    s32 base;
    s32 msg;
    s32 weather = common_data.weather;
    s32 animalIdx = mNpc_SearchAnimalPersonalID(&animal->id);

    if (mNpc_CheckOverImpatient(animalIdx, looks) == TRUE) {
        s32 impatience = mNpc_GetOverImpatient(animalIdx, looks);
        msg = looks * 6 + impatience * 3 + 0xA50;
        msg += mQst_GetRandom(3);
    } else {
        u16 fieldType = mFI_GetFieldId();
        fieldType &= 0xF000;
        if (fieldType == 0x3000 || fieldType == 0x4000) {
            base = D_8092DA40_jp[lastMeetTimeType];
        } else {
            table = D_8092DAB4_jp[weather];
            base = table[lastMeetTimeType];
        }
        msg = func_8092CD5C_jp(getTimeKind, base, looks, rtcTime->hour);
    }

    return msg;
}

extern s32 D_8092DA20_jp[];

s32 func_8092D278_jp(s32 lastMeetTimeType, s32 looks, s32 (*getTimeKind)(s32)) {
    return func_8092CD5C_jp(getTimeKind, D_8092DA20_jp[lastMeetTimeType], looks, common_data.time.rtcTime.hour);
}

void func_8092D2C4_jp(void) {
    mDemo_Set_OrderValue(4, 0, 0xFF);
    mDemo_Set_OrderValue(4, 2, 5);
}

s32 func_8092D2FC_jp(Npc* client, s32 (*getTimeKind)(s32), s32 lastMeetTimeType) {
    Animal_c* animal = client->npcInfo.animal;
    NpcList* list = client->npcInfo.list;
    s32 mood = animal->mood;
    s32 looks = mNpc_GetNpcLooks(&client->actor);
    s32 message;

    if (animal->movedIn == TRUE) {
        message = func_8092CD5C_jp(getTimeKind, 0x2D35, looks, common_data.time.rtcTime.hour);
    } else if (mLd_CheckThisLand(animal->id.landName, animal->id.landId) == FALSE) {
        message = func_8092CD5C_jp(getTimeKind, 0x2D92, looks, common_data.time.rtcTime.hour);
    } else if (mood == NPC_FEEL_HAPPY) {
        message = func_8092D278_jp(lastMeetTimeType, looks, getTimeKind);
    } else {
        message = func_8092D16C_jp(animal, looks, lastMeetTimeType, getTimeKind);
        if (message != -1 && (mood == NPC_FEEL_ANGRY || mood == NPC_FEEL_SAD || mood == NPC_FEEL_SLEEPY)) {
            func_8092D2C4_jp();
        }
    }

    list->flags.beeSting = FALSE;
    return message;
}

extern u8 D_8092DAC4_jp[2];

s32 func_8092D424_jp(void) {
    PrivateInfo* priv = common_data.privateInfo;
    s32 result = FALSE;

    if (mPr_GetPossessionItemIdxFGTypeWithCond_cancel(priv, 1, 0) != -1) {
        result = TRUE;
    } else {
        u8* category = D_8092DAC4_jp;
        s32 i;

        for (i = 0; i < 2; i++) {
            if (mPr_GetPossessionItemIdxItem1CategoryWithCond_cancel(priv, *category, 0) != -1) {
                result = TRUE;
                break;
            }
            category++;
        }
    }

    return result;
}

s32 func_8092D4D0_jp(Npc* client, s32 (*getTimeKind)(s32), s32 lastMeetTimeType) {
    Animal_c* animal = client->npcInfo.animal;
    NpcList* list = client->npcInfo.list;
    s32 destiny = common_data.privateInfo->destiny.type;
    s32 mood = animal->mood;
    s32 looks = mNpc_GetNpcLooks(&client->actor);
    s32 msg;

    if (mood == NPC_FEEL_PITFALL) {
        msg = func_8092CDC8_jp(0x2087, looks, 3);
        if (lastMeetTimeType == 0) {
            func_8092D100_jp(animal->memories);
        }
        list->flags.beeSting = FALSE;
    } else if (common_data.unk_10A39) {
        msg = func_8092CDC8_jp(0x2AEC, looks, 3);
        if (lastMeetTimeType == 0) {
            func_8092D100_jp(animal->memories);
        }
        list->flags.beeSting = FALSE;
    } else if (lastMeetTimeType == 0) {
        msg = func_8092D2FC_jp(client, getTimeKind, lastMeetTimeType);
    } else if (mPr_GetFishCompTalkPermission() == TRUE && mNpc_GetFishCompleteTalk(list) != TRUE &&
               mPr_GetInsectCompTalkPermission() == TRUE && mNpc_GetInsectCompleteTalk(list) != TRUE) {
        s32 type = mQst_GetRandom(4) & 1;

        msg = func_8092CDC8_jp(0x29CC + type * 18, looks, 3);
        if (type == 0) {
            mNpc_SetInsectCompleteTalk(list);
            mPr_SetInsectCompleteTalk();
        } else {
            mNpc_SetFishCompleteTalk(list);
            mPr_SetFishCompleteTalk();
        }
        list->flags.beeSting = FALSE;
    } else if (mNpc_GetInsectCompleteTalk(list) != TRUE && mPr_GetInsectCompTalkPermission() == TRUE) {
        msg = func_8092CDC8_jp(0x29CC, looks, 3);
        mNpc_SetInsectCompleteTalk(list);
        mPr_SetInsectCompleteTalk();
        list->flags.beeSting = FALSE;
    } else if (mNpc_GetFishCompleteTalk(list) != TRUE && mPr_GetFishCompTalkPermission() == TRUE) {
        msg = func_8092CDC8_jp(0x29DE, looks, 3);
        mNpc_SetFishCompleteTalk(list);
        mPr_SetFishCompleteTalk();
        list->flags.beeSting = FALSE;
    } else if (list->flags.beeSting == TRUE) {
        msg = func_8092CD5C_jp(getTimeKind, 0x1B4B, looks, common_data.time.rtcTime.hour);
        list->flags.beeSting = FALSE;
    } else if (mood == NPC_FEEL_ANGRY || mood == NPC_FEEL_SAD || mood == NPC_FEEL_SLEEPY) {
        msg = func_8092CE10_jp(mood, looks);
    } else if (destiny == 2) {
        msg = func_8092CDC8_jp(0x74D, looks, 3);
    } else if (mood == NPC_FEEL_HAPPY) {
        msg = func_8092D278_jp(lastMeetTimeType, looks, getTimeKind);
    } else {
        msg = func_8092D16C_jp(animal, looks, lastMeetTimeType, getTimeKind);
    }

    return msg;
}

extern s32 D_8092DAC8_jp[];

s32 func_8092D808_jp(Npc* client, s32 (*getTimeKind)(s32), s32 lastMeetTimeType) {
    s32 msg;

    if (lastMeetTimeType == 0) {
        msg = func_8092D2FC_jp(client, getTimeKind, lastMeetTimeType);
    } else {
        s32 looks = mNpc_GetNpcLooks(&client->actor);
        s32 flags = 0;

        if (mPr_GetPossessionItemIdx(common_data.privateInfo, 0) != -1 && common_data.privateInfo->inventory.wallet >= 3000) {
            flags = 1;
        }
        if (func_8092D424_jp() == TRUE) {
            flags |= 2;
        }
        if (flags == 3) {
            s32 random = (s32)(fqrand() * 2.0f);
            msg = D_8092DAC8_jp[looks] + random + 1;
        } else {
            msg = D_8092DAC8_jp[looks] + flags;
        }
    }
    return msg;
}

s32 func_8092CE7C_jp(Anmmem_c* memory, s32* months, s32* weeks);

s32 func_8092D8F8_jp(Npc* client, s32 (*getTimeKind)(s32)) {
    Animal_c* animal = client->npcInfo.animal;
    s32 msg;
    s32 lastMeetTimeType;
    s32 weeks;
    s32 months;

    weeks = -1;
    months = -1;

    lastMeetTimeType = func_8092CE7C_jp(animal->memories, &months, &weeks);
    if (lastMeetTimeType == 0) {
        func_8092D078_jp(animal->memories);
    }
    if (client->actor.fgName == 0xD05E) {
        msg = func_8092D808_jp(client, getTimeKind, lastMeetTimeType);
    } else {
        msg = func_8092D4D0_jp(client, getTimeKind, lastMeetTimeType);
    }

    func_8092CD00_jp(months, 7);
    func_8092CD00_jp(weeks, 8);
    return msg;
}
