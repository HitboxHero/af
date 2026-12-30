/* Native transaction helper names; linker symbols retained. */
#define mQst_DeductWalletAmount func_8091F2B0_jp
#define mQst_DispatchTransaction func_80920DF4_jp
/* Native message-formatting helper names; original linker symbols retained. */
#define mQst_SetNumberFreeString func_8091D8A8_jp
#define mQst_SetNumberItemString func_8091D904_jp
#define mQst_SetYearFreeString func_8091D954_jp
#define mQst_SetMonthFreeString func_8091D9B8_jp
#define mQst_SetDayFreeString func_8091DA1C_jp
#define mQst_SetMemoryPlayerAndDateStrings func_8091EB3C_jp
/* Native item/amount setup helpers; original linker symbols retained. */
#define mQst_SetRandomAmountString func_8091F1AC_jp
#define mQst_SetItemsAndAmount func_8091F1E0_jp
#define mQst_DispatchItemAmountSetup func_80920A30_jp
/* Native quest inventory helper names; linker symbols remain unchanged. */
#define mQst_SetPocketItemByIndex func_8091F214_jp
#define mQst_ClearMatchingPocketItem func_8091F25C_jp
#include "global.h"
#include "m_common_data.h"
#include "m_npc.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "m_private.h"
#include "m_land.h"
#include "m_quest.h"
#include "overlays/actors/ovl_Quest_Manager/ac_quest_manager.h"
#include "sys_math.h"
#include "m_msg_main.h"
#include "6B3DC0.h"
#include "m_lib.h"
#include "m_mail.h"
#include "m_string.h"
#include "m_name_table.h"
#include "lb_reki.h"

extern s32 B_80921DF4_jp;
extern s32 B_80921DF8_jp;
extern u16 B_80921DFC_jp[];
extern char B_80921E08_jp[];
extern char D_80921BD8_jp[];
void func_8091EBB8_jp(s32 (*convert)(lbRTC_ymd_t*, const lbRTC_ymd_t*), s32 monthIndex, s32 dayIndex, u8 month, u8 day);
void mQst_SetNumberItemString(char* buffer, u32 value, s32 index);
void mQst_SetYearFreeString(lbRTC_year_t year, s32 index);
void mQst_SetMonthFreeString(lbRTC_month_t month, s32 index);
void mQst_SetDayFreeString(lbRTC_day_t day, s32 index);
void mQst_SetMemoryPlayerAndDateStrings(Anmmem_c* memory);
typedef s32 (*QuestItemSelectFunc)(u16* item);
typedef void (*QuestItemAmountFunc)(Animal_c* animal);

extern s32 B_80921DF0_jp;
typedef s32 (*QuestMessageSelectFunc)(Quest_Manager* manager, s32 index);

extern u8 D_80921938_jp[];
extern u8 D_8092193C_jp[];
extern u8 D_80921940_jp[];
extern u8 D_80921944_jp[];
extern u8 D_80921948_jp[];
extern u8 D_8092194C_jp[];

extern s32 D_80921A10_jp[];
extern s32 D_80921A28_jp[];

extern QuestMessageSelectFunc D_80921C48_jp[];
extern QuestMessageSelectFunc D_80921C58_jp[];
extern QuestMessageSelectFunc D_80921C68_jp[];
extern QuestMessageSelectFunc D_80921C78_jp[];
extern QuestMessageSelectFunc D_80921C80_jp[];
extern QuestMessageSelectFunc D_80921C88_jp[];

s32 func_8091D7B0_jp(u8* weights, s32 count);
s32 func_8091FC10_jp(Quest_Manager* manager, s32 index);
s32 func_8091FD90_jp(Quest_Manager* manager, s32 index);
s32 func_8091FDE0_jp(Quest_Manager* manager, s32 index);
s32 func_8091FE50_jp(Quest_Manager* manager, s32 index);
s32 func_8091FE8C_jp(Quest_Manager* manager, s32 index);
s32 func_80920060_jp(Quest_Manager* manager, s32 index);
s32 func_80920258_jp(Quest_Manager* manager, s32 index);
s32 func_80920348_jp(Quest_Manager* manager, s32 index);
s32 func_80920398_jp(Quest_Manager* manager, s32 index);

typedef void (*QuestTransactionFunc)(Quest_Manager* manager);
extern QuestTransactionFunc D_80921CD4_jp[];
/* Native shared quest transaction prefix; memory and mail confirmed by letter viewer. */
typedef struct {
    /* 0x00 */ Anmmem_c* memory;
    /* 0x04 */ Anmplmail_c* mail;
    /* 0x08 */ s32 amount;
    /* 0x0C */ s32 slot;
    /* 0x10 */ s32 otherSlot;
    /* 0x14 */ u16 items[5];
} QuestTransactionInfo;
extern QuestTransactionInfo B_80921DE8_jp;
extern QuestTransactionFunc D_80921D88_jp[];
void func_8091D868_jp(QuestTransactionInfo* info);
void func_80921870_jp(Quest_Manager* manager);
void func_8091EA94_jp(Quest_Manager* manager);
extern s32 func_800B25F4_jp(Game_Play* play, u16 item, s32 mode, s32 present, s32 surface);
void mQst_DeductWalletAmount(void);
void func_8091F2E0_jp(void);
void mQst_DispatchTransaction(Quest_Manager* manager);
extern s32 D_80921B30_jp[];
extern s32 D_80921B3C_jp[];
extern QuestItemAmountFunc D_80921C90_jp[];

void mQst_SetNumberFreeString(s32 value, s32 index);
s32 func_8091EC58_jp(s32 min, s32 max, s32 round);
s32 func_8091ED64_jp(u16* item);
s32 func_8091EEB0_jp(u16* item);
void func_8091EFDC_jp(QuestItemSelectFunc select, Animal_c* animal,
                      s32* table, s32 count, s32 flag);

void mQst_SetRandomAmountString(s32 min, s32 max, s32 round);
void mQst_SetItemsAndAmount(QuestItemSelectFunc select, Animal_c* animal,
                      s32* table, s32 count, s32 flag,
                      s32 min, s32 max, s32 round);
extern s32 D_80921980_jp[];
extern s32 D_80921998_jp[];
extern s32 D_809219B0_jp[];
extern s32 D_80921A70_jp[];
extern s32 D_80921A88_jp[];
extern s32 D_80921AB8_jp[];
extern s32 D_80921AA0_jp[];

extern void func_8009E9E8_jp(MessageWindow* window);

void mQst_SetPocketItemByIndex(s32 index, s32 slot);
void mQst_ClearMatchingPocketItem(s32 slot);
void func_8091F534_jp(Quest_Manager* manager, s32 index, s32 slot);
void func_8091F360_jp(Quest_Manager* manager, s32 index);
void func_8091F3FC_jp(Quest_Manager* manager);
void func_8091F458_jp(Quest_Manager* manager);
void func_8091F4D4_jp(Quest_Manager* manager);
void func_80920A74_jp(Quest_Manager* manager, s32 index);

