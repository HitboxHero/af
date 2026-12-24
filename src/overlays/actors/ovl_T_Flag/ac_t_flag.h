#ifndef AC_T_FLAG_H
#define AC_T_FLAG_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"

struct Game_Play;
struct T_Flag;

typedef void (*T_FlagActionFunc)(struct T_Flag*, struct Game_Play*);

typedef struct T_Flag {
    /* 0x000 */ ToolActor tool;
    /* 0x1C0 */ UNK_TYPE1 unk_1C0[8];
    /* 0x1C8 */ s16 swayAngle;
    /* 0x1CA */ s16 swayVelocity;
    /* 0x1CC */ s32 positionInitialized;
    /* 0x1D0 */ xyz_t previousPosition;
} T_Flag; // size = 0x1DC

#endif
