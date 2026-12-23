#ifndef AC_HANIWA_H
#define AC_HANIWA_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Haniwa;

typedef void (*HaniwaActionFunc)(struct Haniwa*, struct Game_Play*);

typedef struct Haniwa {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[4];
    /* 0x178 */ s32 keyframeResult;
    /* 0x17C */ SkeletonInfoR keyframe;
    /* 0x1EC */ s32 anime_no;
    /* 0x1F0 */ ClObjPipe collider;
    /* 0x20C */ s32 action;
    /* 0x210 */ UNK_TYPE1 unk_210[0x64];
    /* 0x274 */ HaniwaActionFunc actionProc;
    /* 0x278 */ f32 targetAnimationSpeed;
    /* 0x27C */ s32 action_state;
    /* 0x280 */ u16 timer;
    /* 0x282 */ u8 submenu_type;
    /* 0x283 */ u8 house_idx;
    /* 0x284 */ u8 playing_save_bgm;
    /* 0x285 */ u8 unk_285[3];
} Haniwa; // size = 0x288

#endif