s32 func_8091DAF4_jp(void);
s32 func_8091DB1C_jp(void);
s32 func_8091DCB8_jp(PersonalID_c* pid, Anmmem_c* memory);
s32 func_8091DD04_jp(Anmmem_c* memory, PersonalID_c* pid);
Anmmem_c* func_8091DD98_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt);
s32 func_8091DE8C_jp(Anmmem_c* memory, PersonalID_c* pid);
Anmmem_c* func_8091DF4C_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt);
s32 func_8091E04C_jp(Anmmem_c* memory, PersonalID_c* pid);
Anmmem_c* func_8091E110_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt);
Anmmem_c* func_8091E200_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt);
Anmplmail_c* func_8091E33C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem);
Anmplmail_c* func_8091E484_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem);
Anmplmail_c* func_8091E51C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem);
Anmplmail_c* func_8091E65C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem);
Anmplmail_c* func_8091E7BC_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem);
s32 func_8091DA80_jp(void);
s32 func_8091DB68_jp(void);
s32 func_8091DBBC_jp(s32 (*check)(void), s32 base_msg, s32* item_idx, s32 msg_count);
extern u8 D_80921930_jp[];
extern s32 D_80921950_jp[], D_80921968_jp[];
extern s32 D_80921AD0_jp[], D_80921AE8_jp[];
extern s32 D_80921B00_jp[], D_80921B18_jp[];
extern s32 D_80921C18_jp[];
extern s32 D_80921D2C_jp[], D_80921D4C_jp[];
extern QuestMessageSelectFunc D_80921BE0_jp[];
typedef void (*QuestItemLabelSetupFunc)(void);
extern QuestItemLabelSetupFunc D_80921D78_jp[];
extern QuestTransactionFunc D_80921DB0_jp[];
s32 func_8091E9FC_jp(Quest_Manager*, s32, s32, s32, s32);
void func_809203E8_jp(s32*, s32, s32);
void func_80920FFC_jp(char*, s32, s32, f32);
void func_8009E9E8_jp(MessageWindow*);
void func_8009E9F8_jp(MessageWindow*);
void func_8009E9C0_jp(MessageWindow*);
s32 func_8009D510_jp(MessageWindow*);
s32 func_8009D620_jp(MessageWindow*);

#include "m_submenu.h"

