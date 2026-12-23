#ifndef AC_BR_SHOP_H
#define AC_BR_SHOP_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct BrShop;

typedef void (*BrShopActionFunc)(struct BrShop*, struct Game_Play*);


typedef struct BrShop {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 keyframe_state;
    /* 0x178 */ SkeletonInfoR keyframe;
    /* 0x1E8 */ s32 unk_1E8;
    /* 0x1EC */ s_xyz work[15], morph[15];
    /* 0x2A0 */ ActorFunc action_proc;
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 action, eventFlag;
    /* 0x2BC */ u8 unk_2BC[0x1C];
} BrShop; // size = 0x2D8

#endif
