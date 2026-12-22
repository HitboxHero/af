#ifndef AC_HOUSE_CLOCK_H
#define AC_HOUSE_CLOCK_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct House_Clock;

typedef void (*House_ClockActionFunc)(struct House_Clock*, struct Game_Play*);

typedef struct House_Clock {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ s16 clockIndex;
    /* 0x17C */ xyz_t position;
    /* 0x188 */ void* bank;
    /* 0x18C */ u8 unk_18C[0x42C];
} House_Clock; // size = 0x5B8

#endif