s32 func_8091DC1C_jp(Quest_Manager* manager);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091D7B0_jp.s")
void func_8091D868_jp(QuestTransactionInfo* info) {
    s32 i;
    info->slot = -1;
    info->otherSlot = -1;
    info->memory = NULL;
    info->mail = NULL;
    info->amount = 0;
    for (i = 0; i < 5; i++) {
        info->items[i] = 0;
    }
}
void mQst_SetNumberFreeString(s32 value, s32 index) {
    mFont_UnintToString(B_80921E08_jp, value, 10, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index,
                      B_80921E08_jp, 10);
}
void mQst_SetNumberItemString(char* buffer, u32 value, s32 index) {
    mFont_UnintToString(buffer, value, 10, 1, 0);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), index,
                      buffer, 10);
}
void mQst_SetYearFreeString(lbRTC_year_t year, s32 index) {
    s32 len;

    mem_clear((u8*)B_80921E08_jp, 10, 0x20);
    len = mString_Load_YearStringFromRom(B_80921E08_jp, year);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index,
                      B_80921E08_jp, len);
}
void mQst_SetMonthFreeString(lbRTC_month_t month, s32 index) {
    s32 len;

    mem_clear((u8*)B_80921E08_jp, 10, 0x20);
    len = mString_Load_MonthStringFromRom(B_80921E08_jp, month);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index,
                      B_80921E08_jp, len);
}
void mQst_SetDayFreeString(lbRTC_day_t day, s32 index) {
    s32 len;

    mem_clear((u8*)B_80921E08_jp, 10, 0x20);
    len = mString_Load_DayStringFromRom(B_80921E08_jp, day);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index,
                      B_80921E08_jp, len);
}
s32 func_8091DA80_jp(void) {
    s32 idx = mPr_GetPossessionItemIdxFGTypeWithCond_cancel(common_data.privateInfo, 1, mPr_ITEM_COND_NORMAL);
    if (idx == -1) {
        idx = mPr_GetPossessionItemIdxItem1CategoryWithCond_cancel(common_data.privateInfo, 6, mPr_ITEM_COND_NORMAL);
        if (idx == -1) {
            idx = mPr_GetPossessionItemIdxItem1CategoryWithCond_cancel(common_data.privateInfo, 7, mPr_ITEM_COND_NORMAL);
        }
    }
    return idx;
}
s32 func_8091DAF4_jp(void) {
    return mPr_GetPossessionItemIdx(common_data.privateInfo, 0);
}
s32 func_8091DB1C_jp(void) {
    s32 idx = func_8091DAF4_jp();

    if (idx != -1 && common_data.privateInfo->inventory.wallet < 3000) {
        idx = -1;
    }

    return idx;
}
s32 func_8091DB68_jp(void) {
    PrivateInfo* priv = common_data.privateInfo;
    s32 idx = mPr_GetPossessionItemIdxItem1CategoryWithCond_cancel(priv, 0xD, mPr_ITEM_COND_NORMAL);
    if (idx == -1) {
        idx = mPr_GetPossessionItemIdxItem1CategoryWithCond_cancel(priv, 3, mPr_ITEM_COND_NORMAL);
    }
    return idx;
}
s32 func_8091DBBC_jp(s32 (*check)(void), s32 base_msg, s32* item_idx, s32 msg_count) {
    s32 msg = -1;
    s32 idx = check();
    if (idx != -1) {
        msg = base_msg + mQst_GetRandom(msg_count);
        *item_idx = idx;
    }
    return msg;
}
s32 func_8091DC1C_jp(Quest_Manager* manager) {
    Actor* client = *manager->client;
    Animal_c* client_animal = ((Npc*)client)->npcInfo.animal;
    Animal_c* animal = common_data.save.animals;
    s32 i;
    s32 res = FALSE;
    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (mNpc_CheckCmpAnimalPersonalID(&animal->id, &client_animal->id) == TRUE) {
            break;
        }
        animal++;
    }
    if (i == common_data.save.removeAnimalIdx) {
        res = TRUE;
    }
    return res;
}
s32 func_8091DCB8_jp(PersonalID_c* pid, Anmmem_c* memory) {
    s32 res = FALSE;

    if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId)) {
        res = TRUE;
    }

    return res;
}
s32 func_8091DD04_jp(Anmmem_c* memory,
                      PersonalID_c* pid) {
    if (func_8091DCB8_jp(pid, memory) == TRUE &&
        !mLd_NullCheckLandName(memory->land.name) &&
        mLd_CheckId(memory->land.id) == TRUE &&
        (!mLd_CheckCmpLandName(
             common_data.save.landInfo.name,
             memory->land.name) ||
         common_data.save.landInfo.id != memory->land.id)) {
        return TRUE;
    }

    return FALSE;
}
Anmmem_c* func_8091DD98_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt) {
    Anmmem_c* mem_p = memory;
    Anmmem_c* ret_mem = NULL;
    s32 mem_cnt = 0;
    s32 idx;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (func_8091DD04_jp(memory, pid) == TRUE) {
            mem_cnt++;
        }

        memory++;
    }

    if (mem_cnt > 0) {
        memory = mem_p;
        idx = RANDOM(mem_cnt);

        for (i = 0; i < cnt; i++) {
            if (func_8091DD04_jp(memory, pid) == TRUE) {
                if (idx <= 0) {
                    ret_mem = memory;
                    break;
                }

                idx--;
            }

            memory++;
        }
    }

    return ret_mem;
}
s32 func_8091DE8C_jp(Anmmem_c* memory,
                      PersonalID_c* pid) {
    if (func_8091DCB8_jp(pid, memory) == TRUE &&
        !mLd_NullCheckLandName(memory->land.name) &&
        mLd_CheckId(memory->land.id) == TRUE &&
        mLd_CheckCmpLandName(
            common_data.save.landInfo.name,
            memory->land.name) == TRUE &&
        common_data.save.landInfo.id == memory->land.id &&
        (!mLd_CheckCmpLandName(
             common_data.save.landInfo.name,
             memory->memoryPlayerId.landName) ||
         common_data.save.landInfo.id != memory->memoryPlayerId.landId)) {
        return TRUE;
    }

    return FALSE;
}
Anmmem_c* func_8091DF4C_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt) {
    Anmmem_c* ret_mem = NULL;
    s32 idx;
    Anmmem_c* mem_p = memory;
    s32 mem_cnt = 0;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (func_8091DE8C_jp(memory, pid) == TRUE) {
            mem_cnt = 1;
            ret_mem = memory;
            break;
        }

        memory++;
    }

    if (mem_cnt > 0) {
        idx = RANDOM(mem_cnt);
        memory = mem_p;

        for (i = 0; i < cnt; i++) {
            if (func_8091DE8C_jp(memory, pid) == TRUE) {
                if (idx <= 0) {
                    ret_mem = memory;
                    break;
                }

                idx--;
            }

            memory++;
        }
    }

    return ret_mem;
}
s32 func_8091E04C_jp(Anmmem_c* memory,
                      PersonalID_c* pid) {
    if (func_8091DCB8_jp(pid, memory) == TRUE &&
        !mLd_NullCheckLandName(memory->land.name) &&
        mLd_CheckId(memory->land.id) == TRUE &&
        mLd_CheckCmpLandName(
            common_data.save.landInfo.name,
            memory->land.name) == TRUE &&
        common_data.save.landInfo.id == memory->land.id &&
        mLd_CheckCmpLandName(
            common_data.save.landInfo.name,
            memory->memoryPlayerId.landName) == TRUE &&
        common_data.save.landInfo.id == memory->memoryPlayerId.landId) {
        return TRUE;
    }

    return FALSE;
}
Anmmem_c* func_8091E110_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt) {
    Anmmem_c* ret_mem = NULL;
    Anmmem_c* mem_p = memory;
    s32 idx;
    s32 mem_cnt = 0;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (func_8091E04C_jp(memory, pid) == TRUE) {
            mem_cnt++;
        }

        memory++;
    }

    if (mem_cnt > 0) {
        idx = RANDOM(mem_cnt);
        memory = mem_p;

        for (i = 0; i < cnt; i++) {
            if (func_8091E04C_jp(memory, pid) == TRUE) {
                if (idx <= 0) {
                    ret_mem = memory;
                    break;
                }

                idx--;
            }

            memory++;
        }
    }

    return ret_mem;
}
Anmmem_c* func_8091E200_jp(PersonalID_c* pid, Anmmem_c* memory, s32 cnt) {
    Anmmem_c* mem_p = memory;
    Anmmem_c* ret_mem = NULL;

    s32 mem_cnt = 0;
    s32 idx;
    s32 i;

    for (i = 0; i < cnt; i++) {


        if (func_8091DCB8_jp(pid, memory) == TRUE && !mLd_NullCheckLandName(memory->land.name) && mLd_CheckId(memory->land.id) == TRUE) {
            mem_cnt++;
        }

        memory++;
    }

    memory = mem_p;
    if (mem_cnt > 0) {
        idx = RANDOM(mem_cnt);

        for (i = 0; i < cnt; i++) {


            if (func_8091DCB8_jp(pid, memory) == TRUE && !mLd_NullCheckLandName(memory->land.name) && mLd_CheckId(memory->land.id) == TRUE) {
                if (idx == 0) {
                    ret_mem = memory;
                    break;
                }

                idx--;
            }

            memory++;
        }
    }

    return ret_mem;
}
Anmplmail_c* func_8091E33C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem) {
    PersonalID_c* pid = &player_mem->memoryPlayerId;
    Anmplmail_c* ret_mail = NULL;
    Anmmem_c* mem_p = memory;
    s32 mail_cnt = 0;
    s32 idx;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->letterInfo.exists == TRUE) {
            mail_cnt++;
        }

        memory++;
    }

    if (mail_cnt > 0) {
        memory = mem_p;
        idx = RANDOM(mail_cnt);

        for (i = 0; i < cnt; i++) {
            if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->letterInfo.exists == TRUE) {
                if (idx <= 0) {
                    ret_mail = &memory->letter;
                    *sel_mem_pp = memory;
                    break;
                }

                idx--;
            }

            memory++;
        }
    }

    return ret_mail;
}
Anmplmail_c* func_8091E484_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem) {
    PersonalID_c* pid = &player_mem->memoryPlayerId;
    Anmplmail_c* ret_mail = NULL;
    s32 idx = mNpc_GetAnimalMemoryBestFriend(memory, cnt);

    if (idx != -1) {
        memory = &memory[idx];

        if (memory->letterInfo.exists == TRUE && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId)) {
            ret_mail = &memory->letter;
            *sel_mem_pp = memory;
        }
    }

    return ret_mail;
}
Anmplmail_c* func_8091E51C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem) {
    Anmplmail_c* ret_mail = NULL;
    Anmmem_c* mem_p = memory;
    s8 friendship = 0;
    s32 mem_cnt = 0;
    s32 i;

    if (player_mem != NULL) {
        friendship = player_mem->friendship;
    }

    for (i = 0; i < cnt; i++) {
        if (!mNpc_CheckFreeAnimalMemory(memory) && memory->friendship > friendship && memory->letterInfo.exists == TRUE) {
            mem_cnt++;
        }

        memory++;
    }

    if (mem_cnt > 0) {
        memory = mem_p;
        mem_cnt = RANDOM(mem_cnt);

        for (i = 0; i < cnt; i++) {
            if (!mNpc_CheckFreeAnimalMemory(memory) && memory->friendship > friendship && memory->letterInfo.exists == TRUE) {
                if (mem_cnt <= 0) {
                    ret_mail = &memory->letter;
                    *sel_mem_pp = memory;
                    break;
                }

                mem_cnt--;
            }

            memory++;
        }
    }

    return ret_mail;
}
Anmplmail_c* func_8091E65C_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem) {
    PersonalID_c* pid = &player_mem->memoryPlayerId;
    Anmplmail_c* ret_mail = NULL;
    Anmmem_c* mem_p = memory;
    s32 mem_cnt = 0;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->friendship >= 80 && memory->letterInfo.exists == TRUE) {
            mem_cnt++;
        }

        memory++;
    }

    if (mem_cnt > 0) {
        memory = mem_p;
        mem_cnt = RANDOM(mem_cnt);

        for (i = 0; i < cnt; i++) {
            if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->friendship >= 80 && memory->letterInfo.exists == TRUE) {
                if (mem_cnt == 0) {
                    ret_mail = &memory->letter;
                    *sel_mem_pp = memory;
                    break;
                }

                mem_cnt--;
            }

            memory++;
        }
    }

    return ret_mail;
}
/* Native low-friendship letter selection; excludes the best friend. */
Anmplmail_c* func_8091E7BC_jp(Anmmem_c** sel_mem_pp, Anmmem_c* memory, s32 cnt, Anmmem_c* player_mem) {
    PersonalID_c* pid = &player_mem->memoryPlayerId;
    Anmplmail_c* ret_mail = NULL;
    Anmmem_c* mem_p = memory;
    s32 mem_cnt = 0;
    s32 mem_idx = -1;
    s32 idx;
    s32 i;

    for (i = 0; i < cnt; i++) {
        if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->friendship < 40 && memory->letterInfo.exists == TRUE) {
            mem_cnt++;
        }
        memory++;
    }
    if (mem_cnt > 0) {
        memory = mem_p;
        mem_cnt = RANDOM(mem_cnt);
        for (i = 0; i < cnt; i++) {
            if (!mNpc_CheckFreeAnimalMemory(memory) && !mPr_CheckCmpPersonalID(pid, &memory->memoryPlayerId) && memory->friendship < 40 && memory->letterInfo.exists == TRUE) {
                if (mem_cnt == 0) {
                    ret_mail = &memory->letter;
                    *sel_mem_pp = memory;
                    mem_idx = i;
                    break;
                }
                mem_cnt--;
            }
            memory++;
        }
    }
    if (ret_mail != NULL) {
        idx = mNpc_GetAnimalMemoryBestFriend(mem_p, cnt);
        if (idx != -1 && idx == mem_idx) {
            ret_mail = NULL;
            *sel_mem_pp = NULL;
        }
    }
    return ret_mail;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091E960_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091E9FC_jp.s")
