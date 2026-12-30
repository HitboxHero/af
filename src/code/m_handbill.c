#include "global.h"
#include "game.h"
#include "gamealloc.h"
#include "m_malloc.h"
#include "m_handbill.h"
#include "m_common_data.h"
#include "m_lib.h"
#include "libc/stddef.h"

extern u8 B_80140748_jp[120];

typedef struct HandbillzDMA {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 number;
    /* 0x08 */ u8* buffer;
    /* 0x0C */ size_t capacity;
    /* 0x10 */ RomOffset address;
    /* 0x14 */ u32 size;
} HandbillzDMA;

typedef char HandbillzDMASizeCheck[(sizeof(HandbillzDMA) == 0x18) ? 1 : -1];
typedef char HandbillzDMASizeOffsetCheck[(offsetof(HandbillzDMA, size) == 0x14) ? 1 : -1];
void func_80093478_jp(u8*, s32, s32, s32);
void func_80093520_jp(u8*, s32, s32, s32*, s32);
void func_800939B8_jp(u8*, s32, s32*, u8*, s32);
s32 func_800940A8_jp(HandbillzDMA*);

#define mHandbillz_mail_load func_800942A0_jp
#define mHandbillz_super_load func_800941B0_jp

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
s32 mHandbillz_super_load(HandbillzInfo*);
s32 mHandbillz_mail_load(HandbillzInfo*);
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

void mHandbill_Set_free_str(s32 slot, char* str, s32 len) {
    extern char B_80140680_jp[20][10];
    s32 i;
    char* dst;
    if (slot < 0) {
        return;
    }
    if (slot >= 20) {
        return;
    }
    if (str == NULL) {
        return;
    }
    dst = B_80140680_jp[slot];
    if (len > 10) {
        len = 10;
    }
    for (i = 0; i < len; i++) {
        dst[i] = str[i];
    }
    for (; i < 10; i++) {
        dst[i] = ' ';
    }
}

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

/* GameCube mHandbill_Load_PsStringFromRom; native stack DMA buffer and footer processing. */
void func_80093C98_jp(u8* dst, s32 dstLen, s32 mailNo) {
    extern void func_80093738_jp(s32, RomOffset*, u32*);
    extern const char RO_STR_80117060_jp[];
    RomOffset addr;
    u32 size;
    if (mailNo >= 0 && mailNo < 0x220) {
        func_80093738_jp(mailNo, &addr, &size);
        if (size == 0) {
            mem_clear(dst, dstLen, ' ');
        } else if (addr != 0) {
            u8 buffer[40];
            RomOffset aligned = addr & ~7;
            s32 offset = addr - aligned;
            s32 i;
            s32 sizeCopy;
            u32 dmaSize = (offset + size + 7) & ~7;
            u8* p;
            u8* src;
            DmaMgr_RequestSyncDebug(buffer, aligned, dmaSize, RO_STR_80117060_jp, 0x4C6);
            sizeCopy = size;
            p = dst;
            src = buffer + offset;
            for (i = 0; i < sizeCopy; i++) {
                *p++ = *src++;
            }
            for (; i < dstLen; i++) {
                *p++ = ' ';
            }
            func_80093478_jp(dst, dstLen, size, 2);
        }
    }
}

extern void func_80093878_jp(s32, RomOffset*, u32*);
extern const char RO_STR_80117070_jp[];
/* GameCube mHandbill_Load_MailFromRom; native eight-byte DMA alignment. */
#define mHandbill_Load_MailFromRom func_80093DA8_jp
void mHandbill_Load_MailFromRom(u8* dst, s32 mailNo) {
    if (mailNo >= 0 && mailNo < 0x220) {
        RomOffset addr;
        u32 size;

        func_80093878_jp(mailNo, &addr, &size);
        if (size == 0) {
            mem_clear(dst, 96, 0xCD);
        } else if (addr != 0) {
            RomOffset aligned = addr & ~7;
            u32 offset = addr - aligned;
            u32 dmaSize = (offset + size + 7) & ~7;
            DmaMgr_RequestSyncDebug(B_80140748_jp, aligned, dmaSize, RO_STR_80117070_jp, 0x51D);
            {
                s32 i;
                u8* p = dst;
                u8* src = B_80140748_jp + offset;
                s32 len = size < 96 ? size : 96;
                for (i = 0; i < len; i++) {
                    *p++ = *src++;
                }
                for (; i < 96; i++) {
                    *p++ = 0xCD;
                }
                func_80093478_jp(dst, 96, len, 1);
            }
        }
    }
}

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

s32 mHandbillz_super_load(HandbillzInfo* info) {
    HandbillzDMA dma;
    u8 ram[29];

    bzero(ram, sizeof(ram));
    dma.type = 0;
    dma.number = info->superNo;
    dma.buffer = ram;
    dma.capacity = sizeof(ram);

    if (func_800940A8_jp(&dma)) {
        u8 superBuf[23];
        s32 headerBackStart;
        size_t copySize;

        mem_clear(superBuf, sizeof(superBuf), 0x20);
        func_800939B8_jp(superBuf, sizeof(superBuf), &headerBackStart, ram, dma.size);
        func_80093520_jp(superBuf, sizeof(superBuf), dma.size - 1, &headerBackStart, 2);
        mem_clear(info->superBuf, info->superBufSize, 0x20);
        copySize = info->superBufSize < sizeof(superBuf) ? info->superBufSize : sizeof(superBuf);
        bcopy(superBuf, info->superBuf, copySize);

        info->headerBackStart = headerBackStart;
        return TRUE;
    }
    return FALSE;
}

s32 mHandbillz_mail_load(HandbillzInfo* info) {
    HandbillzDMA parts[3];
    HandbillzDMA* part;
    u8* dst = info->mailBuf;
    s32 result = TRUE;
    u32 total = 0;
    s32 i;

    parts[0].type = 1;
    parts[0].number = info->mailANo;
    parts[1].type = 2;
    parts[1].number = info->mailBNo;
    parts[2].type = 3;
    parts[2].number = info->mailCNo;

    for (i = 0, part = parts; i < 3 && result; i++, part++) {
        bzero(B_80140748_jp, sizeof(B_80140748_jp));
        part->buffer = B_80140748_jp;
        part->capacity = sizeof(B_80140748_jp);

        if (func_800940A8_jp(part)) {
            total += part->size;

            if (total <= info->mailBufSize) {
                bcopy(B_80140748_jp, dst, part->size);
                dst += part->size;
            } else {
                result = FALSE;
            }
        } else {
            result = FALSE;
        }
    }

    if (result) {
        if (total < info->mailBufSize) {
            mem_clear(dst, info->mailBufSize - total, 0xCD);
        }

        func_80093478_jp(
            info->mailBuf, info->mailBufSize, total, 1);
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_handbill/func_80094400_jp.s")

s32 mHandbillz_load(HandbillzInfo* info) {
    s32 headerResult = mHandbillz_super_load(info);
    s32 mailResult = mHandbillz_mail_load(info);
    s32 footerResult = func_80094400_jp(info);

    return headerResult && mailResult && footerResult;
}
