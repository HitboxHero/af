#include "720B20.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/720B20/Na_Inst.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/720B20/func_800FCEEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/720B20/Na_InstCountGet.s")

s8 func_800EF3C0_jp(s32 player, s32 subTrack, s32 port);

s16 func_800FD13C_jp(s16 instrument);

s32 func_800FD0D4_jp(s16 instrument) {
    s8 count;
    s16 subTrack = func_800FD13C_jp(instrument);

    if (instrument != (u8)func_800EF3C0_jp(0, subTrack, 2)) {
        return -1;
    }
    count = func_800EF3C0_jp(0, subTrack, 4);
    return (s8)(count - 1);
}

s16 func_800FD13C_jp(s16 instrument) {
    if (instrument == 0) {
        return 6;
    } else if (instrument == 255) {
        return 7;
    } else {
        return 15;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/720B20/Na_FurnitureInst.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/720B20/func_800FD280_jp.s")
