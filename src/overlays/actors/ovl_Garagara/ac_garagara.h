#ifndef AC_GARAGARA_H
#define AC_GARAGARA_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct Garagara;

typedef void (*GaragaraActionFunc)(struct Garagara*, struct Game_Play*);

typedef struct GaragaraClip {
    Actor* actor;
    s32 (*start)(s32);
    s32 (*delete_ball)(void);
} GaragaraClip;
typedef struct GaragaraBall {
    xyz_t pos, old_pos;
    s32 type;
    s16 status;
    f32 vel_y, acc_y, max_vel_y, vel_xz;
    s16 angle, remove_timer;
    xyz_t src_pos;
    s16 old_on_ground, on_ground, hit_wall, hit_wall_angle;
} GaragaraBall;
typedef struct Garagara {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 mode;
    s16 status;
    s32 ball_type, anime_frame;
    SkeletonInfoR keyframe;
    s_xyz work[3], morph[3];
    Mtx mtx[2][3];
    GaragaraClip clip;
    void* bank;
    s32 request_flag;
    s16 request_status;
    GaragaraBall ball;
} Garagara; // size = 0x3F8

#endif
