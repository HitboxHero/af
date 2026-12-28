#ifndef AC_HOUSE_CLOCK_H
#define AC_HOUSE_CLOCK_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"
#include "libc/stddef.h"

struct Game_Play;
struct House_Clock;

typedef void (*House_ClockActionFunc)(struct House_Clock*, struct Game_Play*);

typedef struct HouseClockData {
    /* 0x00 */ s16 clockIndex;
    /* 0x04 */ xyz_t position;
    /* 0x10 */ void* bank;
    /* 0x14 */ SkeletonInfoR keyframe;
    /* 0x84 */ s_xyz joints[5];
    /* 0xA2 */ s_xyz morph[5];
    /* 0xC0 */ Mtx matrices[2][7];
} HouseClockData;

typedef struct House_Clock {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ HouseClockData clock;
} House_Clock; // size = 0x5B8

typedef char HouseClockSizeCheck[(sizeof(House_Clock) == 0x5B8) ? 1 : -1];
typedef char HouseClockDataOffsetCheck[(offsetof(House_Clock, clock) == 0x178) ? 1 : -1];
typedef char HouseClockKeyframeOffsetCheck[(offsetof(HouseClockData, keyframe) == 0x14) ? 1 : -1];
typedef char HouseClockMatrixOffsetCheck[(offsetof(HouseClockData, matrices) == 0xC0) ? 1 : -1];
typedef char HouseClockMorphOffsetCheck[(offsetof(HouseClockData, morph) == 0xA2) ? 1 : -1];

#endif
