#include "global.h"

extern const u8 RO_80117BA0_jp[];

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6F1DC0/func_800CE120_jp.s")

u8* func_800CE1CC_jp(const u8* src, u8* dst, u32 len) {
    u32 i;
    s32 c;

    // Unsupported nonzero Controller Pak codes leave the output unchanged.
    for (i = 0; i < len; i++) {
        c = src[i];
        if (c == 0) {
            dst[i] = 0;
        } else if ((u32)(c - 0xF) < 0x34) {
            dst[i] = RO_80117BA0_jp[c - 0xF];
        }
    }
    return dst;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6F1DC0/func_800CE328_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6F1DC0/RO_80117BA0_jp.s")
