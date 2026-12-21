#ifndef AC_SNOWMAN_H
#define AC_SNOWMAN_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "unk.h"

struct Game_Play;
struct Snowman;

typedef s32 (*SnowmanActionFunc)(struct Snowman*, struct Game_Play*);

typedef struct Snowman {
    /* 0x000 */ Actor actor;
    /* 0x174 */ ClObjPipe collider;
    /* 0x190 */ SnowmanActionFunc action;
    /* 0x194 */ u8 unk_194[0x1C4 - 0x194];
    /* 0x1C4 */ f32 baseSpeed;
    /* 0x1C8 */ f32 accel;
    /* 0x1CC */ f32 rollSpeed;
    /* 0x1D0 */ u8 unk_1D0[0x1E4 - 0x1D0];
    /* 0x1E4 */ s32 message;
    /* 0x1E8 */ u8 unk_1E8[0x1F8 - 0x1E8];
    /* 0x1F8 */ s16 stateFlags;
    /* 0x1FA */ s16 timer;
} Snowman; // size = 0x1FC

#endif
