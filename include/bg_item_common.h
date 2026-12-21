#ifndef BG_ITEM_COMMON_H
#define BG_ITEM_COMMON_H

#include "m_actor.h"

typedef struct BgItemTimedEffect {
    /* 0x00 */ xyz_t position;
    /* 0x0C */ u16 item;
    /* 0x0E */ u8 ticks;
    /* 0x0F */ u8 active;
    /* 0x10 */ u8 frames;
    /* 0x11 */ u8 unk_11[3];
} BgItemTimedEffect; // size = 0x14

typedef struct BgItemRestoreEntry {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ xyz_t position;
    /* 0x3C */ u8 unk_3C[6];
    /* 0x42 */ u16 item;
    /* 0x44 */ u8 unk_44[8];
    /* 0x4C */ s16 active;
    /* 0x4E */ u8 unk_4E[0xA];
} BgItemRestoreEntry; // size = 0x58

typedef struct BgItemActionEntry BgItemActionEntry;
typedef void (*BgItemEntryProc)(BgItemActionEntry* entry);

struct BgItemActionEntry {
    /* 0x00 */ BgItemEntryProc update;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ BgItemEntryProc action;
    /* 0x0C */ u8 unk_0C[2];
    /* 0x0E */ u16 item;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ xyz_t position;
    /* 0x20 */ xyz_t groundPosition;
    /* 0x2C */ xyz_t scale;
    /* 0x38 */ xyz_t displacement;
    /* 0x44 */ u8 unk_44[0x18];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ u16 flags;
    /* 0x6A */ u8 unk_6A[2];
    /* 0x6C */ s16 fadeStep;
    /* 0x6E */ u8 opacity;
    /* 0x6F */ u8 unk_6F[3];
    /* 0x72 */ u16 fadeProgress;
    /* 0x74 */ u8 unk_74[8];
    /* 0x7C */ s16 startDelay;
    /* 0x7E */ u8 unk_7E[6];
    /* 0x84 */ u16 fadeDelay;
    /* 0x86 */ u8 unk_86[2];
    /* 0x88 */ Actor* linkedActor;
    /* 0x8C */ s16 transitionDelay;
    /* 0x8E */ u8 unk_8E[2];
}; // size = 0x90

typedef struct BgItemSetEntry {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[2];
    /* 0x0E */ u16 item;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ xyz_t position;
} BgItemSetEntry;

typedef struct BgItemGroundEffect {
    /* 0x00 */ xyz_t position;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s16 type;
    /* 0x12 */ u16 item;
    /* 0x14 */ s16 phase;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[2];
    /* 0x1A */ u16 key;
} BgItemGroundEffect; // size = 0x1C

#endif