void func_8091EA94_jp(Quest_Manager* manager) {
    extern void func_800BB6F0_jp(u16, s32);
    Npc* npc = (Npc*)*manager->client;
    Animal_c* client = npc->npcInfo.animal;
    func_800BB6F0_jp(common_data.save.fruit, 10);
    mLd_SetFreeStrLandMuraName(client->id.landName, 11);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 12, client->parentName, 6);
    mNpc_GetNpcWorldNameAnm(B_80921E08_jp, mNpc_GetOtherAnimalPersonalID(&client->id, 1));
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 13, B_80921E08_jp, 6);
}
void mQst_SetMemoryPlayerAndDateStrings(Anmmem_c* memory) {
    mLd_SetFreeStrLandMuraName(memory->memoryPlayerId.landName, 0xE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0xF,
                      memory->memoryPlayerId.playerName, PLAYER_NAME_LEN);
    mLd_SetFreeStrLandMuraName(memory->land.name, 0x10);
    mQst_SetYearFreeString(memory->lastSpeakTime.year, 0x11);
    mQst_SetMonthFreeString(memory->lastSpeakTime.month, 0x12);
    mQst_SetDayFreeString(memory->lastSpeakTime.day, 0x13);
}
void func_8091EBB8_jp(s32 (*convert)(lbRTC_ymd_t*, const lbRTC_ymd_t*), s32 monthIndex, s32 dayIndex, u8 month, u8 day) {
    lbRTC_ymd_t in;
    lbRTC_ymd_t out;
    in.year = common_data.time.rtcTime.year;
    in.month = month;
    in.day = day;
    convert(&out, &in);
    if (out.month == 13) {
        mMsg_Set_free_str(mMsg_Get_base_window_p(), monthIndex, D_80921BD8_jp, 5);
    } else {
        mQst_SetMonthFreeString(out.month, monthIndex);
    }
    mQst_SetDayFreeString(out.day, dayIndex);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091EC58_jp.s")
/* Native random furniture, wallpaper or carpet from normal pockets. */
s32 func_8091ED64_jp(u16* item) {
    u16* pocket = common_data.privateInfo->inventory.pockets;
    u32 count;
    s32 selected;
    s32 result = -1;
    s32 i;
    count = mPr_GetPossessionItemSumFGTypeWithCond_cancel(common_data.privateInfo, 1, mPr_ITEM_COND_NORMAL);
    count = mPr_GetPossessionItemSumItemCategoryWithCond_cancel(common_data.privateInfo, 6, mPr_ITEM_COND_NORMAL) + count;
    count = mPr_GetPossessionItemSumItemCategoryWithCond_cancel(common_data.privateInfo, 7, mPr_ITEM_COND_NORMAL) + count;
    if (count > 0) {
        selected = RANDOM(count);
        for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
            if (mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, i) == mPr_ITEM_COND_NORMAL &&
                (((*pocket & 0xF000) >> 12) == 1 || (((*pocket & 0xF000) >> 12) == 2 &&
                (((*pocket & 0xF00) >> 8) == 6 || ((*pocket & 0xF00) >> 8) == 7)))) {
                if (selected <= 0) {
                    *item = *pocket;
                    result = i;
                    break;
                }
                selected--;
            }
            pocket++;
        }
    }
    return result;
}
/* Native random fish or insect from normal pockets. */
s32 func_8091EEB0_jp(u16* item) {
    u16* pocket = common_data.privateInfo->inventory.pockets;
    s32 selected;
    u32 count;
    s32 result = -1;
    s32 i;
    count = mPr_GetPossessionItemSumItemCategoryWithCond_cancel(common_data.privateInfo, 0xD, mPr_ITEM_COND_NORMAL);
    count = mPr_GetPossessionItemSumItemCategoryWithCond_cancel(common_data.privateInfo, 3, mPr_ITEM_COND_NORMAL) + count;
    if (count > 0) {
        selected = RANDOM(count);
        for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
            if (mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, i) == mPr_ITEM_COND_NORMAL &&
                ((*pocket >= 0x2300 && *pocket <= 0x2320) || (*pocket >= 0x2D00 && *pocket <= 0x2D20))) {
                if (selected <= 0) {
                    *item = *pocket;
                    result = i;
                    break;
                }
                selected--;
            }
            pocket++;
        }
    }
    return result;
}
extern u16 B_80921DE0_jp[3];

