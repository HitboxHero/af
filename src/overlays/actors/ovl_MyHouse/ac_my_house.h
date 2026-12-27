#ifndef AC_MY_HOUSE_H
#define AC_MY_HOUSE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct MyHouse;

typedef void (*MyHouseActionFunc)(struct MyHouse*, struct Game_Play*);

typedef struct MyHouse {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    SkeletonInfoR keyframe;
    s32 saved_frame;
    s_xyz work[15], morph[15];
    ActorFunc action_proc;
    u8 unk_2A4[0xC];
    s32 request_type, player_idx, house_type, structure_pal, structure_type;
    s32 light_override;
    f32 doorX;
    f32 doorZ;
    f32 door_direction;
    u8 unk_2D4[4];
} MyHouse; // size = 0x2D8

#endif
