#include "global.h"

#include "6B3DC0.h"
#include "m_msg_main.h"
#include "m_quest.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_common_data.h"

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
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092D16C_jp.s")
extern s32 D_8092DA20_jp[];

s32 func_8092D278_jp(s32 lastMeetTimeType, s32 looks, s32 (*getTimeKind)(s32)) {
    return func_8092CD5C_jp(getTimeKind, D_8092DA20_jp[lastMeetTimeType], looks, common_data.time.rtcTime.hour);
}
void func_8092D2C4_jp(void) {
    mDemo_Set_OrderValue(4, 0, 0xFF);
    mDemo_Set_OrderValue(4, 2, 5);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092D2FC_jp.s")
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
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092D4D0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092D808_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00824500/ovl__00824500/func_8092D8F8_jp.s")
