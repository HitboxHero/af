#include "global.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_kankyo.h"
#include "libc64/qrand.h"
#include "overlays/actors/ovl_Set_Manager/ac_set_manager.h"

#include "overlays/managers/spawn_manager.h"

extern SpawnList D_80930200_jp[][4], D_809303A0_jp[];
extern s32 func_8092E920_jp(s32);
void func_8092DBC0_jp(SpawnData* data);
void func_8092DBE4_jp(SpawnTime* time, lbRTC_time_c* rtc);
void func_8092DFC0_jp(SpawnInfo* dst, SpawnInfo* src, s32 count);
void func_8092E01C_jp(SpawnInfo* dst, s32 count);
s32 func_8092DC30_jp(Set_Manager* manager);
void func_8092DCEC_jp(SpawnInfo* dst, u8* count, s32 month, s32 day, s32 period);
void func_8092DE38_jp(Set_Manager* manager, SpawnInfo* dst, u8* count, s32 month, s32 period);
s32 func_8092E040_jp(s32 hour);
void func_8092E0B0_jp(SpawnInfo* dst, u8* count, s32 month, s32 day, s32 hour);
void func_8092E0FC_jp(Set_Manager* manager, SpawnInfo* dst, u8* count, s32 month, s32 hour);
s32 func_8092E3B4_jp(u8 area, s32* block);
s32 func_8092EA18_jp(Set_Manager* manager, s32 month, s32 day, s32 hour);

void func_8092DBC0_jp(SpawnData* data) {
    data->type = 0;
    data->unitX = 0xFF;
    data->unitZ = 0xFF;
    data->shouldSpawn = FALSE;
    data->extraData = -1;
}

void func_8092DBE4_jp(SpawnTime* time, lbRTC_time_c* rtc) {
    time->month = rtc->month;
    time->hour = rtc->hour;
}

s32 func_8092DBFC_jp(u8* previous, lbRTC_time_c* now) {
    s32 result = 0;

    if (now->month != previous[0] ||
        now->hour != previous[1]) {
        result = 1;
    }

    return result;
}

s32 func_8092DC30_jp(Set_Manager* manager) {
    u8 location = common_data.fish_location;
    if (mFI_CheckBlockKind(manager->playerPos.nextBx, manager->playerPos.nextBz, 0x8000) && location == 0) return TRUE;
    if (mFI_CheckBlockKind(manager->playerPos.nextBx, manager->playerPos.nextBz, 0x200) && location == 1) return TRUE;
    if (mFI_CheckBlockKind(manager->playerPos.nextBx, manager->playerPos.nextBz, 0x100) && location == 2) return TRUE;
    return FALSE;
}

void func_8092DCEC_jp(SpawnInfo* dst, u8* count, s32 monthIndex, s32 day, s32 period) {
    SpawnList* list;
    s32 i;
    s32 n;
    if (monthIndex == 8 && day >= 16 && day < 31) list = &D_809303A0_jp[period];
    else list = &D_80930200_jp[monthIndex][period];
    *count = n = list->count;
    for (i = 0; i < n; i++) dst[i] = list->info[i];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092DE38_jp.s")

void func_8092DFC0_jp(SpawnInfo* dst, SpawnInfo* src, s32 count) {
    while (count != 0) {
        bcopy(src, dst, sizeof(SpawnInfo));
        count--;
        dst++;
        src++;
    }
}

void func_8092E01C_jp(SpawnInfo* dst, s32 count) {
    bzero(dst, count * sizeof(SpawnInfo));
}

s32 func_8092E040_jp(s32 hour) {
    s32 period = 0;
    if (hour < 21 && hour >= 4) {
        if (hour >= 4 && hour < 9) period = 1;
        else if (hour >= 9 && hour < 16) period = 2;
        else if (hour >= 16 && hour < 21) period = 3;
    }
    return period;
}

void func_8092E0B0_jp(SpawnInfo* dst, u8* count, s32 month, s32 day, s32 hour) {
    s32 period = func_8092E040_jp(hour);
    func_8092DCEC_jp(dst, count, month - 1, day, period);
}

void func_8092E0FC_jp(Set_Manager* manager, SpawnInfo* dst, u8* count, s32 month, s32 hour) {
    s32 period = func_8092E040_jp(hour);
    func_8092DE38_jp(manager, dst, count, month - 1, period);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E148_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E240_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E2F8_jp.s")

s32 func_8092E3B4_jp(u8 area, s32* block) {
    s32 result = TRUE;
    s16 weather = mEnv_NowWeather();
    if (area == 1) {
        if (!mFI_CheckBlockKind(block[0], block[1], 0x100)) result = FALSE;
    } else if (area == 0) {
        if (!mFI_CheckBlockKind(block[0], block[1], 0x8000)) result = FALSE;
    } else if (area == 2) {
        if (weather != 1 || !mFI_CheckBlockKind(block[0], block[1], 0x800)) result = FALSE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E470_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E564_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E5E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092E5F4_jp.s")

/* Native special fish type 0x1F: excluded during the daytime period 9-15. */
s32 func_8092E920_jp(s32 hour) {
    s16 weather = mEnv_NowWeather();
    f32 rate = 0.0f;

    if (hour >= 21 || hour < 4) {
        rate = 10.0f;
    } else if (hour >= 4 && hour < 9) {
        rate = 10.0f;
    } else if (hour >= 9 && hour < 16) {
        return FALSE;
    } else if (hour >= 16 && hour < 21) {
        rate = 10.0f;
    }
    if (fqrand() * rate < 1.0f && (weather == 1 || weather == 2)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8092EA18_jp(Set_Manager* manager, s32 month, s32 day, s32 hour) {
    if (func_8092E920_jp(hour)) return 0x1F;
    if (month == 9 && day > 0 && day < 16 && mFI_CheckBlockKind(manager->playerPos.nextBx, manager->playerPos.nextBz, 0x80) == TRUE) return 0x23;
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092EA9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092EBC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_gyoei/ac_set_ovl_gyoei/func_8092ECAC_jp.s")
