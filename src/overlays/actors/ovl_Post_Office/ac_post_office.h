#ifndef AC_POST_OFFICE_H
#define AC_POST_OFFICE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct Post_Office;

typedef void (*Post_OfficeActionFunc)(struct Post_Office*, struct Game_Play*);

typedef struct Post_Office {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    SkeletonInfoR keyframe;
    s32 saved_frame;
    s_xyz work[15], morph[15];
    ActorFunc action_proc;
    u8 unk_2A4[0xC];
    s32 request_type, light;
    u8 unk_2B8[0x20];
} Post_Office; // size = 0x2D8

#endif
