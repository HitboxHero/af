#include "global.h"
#include "m_event.h"
#include "m_common_data.h"
#include "m_private.h"
#include "m_time.h"

/* Original event kind packs a three-bit group and a 29-bit subtype.
 * Valid native flag indices within a group are 0-31. */
#define mEv_GET_TYPE(kind) (((u32)(kind) & 0xE0000000U) >> 29)
#define mEv_GET_SUBTYPE(kind) ((u32)(kind) & 0x1FFFFFFFU)
#define mEv_EVENT_TYPE_NUM 7
#define mEv_SAVED_EVENT 1

enum {
    mEv_SAVED_FIRSTJOB_PLR0 = 0x20000002,
    mEv_SAVED_FIRSTINTRO_PLR0 = 0x20000006,
    mEv_SAVED_HRAWAIT_PLR0 = 0x2000000A,
    mEv_SAVED_HRATALK_PLR0 = 0x2000000E,
    mEv_SAVED_FJOPENQUEST_PLR0 = 0x20000012,
    mEv_SAVED_GATEWAY_PLR0 = 0x20000016
};

typedef struct EventRuntimeRecord {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} EventRuntimeRecord; // size = 0x18

typedef char EventRuntimeRecord_size_check[(sizeof(EventRuntimeRecord) == 0x18) ? 1 : -1];
typedef char EventSaveInfo_size_check[(sizeof(EventSaveInfo) == 0x9C) ? 1 : -1];
typedef char EventSaveInfo_flags_offset[(offsetof(EventSaveInfo, flags) == 0x98) ? 1 : -1];
typedef char EventSaveInfo_peddler_offset[(offsetof(EventSaveInfo, peddlerSpokenIds) == 0x48) ? 1 : -1];

extern u32 B_8013A0E0_jp[mEv_EVENT_TYPE_NUM];
extern s32 B_8013A0FC_jp;
extern EventRuntimeRecord B_8013A100_jp;
extern s32 B_8013A118_jp;
extern s32 D_80104F94_jp;

void func_8007D140_jp(EventSaveInfo*);
void func_8007D180_jp(PersonalID_c*);
void func_8007D470_jp(EventRuntimeRecord*);
void func_8007D4A0_jp(void);
void func_8007D460_jp(void);
void func_8007DA64_jp(void);
s32 func_8007D4C4_jp(EventRuntimeRecord*);
void func_8007D4F4_jp(EventRuntimeRecord*, EventRuntimeRecord*);


/* GameCube mEv_ClearSpecialEvent; native 0x3C-byte event payload. */
void func_8007D140_jp(EventSaveInfo* info) {
    *(s32*)(info->unk00 + 8) = -1;
    bzero((u8*)info + 0xC, 0x3C);
    bzero(common_data.unk10584, sizeof(common_data.unk10584));
}

/* GameCube mEv_ClearEventKabuPeddler */
void func_8007D180_jp(PersonalID_c* spokenIds) {
    if (spokenIds != NULL) {
        mPr_ClearAnyPersonalID(spokenIds, 5);
    }
}

void mEv_ClearEventSaveInfo(EventSaveInfo* info) {
    func_8007D140_jp(info);
    func_8007D180_jp(info->peddlerSpokenIds);
    info->flags = 0;
}

void mEv_ClearEventInfo(void) {
    u32* flags = B_8013A0E0_jp;
    s32 i;
    for (i = 0; i < mEv_EVENT_TYPE_NUM; i++, flags++) {
        *flags = 0;
    }
    func_8007D4A0_jp();
    if (*(s32*)(common_data.save.eventSaveInfo.unk00 + 8) != -1) {
        func_8007DA64_jp();
    }
    func_8007D42C_jp();
    func_8007D460_jp();
    B_8013A0E0_jp[mEv_SAVED_EVENT] = common_data.save.eventSaveInfo.flags;
}

/* GameCube mEv_EventON */
void func_8007D25C_jp(u32 kind) {
    u32 type = mEv_GET_TYPE(kind);
    if (type < mEv_EVENT_TYPE_NUM) {
        u32* flags = &B_8013A0E0_jp[type];
        *flags |= 1U << mEv_GET_SUBTYPE(kind);
        if (type == mEv_SAVED_EVENT) {
            common_data.save.eventSaveInfo.flags = *flags;
        }
    }
}

/* GameCube mEv_EventOFF */
void func_8007D2B8_jp(u32 kind) {
    u32 type = mEv_GET_TYPE(kind);
    if (type < mEv_EVENT_TYPE_NUM) {
        u32* flags = &B_8013A0E0_jp[type];
        u32 mask = 1U << mEv_GET_SUBTYPE(kind);
        *flags &= ~mask;
        if (type == mEv_SAVED_EVENT) {
            common_data.save.eventSaveInfo.flags = *flags;
        }
    }
}

