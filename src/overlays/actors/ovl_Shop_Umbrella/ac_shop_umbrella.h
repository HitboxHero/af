#ifndef AC_SHOP_UMBRELLA_H
#define AC_SHOP_UMBRELLA_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_clip.h"
#include "unk.h"

struct Game_Play;
struct Shop_Umbrella;

typedef void (*Shop_UmbrellaActionFunc)(struct Shop_Umbrella*, struct Game_Play*);

typedef struct UmbrellaEntry {
    /* 0x00 */ xyz_t pos;
    /* 0x0C */ s32 unitX, unitZ;
    /* 0x14 */ u16 item;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ s32 umbrellaIdx;
    /* 0x1C */ void* data;
    /* 0x20 */ u8 collision[0x28];
    /* 0x48 */ s32 moveBg;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s16 state;
    /* 0x52 */ u8 unk52[2];
    /* 0x54 */ f32 scale;
} UmbrellaEntry; // size = 0x58

typedef struct Shop_Umbrella {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 count;
    /* 0x178 */ UmbrellaEntry* entries;
    /* 0x17C */ s32 blockX, blockZ;
    /* 0x184 */ Clip_unk_0B4 clip;
} Shop_Umbrella; // size = 0x190

#endif