void func_800BB6A0_jp(u16 item, s32 stringNo);

void func_800BC454_jp(u16* item, AnmPersonalID_c* pid,
                      s32 category, u16* existing, s32 count);

void func_8091EFDC_jp(QuestItemSelectFunc select,
                      Animal_c* animal, s32* table,
                      s32 count, s32 flag) {
    u16 item;
    s32 i;
    s32 category;

    B_80921DE8_jp.slot = select(&item);

    if (B_80921DE8_jp.slot >= 0) {
        func_800BB6A0_jp(item, 0);
        B_80921DE8_jp.items[0] = item;
    }

    for (i = 0; i < count; i++, table++) {
        category = *table;

        if (category == 5) {
            item = mFI_GetOtherFruit();
        } else if (category == 2) {
            bzero(B_80921DE0_jp, sizeof(B_80921DE0_jp));

            B_80921DE0_jp[0] = B_80921DE8_jp.items[0];
            B_80921DE0_jp[1] = B_80921DE8_jp.items[1];
            B_80921DE0_jp[2] = common_data.privateInfo->cloth.item;

            func_800BC454_jp(
                &item, &animal->id, category,
                B_80921DE0_jp, 3);
        } else {
            func_800BC454_jp(
                &item, &animal->id, category,
                B_80921DE8_jp.items, 2);
        }

        B_80921DE8_jp.items[i + 1] = item;
        func_800BB6A0_jp(item, i + 1);
    }

    if (flag == 0) {
        item = B_80921DE8_jp.items[RANDOM(count) + 1];
    } else {
        item = 0x2512;
    }

    B_80921DE8_jp.items[4] = item;
    func_800BB6A0_jp(item, 4);
}
void mQst_SetRandomAmountString(s32 min, s32 max, s32 round) {
    s32 amount = func_8091EC58_jp(min, max, round);
    B_80921DF0_jp = amount;
    mQst_SetNumberFreeString(amount, 0x13);
}
void mQst_SetItemsAndAmount(QuestItemSelectFunc select, Animal_c* animal,
                      s32* table, s32 count, s32 flag,
                      s32 min, s32 max, s32 round) {
    func_8091EFDC_jp(select, animal, table, count, flag);
    mQst_SetRandomAmountString(min, max, round);
}
void mQst_SetPocketItemByIndex(s32 index, s32 slot) {
    if (slot != -1) {
        u16 item = B_80921DFC_jp[index];
        mPr_SetPossessionItem(common_data.privateInfo, slot,
                              item,
                              mPr_ITEM_COND_NORMAL);
    }
}
void mQst_ClearMatchingPocketItem(s32 slot) {
    if (slot != -1 &&
        common_data.privateInfo->inventory.pockets[slot] ==
            B_80921DFC_jp[0]) {
        mPr_SetPossessionItem(common_data.privateInfo, slot, 0,
                              mPr_ITEM_COND_NORMAL);
    }
}
void mQst_DeductWalletAmount(void) {
    s32 money = common_data.privateInfo->inventory.wallet;

    money -= B_80921DF0_jp;
    if (money < 0) {
        money = 0;
    }

    common_data.privateInfo->inventory.wallet = money;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091F2E0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091F360_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091F3FC_jp.s")
void func_8091F458_jp(Quest_Manager* manager) {
    s32 slot = B_80921DE8_jp.slot;
    u8 present =
        mPr_GET_ITEM_COND(
            common_data.privateInfo->inventory.item_conditions,
            slot) & mPr_ITEM_COND_PRESENT;

    func_800B25F4_jp((Game_Play*)gamePT,
                     B_80921DE8_jp.items[0], 7, present, 0);
    mQst_ClearMatchingPocketItem(slot);
    manager->subTalkState = 10;
    manager->talkStep = 5;
}
void func_8091F4D4_jp(Quest_Manager* manager) {
    manager->target.item = ITM_MONEY_30000;
    manager->talkCommon(manager, 6);
    manager->subTalkState = 11;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    func_8091F2E0_jp();
    manager->talkStep = 5;
}
void func_8091F534_jp(Quest_Manager* manager, s32 index, s32 slot) {
    manager->target.item = B_80921DFC_jp[index];
    manager->talkCommon(manager, 6);
    manager->subTalkState = 11;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    mQst_SetPocketItemByIndex(index, slot);
    manager->talkStep = 5;
}
s32 func_8091F5B0_jp(Quest_Manager* manager, s32 index) {
    return func_8091E9FC_jp(manager, D_80921968_jp[index], 6, 2, 2);
}

s32 func_8091F5F4_jp(Quest_Manager* manager, s32 index) {
    s32 base = D_80921950_jp[index];
    return RANDOM(10) + base;
}

s32 func_8091F644_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DAF4_jp, D_80921980_jp[index],
                            &B_80921DF8_jp, 3);
}
s32 func_8091F690_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DA80_jp, D_80921998_jp[index],
                            &B_80921DF4_jp, 3);
}
s32 func_8091F6DC_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DB1C_jp, D_809219B0_jp[index],
                            &B_80921DF8_jp, 3);
}
s32 func_8091F728_jp(Quest_Manager* manager, s32 index) {
    s32 result;

    result = D_80921BE0_jp[func_8091D7B0_jp(D_80921930_jp, 5)](
        manager, index);
    if (result == -1) {
        result = D_80921BE0_jp[0](manager, index);
    }
    return result;
}

extern Anmmem_c* (*D_80921BF4_jp[3])(
    PersonalID_c*, Anmmem_c*, s32);
extern s32 D_80921A58_jp[];