/* GameCube mEv_CheckEvent */
s32 func_8007D318_jp(u32 kind) {
    u32 type = mEv_GET_TYPE(kind);
    s32 result = FALSE;
    if (type < mEv_EVENT_TYPE_NUM) {
        if ((B_8013A0E0_jp[type] >> mEv_GET_SUBTYPE(kind)) & 1) {
            result = TRUE;
        }
    }
    return result;
}

/* GameCube mEv_ClearPersonalEventFlag; no later April Fools data in N64. */
void func_8007D36C_jp(s32 player) {
    func_8007D2B8_jp(mEv_SAVED_FIRSTJOB_PLR0 + player);
    func_8007D2B8_jp(mEv_SAVED_FIRSTINTRO_PLR0 + player);
    func_8007D2B8_jp(mEv_SAVED_HRAWAIT_PLR0 + player);
    func_8007D2B8_jp(mEv_SAVED_HRATALK_PLR0 + player);
    func_8007D2B8_jp(mEv_SAVED_FJOPENQUEST_PLR0 + player);
    func_8007D2B8_jp(mEv_SAVED_GATEWAY_PLR0 + player);
}

u32 func_8007D3F0_jp(s32 type) {
    u32 flags = B_8013A0E0_jp[type];
    return flags;
}

s32 func_8007D408_jp(void) {
    s32 flag = B_8013A0FC_jp;
    return flag;
}

void func_8007D418_jp(void) {
    B_8013A0FC_jp = TRUE;
}

void func_8007D42C_jp(void) {
    B_8013A0FC_jp = FALSE;
}

s32 func_8007D43C_jp(void) {
    s32 flag = B_8013A118_jp;
    return flag;
}

void func_8007D44C_jp(void) {
    B_8013A118_jp = TRUE;
}

void func_8007D460_jp(void) {
    B_8013A118_jp = FALSE;
}

void func_8007D470_jp(EventRuntimeRecord* record) {
    record->unk00 = 0;
    record->unk04 = 0;
    record->unk08 = 0;
    record->unk0C = 0;
    record->unk10 = 0;
    record->unk14 = 0;
}

/* Native stub; argument meaning is not yet known. */
s32 func_8007D490_jp(s32 arg) {
    return FALSE;
}

void func_8007D4A0_jp(void) {
    func_8007D470_jp(&B_8013A100_jp);
}

s32 func_8007D4C4_jp(EventRuntimeRecord* record) {
    return record->unk00;
}

s32 func_8007D4D0_jp(void) {
    return func_8007D4C4_jp(&B_8013A100_jp);
}

void func_8007D4F4_jp(EventRuntimeRecord* dest, EventRuntimeRecord* src) {
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->unk0C = src->unk0C;
    dest->unk10 = src->unk10;
    dest->unk14 = src->unk14;
}

void func_8007D52C_jp(EventRuntimeRecord* record) {
    func_8007D4F4_jp(&B_8013A100_jp, record);
}

void func_8007D554_jp(EventRuntimeRecord* record) {
    func_8007D4F4_jp(record, &B_8013A100_jp);
}

void func_8007D578_jp(void) {
    B_8013A100_jp.unk04 = TRUE;
}

void func_8007D58C_jp(void) {
    B_8013A100_jp.unk04 = FALSE;
}

/* GameCube mEv_SetFirstJob */
void func_8007D59C_jp(void) {
    u32 player = common_data.playerNumber;
    if (player < 4) {
        func_8007D25C_jp(mEv_SAVED_FIRSTJOB_PLR0 + player);
    }
}

s32 mEv_CheckRealArbeit(void) {
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < 4 && (func_8007D318_jp(mEv_SAVED_FIRSTJOB_PLR0 + player) == TRUE ||
                       func_8007D318_jp(mEv_SAVED_HRAWAIT_PLR0 + player) == TRUE)) {
        result = TRUE;
    }
    return result;
}

/* GameCube mEv_CheckArbeit */
s32 func_8007D650_jp(void) {
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < 4 && (func_8007D318_jp(mEv_SAVED_FIRSTJOB_PLR0 + player) == TRUE ||
                       func_8007D318_jp(mEv_SAVED_HRAWAIT_PLR0 + player) == TRUE ||
                       func_8007D318_jp(mEv_SAVED_HRATALK_PLR0 + player) == TRUE)) {
        result = TRUE;
    }
    return result;
}

