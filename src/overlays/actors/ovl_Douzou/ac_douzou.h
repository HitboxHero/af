#ifndef AC_DOUZOU_H
#define AC_DOUZOU_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Douzou;

typedef void (*DouzouActionFunc)(struct Douzou*, struct Game_Play*);

typedef struct Douzou {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    /* 0x178 */ SkeletonInfoR keyframe;
    /* 0x1E8 */ s32 saved_frame;
    /* 0x1EC */ s_xyz joints[15], morph[15];
    /* 0x2A0 */ ActorFunc action_proc;
    /* 0x2A4 */ u8 unk2A4[0x10];
    /* 0x2B4 */ s32 action;
    /* 0x2B8 */ u8 unk2B8[8];
    /* 0x2C0 */ s32 statueIdx;
    /* 0x2C4 */ u8 unk2C4[0x14];
} Douzou; // size = 0x2D8

#endif
