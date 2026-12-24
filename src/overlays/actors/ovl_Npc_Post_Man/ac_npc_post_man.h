#ifndef AC_NPC_POST_MAN_H
#define AC_NPC_POST_MAN_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Npc_Post_Man;

typedef void (*Npc_Post_ManActionFunc)(struct Npc_Post_Man*, struct Game_Play*);

typedef struct Npc_Post_Man {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ s32 animationState;
    /* 0x18C */ u8 unk_18C[0xC];
    /* 0x198 */ FrameControl frameControl;
    /* 0x1B0 */ u8 unk_1B0[0x64C];
    /* 0x7FC */ u8 hideFlag;
    /* 0x7FD */ u8 unk_7FD[0xF];
    /* 0x80C */ u32 demoFlags;
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ f32 maxSpeed;
    /* 0x8B4 */ f32 acceleration;
    /* 0x8B8 */ f32 deceleration;
    /* 0x8BC */ u8 unk_8BC[0x55];
    /* 0x911 */ u8 collisionCheckKind;
    /* 0x912 */ u8 unk_912[0x26];
    /* 0x938 */ Npc_Post_ManActionFunc actionProc;
    /* 0x93C */ u8 action;
    /* 0x93D */ u8 nextAction;
    /* 0x93E */ u8 postOfficeDirection;
    /* 0x93F */ s8 deliveryIndex;
    /* 0x940 */ s8 moveIndex;
    /* 0x941 */ s8 routeIndex;
    /* 0x942 */ u8 cullFlag;
    /* 0x943 */ u8 talkPermit;
    /* 0x944 */ u8 talkType;
    /* 0x945 */ u8 unk_945[3];
    /* 0x948 */ f32 groundY;
} Npc_Post_Man; // size = 0x94C

#endif
