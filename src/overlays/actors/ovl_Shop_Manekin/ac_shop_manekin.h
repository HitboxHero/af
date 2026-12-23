#ifndef AC_SHOP_MANEKIN_H
#define AC_SHOP_MANEKIN_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_clip.h"
#include "unk.h"

struct Game_Play;
struct Shop_Manekin;

typedef void (*Shop_ManekinActionFunc)(struct Shop_Manekin*, struct Game_Play*);

typedef struct ManekinEntry {
    /* 0x00 */ xyz_t pos;
    /* 0x0C */ s32 unitX, unitZ;
    /* 0x14 */ u16 item;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ u8* tex;
    /* 0x1C */ u8* pal;
    /* 0x20 */ u8 collision[0x28];
    /* 0x48 */ s32 moveBg;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 naked;
} ManekinEntry; // size = 0x54

typedef struct Shop_Manekin {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 count;
    /* 0x178 */ ManekinEntry* entries;
    /* 0x17C */ s32 blockX, blockZ;
    /* 0x184 */ Clip_unk_060 clip;
    /* 0x194 */ u8* nakedTex;
    /* 0x198 */ u8* nakedPal;
    /* 0x19C */ void* bank;
} Shop_Manekin; // size = 0x1A0

#endif