s32 func_8091F7A4_jp(Quest_Manager* manager, s32 index) {
    Actor* client = *manager->client;
    PersonalID_c* pid = &common_data.privateInfo->playerId;
    Animal_c* animal = ((Npc*)client)->npcInfo.animal;
    Anmmem_c* memory = animal->memories;
    Anmmem_c* selected;
    s32 result = -1;
    s32 choice = RANDOM(3);

    selected = D_80921BF4_jp[choice](
        pid, memory, ANIMAL_MEMORY_NUM);

    if (selected != NULL) {
        result = D_80921A58_jp[index] + choice * 2;

        if (!selected->letterInfo.exists) {
            result++;
        } else {
            B_80921DE8_jp.mail = &selected->letter;
        }
    } else {
        selected = func_8091E200_jp(
            pid, memory, ANIMAL_MEMORY_NUM);

        if (selected != NULL) {
            result = 6;
            result += D_80921A58_jp[index];

            if (!selected->letterInfo.exists) {
                result++;
            } else {
                B_80921DE8_jp.mail = &selected->letter;
            }
        } else {
            s32 memoryIndex;

            selected = NULL;
            memoryIndex = mNpc_GetAnimalMemoryIdx(
                pid, memory, ANIMAL_MEMORY_NUM);

            if (memoryIndex != -1 &&
                memory[memoryIndex].friendship > 80) {
                result = 8;
                result += D_80921A58_jp[index];
            }
        }
    }

    B_80921DE8_jp.memory = selected;

    if (result == -1) {
        result = func_8091FD90_jp(manager, index);
        B_80921DE8_jp.memory = NULL;
        B_80921DE8_jp.mail = NULL;
    } else if (selected != NULL) {
        mQst_SetMemoryPlayerAndDateStrings(selected);
    }

    return result;
}
typedef Anmplmail_c* (*QuestMailSelectFunc)(
    Anmmem_c**, Anmmem_c*, s32, Anmmem_c*);

extern QuestMailSelectFunc D_80921C00_jp[6];
extern s32 D_80921A40_jp[6];

s32 func_8091F994_jp(Quest_Manager* manager, s32 index) {
    Actor* client = *manager->client;
    Animal_c* animal = ((Npc*)client)->npcInfo.animal;
    Anmmem_c* memory = animal->memories;
    s32 choice;
    Anmplmail_c* mail;
    s32 result = -1;

    choice = mQst_GetRandom(6);

    mail = D_80921C00_jp[choice](
        &B_80921DE8_jp.memory, memory,
        ANIMAL_MEMORY_NUM, *manager->memory);

    if (mail == NULL) {
        B_80921DE8_jp.memory = NULL;

        if (choice != 0) {
            mail = func_8091E33C_jp(
                &B_80921DE8_jp.memory, memory,
                ANIMAL_MEMORY_NUM, *manager->memory);
            choice = 0;
        }
    }

    if (mail != NULL) {
        s32 base = D_80921A40_jp[index];

        result = base + choice;
        B_80921DE8_jp.mail = mail;

        if (B_80921DE8_jp.memory != NULL) {
            mQst_SetMemoryPlayerAndDateStrings(
                B_80921DE8_jp.memory);
        }
    }

    return result;
}
s32 func_8091FA90_jp(Quest_Manager* manager, s32 index) {
    s32 base = D_80921AD0_jp[index];
    return RANDOM(10) + base;
}

s32 func_8091FAE0_jp(Quest_Manager* manager, s32 index) {
    return func_8091E9FC_jp(manager, D_80921AE8_jp[index], 6, 2, 2);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091FB24_jp.s")
s32 func_8091FBC0_jp(Quest_Manager* manager, s32 index) {
    s32 month = common_data.time.rtcTime.month - 1;

    if (month < 0 || month >= 12) {
        month = 0;
    }
    return D_80921B18_jp[index] + D_80921C18_jp[month];
}

s32 func_8091FC10_jp(Quest_Manager* manager, s32 index) {
    return D_80921C48_jp[func_8091D7B0_jp(D_8092194C_jp, 4)](
        manager, index);
}
s32 func_8091FC60_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DAF4_jp, D_80921A70_jp[index],
                            &B_80921DF8_jp, 5);
}
s32 func_8091FCAC_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DA80_jp, D_80921A88_jp[index],
                            &B_80921DF4_jp, 5);
}
s32 func_8091FCF8_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DB1C_jp, D_80921AB8_jp[index],
                            &B_80921DF8_jp, 5);
}
s32 func_8091FD44_jp(Quest_Manager* manager, s32 index) {
    return func_8091DBBC_jp(func_8091DB68_jp, D_80921AA0_jp[index],
                            &B_80921DF4_jp, 5);
}
s32 func_8091FD90_jp(Quest_Manager* manager, s32 index) {
    return D_80921C58_jp[func_8091D7B0_jp(D_80921948_jp, 4)](
        manager, index);
}
s32 func_8091FDE0_jp(Quest_Manager* manager, s32 index) {
    s32 result;

    result = D_80921C68_jp[func_8091D7B0_jp(D_80921944_jp, 4)](
        manager, index);

    if (result == -1) {
        result = func_8091FC10_jp(manager, index);
    }

    return result;
}
s32 func_8091FE50_jp(Quest_Manager* manager, s32 index) {
    s32 base = D_80921A10_jp[index];

    return mQst_GetRandom(5) + base;
}
s32 func_8091FE8C_jp(Quest_Manager* manager, s32 index) {
    s32 base = D_80921A28_jp[index];

    return mQst_GetRandom(3) + base;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_8091FEC8_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_80920060_jp.s")
s32 func_80920258_jp(Quest_Manager* manager, s32 index) {
    s32 result;

    result = D_80921C78_jp[func_8091D7B0_jp(D_80921940_jp, 2)](
        manager, index);

    if (result == -1) {
        result = func_80920060_jp(manager, index);

    }
    if (result == -1) {
        result = func_8091FE50_jp(manager, index);
    }

    return result;
}
s32 func_809202E0_jp(Quest_Manager* manager, s32 index) {
    s32 result;

    if (!mLd_PlayerManKindCheck() &&
        func_8091DC1C_jp(manager) == 1) {
        result = func_8091FE8C_jp(manager, index);
    } else {
        result = func_80920258_jp(manager, index);
    }
    return result;
}

s32 func_80920348_jp(Quest_Manager* manager, s32 index) {
    return D_80921C80_jp[func_8091D7B0_jp(D_8092193C_jp, 2)](
        manager, index);
}
s32 func_80920398_jp(Quest_Manager* manager, s32 index) {
    return D_80921C88_jp[func_8091D7B0_jp(D_80921938_jp, 2)](
        manager, index);
}
void func_809203E8_jp(s32* message, s32 hint, s32 index) {
    *message = index * 10 + hint + 0x841;
}

s32 func_80920408_jp(s32 index) {
    s32 hint;
    s32 message = -1;

    hint = mPr_GetFirstJobHintTime(common_data.privateInfo);
    func_809203E8_jp(&message, hint, index);
    return message;
}

/* GameCube aQMgr_order_change_roof_color; native immediate outlook palette change. */
void func_8092044C_jp(Quest_Manager* manager) {
    extern s32 mHS_get_arrange_idx(s32);
    u16* order = manager->order;
    mHm_hs_c* home = NULL;
    u8 color = 0;
    if (order[1] > 0 && order[1] <= 16) {
        color = order[1] - 1;
    }
    if (common_data.playerNumber < 4) {
        home = &common_data.save.homes[mHS_get_arrange_idx(common_data.playerNumber)];
    }
    if (home != NULL) {
        home->unk_024 = color;
    }
}
void func_809204F0_jp(Quest_Manager* manager) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    func_8009D510_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 1;
    manager->talkStep = 7;
}

