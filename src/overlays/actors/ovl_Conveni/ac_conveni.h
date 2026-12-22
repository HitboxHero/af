#ifndef AC_CONVENI_H
#define AC_CONVENI_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct Conveni;

typedef void (*ConveniActionFunc)(struct Conveni*, struct Game_Play*);

typedef struct Conveni {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    /* 0x178 */ SkeletonInfoR keyframe;
    /* 0x1E8 */ s32 saved_frame;
    /* 0x1EC */ s_xyz work[15], morph[15];
    /* 0x2A0 */ ActorFunc action_proc;
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 action, light;
    /* 0x2BC */ u8 unk_2BC[0x1C];
} Conveni; // size = 0x2D8

#endif
