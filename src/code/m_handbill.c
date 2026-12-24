#include "global.h"
#include "game.h"
#include "gamealloc.h"
#include "m_malloc.h"
#include "m_handbill.h"
#include "m_common_data.h"
/* Shared GameCube function names, native linker symbols retained. */
#define mHandbill_CopyString func_80092E14_jp
#define mHandbill_Put_String_FREE0 func_800930B0_jp
#define mHandbill_Put_String_FREE1 func_800930D8_jp
#define mHandbill_Put_String_FREE2 func_80093104_jp
#define mHandbill_Put_String_FREE3 func_80093130_jp
#define mHandbill_Put_String_FREE4 func_8009315C_jp
#define mHandbill_Put_String_FREE5 func_80093188_jp
#define mHandbill_Put_String_FREE6 func_800931B4_jp
#define mHandbill_Put_String_FREE7 func_800931E0_jp
#define mHandbill_Put_String_FREE8 func_8009320C_jp
#define mHandbill_Put_String_FREE9 func_80093238_jp
#define mHandbill_Put_String_FREE10 func_80093264_jp
#define mHandbill_Put_String_FREE11 func_80093290_jp
#define mHandbill_Put_String_FREE12 func_800932BC_jp
#define mHandbill_Put_String_FREE13 func_800932E8_jp
#define mHandbill_Put_String_FREE14 func_80093314_jp
#define mHandbill_Put_String_FREE15 func_80093340_jp
#define mHandbill_Put_String_FREE16 func_8009336C_jp
#define mHandbill_Put_String_FREE17 func_80093398_jp
#define mHandbill_Put_String_FREE18 func_800933C4_jp
#define mHandbill_Put_String_FREE19 func_800933F0_jp
#define mHandbill_Put_String func_8009341C_jp

/* Native token dispatcher (97 entries); original table is retained. */
typedef s32 (*HandbillTokenProc)(u8*, s32, s32, s32, s32);
extern HandbillTokenProc D_80107020_jp[97];

s32 func_80092FC4_jp(u8*, s32, s32, s32, s32, s32);
void func_80093B28_jp(u8*, s32, s32*, s32);
void func_80093C98_jp(u8*, s32, s32);
void func_80093DA8_jp(u8*, s32);
s32 func_800941B0_jp(HandbillzInfo*);
s32 func_800942A0_jp(HandbillzInfo*);
s32 func_80094400_jp(HandbillzInfo*);

void Balloon_init(struct Game_Play* play UNUSED) {
    common_data.balloonState = 0;
    common_data.balloonLastSpawnMinute = 0;
    common_data.balloonSpawnPercent = 5.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/Balloon_move.s")

void Balloon_kill(void) {
    common_data.balloonState = 0;
}

void Balloon_look_up(void) {
    common_data.balloonState = 3;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80092BA0_jp.s")

void func_80092BE8_jp(Game* game, void* ptr) {
    if (ptr != NULL) {
        if (game != NULL) {
            gamealloc_free(&game->alloc, ptr);
        } else {
            zelda_free(ptr);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/mHsRm_GetHuusuiRoom.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/mHandbill_Set_free_str.s")

void mHandbill_CopyString(u8* dst, u8* src, s32 len) {
    s32 i;
    for (i = 0; i < len; i++, dst++, src++) {
        *dst = *src;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80092E80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80092FC4_jp.s")

s32 mHandbill_Put_String_FREE0(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 0, fillType);
}

s32 mHandbill_Put_String_FREE1(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 1, fillType);
}

s32 mHandbill_Put_String_FREE2(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 2, fillType);
}

s32 mHandbill_Put_String_FREE3(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 3, fillType);
}

s32 mHandbill_Put_String_FREE4(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 4, fillType);
}

s32 mHandbill_Put_String_FREE5(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 5, fillType);
}

s32 mHandbill_Put_String_FREE6(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 6, fillType);
}

s32 mHandbill_Put_String_FREE7(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 7, fillType);
}

s32 mHandbill_Put_String_FREE8(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 8, fillType);
}

s32 mHandbill_Put_String_FREE9(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 9, fillType);
}

s32 mHandbill_Put_String_FREE10(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 10, fillType);
}

s32 mHandbill_Put_String_FREE11(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 11, fillType);
}

s32 mHandbill_Put_String_FREE12(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 12, fillType);
}

s32 mHandbill_Put_String_FREE13(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 13, fillType);
}

s32 mHandbill_Put_String_FREE14(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 14, fillType);
}

s32 mHandbill_Put_String_FREE15(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 15, fillType);
}

s32 mHandbill_Put_String_FREE16(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 16, fillType);
}

s32 mHandbill_Put_String_FREE17(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 17, fillType);
}

s32 mHandbill_Put_String_FREE18(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 18, fillType);
}

s32 mHandbill_Put_String_FREE19(u8* buf, s32 bufSize, s32 start, s32 length, s32 fillType) {
    return func_80092FC4_jp(buf, bufSize, start, length, 19, fillType);
}

s32 mHandbill_Put_String(u8* buf, s32 bufSize, s32 start, s32 len, s32 fillType) {
    s32 code = buf[start + 1];

    if (code >= 0 && code < 97) {
        HandbillTokenProc proc = D_80107020_jp[code];
        if (proc != NULL) {
            return proc(buf, bufSize, start, len, fillType);
        }
    }
    return len;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093478_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_800935F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093738_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093878_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_800939B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093B28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093C98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093DA8_jp.s")

void mHandbill_Load_HandbillFromRom(u8* header, s32* headerBackStart, u8* footer, u8* body, s32 mailNo) {
    func_80093B28_jp(header, 10, headerBackStart, mailNo);
    func_80093C98_jp(footer, 16, mailNo);
    func_80093DA8_jp(body, mailNo);
}

void mHandbill_Load_HandbillFromRom2(u8* header, s32 headerSize, s32* headerBackStart, u8* footer, s32 footerSize, u8* body, s32 mailNo) {
    func_80093B28_jp(header, headerSize, headerBackStart, mailNo);
    func_80093C98_jp(footer, footerSize, mailNo);
    func_80093DA8_jp(body, mailNo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80093F94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_800940A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_800941B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_800942A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80094400_jp.s")

s32 mHandbillz_load(HandbillzInfo* info) {
    s32 headerResult = func_800941B0_jp(info);
    s32 mailResult = func_800942A0_jp(info);
    s32 footerResult = func_80094400_jp(info);

    return headerResult && mailResult && footerResult;
}
