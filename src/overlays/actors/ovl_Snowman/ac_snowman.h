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
    /* 0x194 */ Actor* collisionActor;
    /* 0x198 */ xyz_t motionOffset;
    /* 0x1A4 */ xyz_t reversePos;
    /* 0x1B0 */ xyz_t fgPos;
    /* 0x1BC */ f32 drawOffsetY;
    /* 0x1C0 */ u8 unk_1C0[4];
    /* 0x1C4 */ f32 baseSpeed;
    /* 0x1C8 */ f32 accel;
    /* 0x1CC */ f32 rollSpeed;
    /* 0x1D0 */ f32 normalizedScale;
    /* 0x1D4 */ f32 bodyScale;
    /* 0x1D8 */ f32 moveDistance;
    /* 0x1DC */ f32 impactSpeed;
    /* 0x1E0 */ s32 result;
    /* 0x1E4 */ s32 message;
    /* 0x1E8 */ s32 snowmanPart;
    /* 0x1EC */ s_xyz headRot;
    /* 0x1F2 */ s_xyz groundAngle;
    /* 0x1F8 */ s16 stateFlags;
    /* 0x1FA */ s16 timer;
} Snowman; // size = 0x1FC

#endif
