#ifndef AC_HOUSE_H
#define AC_HOUSE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"
#include "m_npc.h"

struct Game_Play;
struct House;

typedef void (*HouseActionFunc)(struct House*, struct Game_Play*);

typedef struct House {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    SkeletonInfoR keyframe;
    s32 saved_frame;
    s_xyz work[15], morph[15];
    ActorFunc action_proc;
    u8 unk_2A4[4];
    s32 structure_type, structure_pal;
    s32 request_type, light, looks;
    Animal_c* animal;
    s32 animal_idx, schedule;
    f32 absent_reason;
    u8 unk_2CC[0xC];
} House; // size = 0x2D8

#endif
