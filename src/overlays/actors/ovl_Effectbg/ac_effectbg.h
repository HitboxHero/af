#ifndef AC_EFFECTBG_H
#define AC_EFFECTBG_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Effectbg;

typedef void (*EffectbgActionFunc)(struct Effectbg*, struct Game_Play*);

typedef struct EffectbgEntry {
    /* 0x000 */ SkeletonInfoR keyframe;
    /* 0x070 */ Mtx mtx[2][6];
    /* 0x370 */ xyz_t basePos;
    /* 0x37C */ xyz_t position;
    /* 0x388 */ u8 unk_388[0x30];
    /* 0x3B8 */ s16 timer;
    /* 0x3BA */ s16 timerMax;
    /* 0x3BC */ s16 type;
    /* 0x3BE */ u8 unk_3BE[6];
    /* 0x3C4 */ u8 flags;
    /* 0x3C5 */ u8 unk_3C5[0xB];
} EffectbgEntry; // size = 0x3D0
typedef struct Effectbg {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ EffectbgEntry entries[3];
    /* 0xCE8 */ u8* segment;
    /* 0xCEC */ void* palette;
} Effectbg; // size = 0xCF0

#endif