s32 mEv_CheckFirstJob(void) {
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < 4) {
        if (func_8007D318_jp(mEv_SAVED_FIRSTJOB_PLR0 + player) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

/* GameCube mEv_UnSetFirstJob */
void func_8007D734_jp(void) {
    u32 player = common_data.playerNumber;
    if (player < 4) {
        func_8007D2B8_jp(mEv_SAVED_FIRSTJOB_PLR0 + player);
        func_8007D25C_jp(mEv_SAVED_HRAWAIT_PLR0 + player);
    }
}

/* GameCube mEv_SetFirstIntro */
void func_8007D784_jp(void) {
    u32 player = common_data.playerNumber;
    if (player < 4) {
        func_8007D25C_jp(mEv_SAVED_FIRSTINTRO_PLR0 + player);
    }
}

s32 mEv_CheckFirstIntro(void) {
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < 4) {
        if (func_8007D318_jp(mEv_SAVED_FIRSTINTRO_PLR0 + player) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

/* GameCube mEv_UnSetFirstIntro */
void func_8007D810_jp(void) {
    u32 player = common_data.playerNumber;
    if (player < 4) {
        func_8007D2B8_jp(mEv_SAVED_FIRSTINTRO_PLR0 + player);
    }
}

/* GameCube mEv_SetGateway */
void mEv_SetGateway(void) {
    u32 player = common_data.playerNumber;
    if (player < 5) {
        func_8007D25C_jp(mEv_SAVED_GATEWAY_PLR0 + player);
    }
}

/* GameCube mEv_CheckGateway */
s32 func_8007D880_jp(void) {
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < 5) {
        if (func_8007D318_jp(mEv_SAVED_GATEWAY_PLR0 + player) == TRUE) {
            result = TRUE;
        }
    }
    return result;
}

/* GameCube mEv_UnSetGateway */
void mEv_UnSetGateway(void) {
    u32 player = common_data.playerNumber;
    if (player < 5) {
        func_8007D2B8_jp(mEv_SAVED_GATEWAY_PLR0 + player);
    }
}

s32 mEv_CheckTitleDemo(void) {
    return D_80104F94_jp;
}

s32 mEv_SetTitleDemo(s32 demo) {
    D_80104F94_jp = demo;
    return demo;
}

/* Native first-job completion condition, before the first introduction flag. */
s32 func_8007D930_jp(void) {
    QuestErrand* errand;
    u32 player = common_data.playerNumber;
    s32 result = FALSE;
    if (player < PLAYER_NUM) {
        errand = mQst_GetFirstJobData();
        if (func_8007D650_jp() == TRUE && !mEv_CheckFirstIntro()) {
            if (errand != NULL && errand->base.questType == 1 &&
                errand->base.questKind == 14) {
                result = TRUE;
            }
        }
    }
    return result;
}

/* GameCube mEv_RenewalDataEveryDay */
void func_8007D9C8_jp(void) {
    if (mTM_check_renew_time(1) == TRUE) {
        s32 i;
        for (i = 0; i < 4; i++) {
            u32 event = mEv_SAVED_HRAWAIT_PLR0 + i;
            if (func_8007D318_jp(event) == TRUE) {
                func_8007D2B8_jp(event);
                func_8007D25C_jp(mEv_SAVED_HRATALK_PLR0 + i);
            }
        }
    }
}

void func_8007DA64_jp(void) {
}

void mEv_GetEventWeather(s16* weather, s16* intensity) {
    *intensity = 3;
    if (mEv_check_schedule(0x43)) {
        *weather = 0;
    } else if (mEv_check_schedule(0x44)) {
        *weather = 2;
    } else {
        *weather = -1;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DACC_jp.s")

/* Month length for the current RTC year, including Gregorian leap years. */
s32 func_8007DB20_jp(u8 month) {
    typedef struct EventMonthDays {
        u8 days[12];
    } EventMonthDays;
    extern EventMonthDays D_80104FBC_jp;
    EventMonthDays monthDays = D_80104FBC_jp;
    u16 year = common_data.time.rtcTime.year;

    if (month != 2) {
        return monthDays.days[month - 1];
    }
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        return 29;
    }
    return 28;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DBB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DD84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DDE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DE2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DF04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A0DE0/func_8007DF98_jp.s")

/* First set hour in the 24-hour event mask. */
s32 func_8007E0FC_jp(u32 mask) {
    s32 hour = 0;
    if ((mask & 0xFFFFFF) == 0) {
        return -1;
    }
    for (hour = 0; hour < 24; hour++, mask >>= 1) {
        if (mask & 1) {
            break;
        }
    }
    return hour;
}
