#include "global.h"

#define get_end_time func_8007E140_jp
#define search_empty_event_today func_8007E22C_jp

/* Same native 16-byte event record layout as the runtime tail in 6A3340.c. */
typedef struct EventToday {
    s32 type;
    u32 active_hours;
    u16 begin_date;
    u16 end_date;
    s16 status;
    u16 unk_0E;
} EventToday;
typedef char EventTodaySizeCheck[(sizeof(EventToday) == 0x10) ? 1 : -1];
extern EventToday B_80139F98_jp[16];


s32 get_end_time(u32 active_hours) {
    s32 i;
    if ((active_hours & 0xFFFFFF) == 0) {
        return -1;
    }
    for (i = 23; i >= 0; i--) {
        if ((active_hours & (1 << 23)) != 0) {
            break;
        }
        active_hours <<= 1;
    }
    return i;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E184_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E1D8_jp.s")

s32 search_empty_event_today(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (B_80139F98_jp[i].type == -1) {
            break;
        }
    }
    return i;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E264_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E3E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E518_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/func_8007E60C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/RO_80116A90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/RO_STR_80116AAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/RO_STR_80116AB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/RO_STR_80116AB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A1DE0/RO_STR_80116AC8_jp.s")
