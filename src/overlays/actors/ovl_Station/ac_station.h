#ifndef AC_STATION_H
#define AC_STATION_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct Station;

typedef void (*StationActionFunc)(struct Station*, struct Game_Play*);

typedef struct Station {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    /* 0x178 */ SkeletonInfoR keyframe;
    /* 0x1E8 */ s32 unk_1E8;
    /* 0x1EC */ s_xyz work[15];
    /* 0x246 */ s_xyz morph[15];
    /* 0x2A0 */ ActorFunc action_proc;
    /* 0x2A4 */ u8 unk_2A4[4];
    /* 0x2A8 */ s32 structure_type;
    /* 0x2AC */ s32 structure_pal;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 action;
    /* 0x2B8 */ s32 station_type;
    /* 0x2BC */ u8 unk_2BC[0x1C];
} Station; // size = 0x2D8

#endif
