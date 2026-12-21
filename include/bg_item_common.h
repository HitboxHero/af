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

#endif
