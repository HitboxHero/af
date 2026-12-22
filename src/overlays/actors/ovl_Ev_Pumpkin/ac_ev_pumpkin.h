#ifndef AC_EV_PUMPKIN_H
#define AC_EV_PUMPKIN_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Pumpkin;

typedef void (*Ev_PumpkinActionFunc)(struct Ev_Pumpkin*, struct Game_Play*);

typedef struct Ev_Pumpkin {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x738];
    /* 0x8AC */ s32 ignore_timer;
    /* 0x8B0 */ u8 unk_8B0[0x8C];
    /* 0x93C */ Ev_PumpkinActionFunc talk_proc;
    /* 0x940 */ s32 talked;
    /* 0x944 */ u16 present;
    /* 0x946 */ u16 item;
} Ev_Pumpkin; // size = 0x948

#endif