void func_80920540_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 100, 3000, 1);
}
void func_80920590_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 1000, 5000, 1);
}
void func_809205E0_jp(Animal_c* animal) {
    s32 money = common_data.privateInfo->inventory.wallet;

    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, money, money, 0);
}
void func_80920630_jp(Animal_c* animal) {
    s32 money = common_data.privateInfo->inventory.wallet;

    money /= 2;
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, money, money, 0);
}
void func_80920690_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 3000, 3000, 0);
}
void func_809206DC_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 1000, 1000, 0);
}
void func_80920728_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091EEB0_jp, animal, D_80921B3C_jp,
                     3, 0, 100, 3000, 1);
}
void func_80920778_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 1, 100, 3000, 1);
}
void func_809207CC_jp(Animal_c* animal) {
    s32 money = common_data.privateInfo->inventory.wallet;

    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 1, money, money, 1);
}
void func_80920824_jp(Animal_c* animal) {
    s32 money = common_data.privateInfo->inventory.wallet;

    money /= 2;
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 1, money, money, 1);
}
void func_8092088C_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091EEB0_jp, animal, D_80921B3C_jp,
                     3, 1, 100, 3000, 1);
}
void func_809208E0_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 100, 500, 1);
}
void func_80920930_jp(Animal_c* animal) {
    mQst_SetItemsAndAmount(func_8091ED64_jp, animal, D_80921B30_jp,
                     3, 0, 1000, 2000, 1);
}
void func_80920980_jp(Animal_c* animal) {
    mQst_SetRandomAmountString(3000, 5000, 1);
}
void func_809209AC_jp(Animal_c* animal) {
    mQst_SetRandomAmountString(2000, 2999, 1);
}
void func_809209D8_jp(Animal_c* animal) {
    mQst_SetRandomAmountString(1000, 1999, 1);
}
void func_80920A04_jp(Animal_c* animal) {
    mQst_SetRandomAmountString(100, 999, 1);
}
void mQst_DispatchItemAmountSetup(Quest_Manager* manager) {
    s32 index = manager->order[1] - 1;

    D_80921C90_jp[index](((Npc*)*manager->client)->npcInfo.animal);
}
void func_80920A74_jp(Quest_Manager* manager, s32 index) {
    mQst_SetPocketItemByIndex(index, B_80921DF8_jp);
    manager->target.item = B_80921DFC_jp[index];
    manager->talkCommon(manager, 6);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 11;
    manager->talkStep = 5;
}
void func_80920AF4_jp(Quest_Manager* manager) {
    func_80920A74_jp(manager, 1);
}
void func_80920B14_jp(Quest_Manager* manager) {
    func_80920A74_jp(manager, 2);
}
void func_80920B34_jp(Quest_Manager* manager) {
    func_80920A74_jp(manager, 3);
}
void func_80920B54_jp(Quest_Manager* manager) {
    func_80920A74_jp(manager, 4);
}
void func_80920B74_jp(Quest_Manager* manager) {
    func_8091F360_jp(manager, 1);
}
void func_80920B94_jp(Quest_Manager* manager) {
    func_8091F360_jp(manager, 2);
}
void func_80920BB4_jp(Quest_Manager* manager) {
    func_8091F360_jp(manager, 3);
}
void func_80920BD4_jp(Quest_Manager* manager) {
    func_8091F360_jp(manager, 4);
}
void func_80920BF4_jp(Quest_Manager* manager) {
    func_8091F3FC_jp(manager);
}
void func_80920C14_jp(Quest_Manager* manager) {
    func_8091F3FC_jp(manager);
}
void func_80920C34_jp(Quest_Manager* manager) {
    func_8091F3FC_jp(manager);
}
void func_80920C54_jp(Quest_Manager* manager) {
    func_8091F3FC_jp(manager);
}
void func_80920C74_jp(Quest_Manager* manager) {
    func_8091F458_jp(manager);
}
void func_80920C94_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 1, B_80921DF4_jp);
}
void func_80920CBC_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 2, B_80921DF4_jp);
}
void func_80920CE4_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 3, B_80921DF4_jp);
}
void func_80920D0C_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 4, B_80921DF4_jp);
}
void func_80920D34_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 1, B_80921DF8_jp);
}
void func_80920D5C_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 2, B_80921DF8_jp);
}
void func_80920D84_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 3, B_80921DF8_jp);
}
void func_80920DAC_jp(Quest_Manager* manager) {
    func_8091F534_jp(manager, 4, B_80921DF8_jp);
}
void func_80920DD4_jp(Quest_Manager* manager) {
    func_8091F4D4_jp(manager);
}
void mQst_DispatchTransaction(Quest_Manager* manager) {
    s32 index = manager->order[1];

    if (index > 0 && index < 23) {
        index--;
        D_80921CD4_jp[index](manager);
    }
}
void func_80920E38_jp(Quest_Manager* manager) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    func_8009D510_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 1;
    manager->talkStep = 2;
}

void func_80920E88_jp(Quest_Manager* manager) {
    s32 amount = manager->order[1];
    Anmmem_c* memory = *manager->memory;

    if (amount > 100) {
        amount = 100 - amount;
    }
    if (memory != NULL) {
        mNpc_AddFriendship(memory, amount);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00815B70/ovl__00815B70/func_80920ECC_jp.s")
void func_80920F20_jp(Quest_Manager* manager) {
    s32 order = manager->order[1];
    s32 (*convert)(lbRTC_ymd_t*, const lbRTC_ymd_t*) = lbRk_ToSeiyouReki;
    if (order == 1) {
        func_8091EBB8_jp(convert, 11, 12, 8, 15);
        func_8091EBB8_jp(convert, 13, 14, 9, 13);
        func_8091EBB8_jp(lbRk_ToKyuuReki, 15, 16, common_data.time.rtcTime.month, common_data.time.rtcTime.day);
    }
}
void func_80920FAC_jp(Quest_Manager* manager) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    func_8009D510_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 1;
    manager->talkStep = 6;
}

void func_80920FFC_jp(char* buffer, s32 index, s32 base, f32 count) {
    mString_Load_StringFromRom(buffer, 10,
        (s32)(fqrand() * count) + base);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), index, buffer, 10);
}

void func_8092106C_jp(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        func_80920FFC_jp(B_80921E08_jp, i, D_80921D2C_jp[i], 32.0f);
    }
}

/* Native random numeric item substitution; conversion precedes adding the minimum. */
void func_809210E8_jp(char* str, s32 index, u32 min, u32 max) {
    mQst_SetNumberItemString(str, (u32)(fqrand() * (max - min)) + min, index);
}
typedef struct {
    char text[10];
} QuestShopString;
extern QuestShopString D_80921D40_jp;
extern s32 func_800C165C_jp(void);
void func_809211D8_jp(void) {
    QuestShopString str = D_80921D40_jp;
    s32 level;
    func_809210E8_jp(B_80921E08_jp, 0, 1, 10);
    func_809210E8_jp(B_80921E08_jp, 1, 10, 99);
    func_809210E8_jp(B_80921E08_jp, 2, 0, 9);
    level = func_800C165C_jp();
    mString_Load_StringFromRom(str.text + 6, 4, 0x454 + level);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 3, str.text, 10);
    func_80920FFC_jp(B_80921E08_jp, 4, 0x434, 32.0f);
}
void func_809212A8_jp(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        func_80920FFC_jp(B_80921E08_jp, i, D_80921D4C_jp[i], 32.0f);
    }
}

typedef struct {
    u8 month;
    u8 day;
} QuestMonthDay;
extern QuestMonthDay D_80921D58_jp[];
extern s32 D_80921D70_jp[];
void func_80921324_jp(void) {
    PrivateBirthday* birthday = &common_data.privateInfo->birthday;
    QuestMonthDay* date = D_80921D58_jp;
    s32 constellation;
    s32 i;
    for (i = 0; i < 2; i++) {
        func_80920FFC_jp(B_80921E08_jp, i, D_80921D70_jp[i], 12.0f);
    }
    constellation = 0;
    for (i = 0; i < 12; i++, date++) {
        if (birthday->month < date->month ||
            (birthday->month == date->month && birthday->day <= date->day)) {
            constellation = i;
            break;
        }
    }
    constellation -= 3;
    if (constellation < 0) {
        constellation += 12;
    }
    mString_Load_StringFromRom(B_80921E08_jp, 10, 0x494 + constellation);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 2, B_80921E08_jp, 10);
    mQst_SetNumberItemString(B_80921E08_jp, birthday->month, 3);
    mQst_SetNumberItemString(B_80921E08_jp, birthday->day, 4);
}
void func_80921464_jp(Quest_Manager* manager) {
    s32 index = manager->order[1] - 1;
    D_80921D78_jp[index]();
}

extern void func_8009DBA4_jp(MessageWindow*, s32);

void func_8092149C_jp(Quest_Manager* manager) {
    Actor* client = *manager->client;
    Animal_c* animal = ((Npc*)client)->npcInfo.animal;
    s32 looks = mNpc_GetNpcLooks(client);
    u32 playerEvent;
    s32 message;

    func_8009E9F8_jp(mMsg_Get_base_window_p());
    func_8091D868_jp(&B_80921DE8_jp);

    manager->subTalkState = 7;
    manager->talkStep = 1;

    playerEvent = 0x20000002 + common_data.playerNumber;
    func_8091EA94_jp(manager);

    if (!mLd_PlayerManKindCheck() &&
        ((mEv_CheckFirstJob() == TRUE &&
          !func_8007D318_jp(playerEvent)) ||
         mPr_CheckFirstJobHint(common_data.privateInfo) != TRUE)) {
        message = func_80920408_jp(looks);
        mPr_AddFirstJobHint(common_data.privateInfo);
    } else {
        if (animal->mood == 1) {
            message = func_8091F728_jp(manager, looks);
        } else {
            message = func_80920398_jp(manager, looks);
        }
    }

    manager->message = message;
    func_8009DBA4_jp(mMsg_Get_base_window_p(), manager->message);
    func_8009E9C0_jp(mMsg_Get_base_window_p());
}
void func_809215E4_jp(Quest_Manager* manager) {
    s32 index = manager->order[0];
    D_80921D88_jp[index](manager);
}
/* Native letter viewer. The separate BSS labels identify mailType and sender name. */
extern Mail_c B_80921E90_jp;
extern u8 B_80921EB8_jp;
extern u8 B_80921EA2_jp[];
void func_80921618_jp(Quest_Manager* manager) {
    Submenu* submenu = manager->submenu;
    Actor* client = *manager->client;
    Animal_c* animal = ((Npc*)client)->npcInfo.animal;
    mMl_clear_mail(&B_80921E90_jp);
    if (B_80921DE8_jp.memory != NULL) {
        mNpc_AnimalMail2Mail(&B_80921E90_jp, B_80921DE8_jp.mail, &(*manager->memory)->memoryPlayerId, &animal->id);
        B_80921EB8_jp = 0;
    } else {
        mNpc_AnimalMail2Mail(&B_80921E90_jp, B_80921DE8_jp.mail, NULL, &animal->id);
        B_80921EB8_jp = 0;
        mem_clear(B_80921EA2_jp, PLAYER_NAME_LEN, 0x20);
    }
    mSM_open_submenu_new(submenu, 12, 1, 0, (s32)&B_80921E90_jp);
    manager->subTalkState = 4;
    manager->talkStep = 3;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}
void func_80921704_jp(Quest_Manager* manager) {
    mSM_open_submenu(manager->submenu, 9, 0, 0);
    manager->subTalkState = 4;
    manager->talkStep = 3;
}

void func_8092174C_jp(Quest_Manager* manager) {
    Npc* npc = (Npc*)*manager->client;
    Animal_c* animal = npc->npcInfo.animal;
    mSM_open_submenu_new(manager->submenu, 4, 2, 0,
                         (s32)animal->catchphrase);
    manager->subTalkState = 4;
    manager->talkStep = 3;
}
void func_809217A8_jp(Quest_Manager* manager) {
    func_8009E9F8_jp(mMsg_Get_base_window_p());
    func_8009E9C0_jp(mMsg_Get_base_window_p());
    func_8009D620_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 7;
    manager->talkStep = 1;
}

void func_80921808_jp(Quest_Manager* manager) {
    manager->talkCommon(manager, 6);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    manager->subTalkState = 6;
    manager->talkStep = 5;
}

void func_80921858_jp(Quest_Manager* manager) {
    manager->subTalkState = 7;
    manager->talkStep = 1;
}

void func_80921870_jp(Quest_Manager* manager) {
    func_8091D868_jp(&B_80921DE8_jp);
    manager->subTalkState = 7;
    manager->talkStep = 1;
}
void func_809218AC_jp(Quest_Manager* manager) {
    func_80921870_jp(manager);
    func_8091EA94_jp(manager);
    B_80921DF8_jp = func_8091DAF4_jp();
}
void func_809218E8_jp(Quest_Manager* manager) {
    s32 index = manager->talkStep;
    D_80921DB0_jp[index](manager);
    manager->talkState = 1;
}
