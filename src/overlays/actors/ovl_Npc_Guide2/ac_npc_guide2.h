#ifndef AC_NPC_GUIDE2_H
#define AC_NPC_GUIDE2_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Npc_Guide2;

typedef void (*Npc_Guide2ActionFunc)(struct Npc_Guide2*, struct Game_Play*);

typedef struct Npc_Guide2 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x188 - 0x174];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0xC];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[8];
    /* 0x1B8 */ f32 morphCounter;
    /* 0x1BC */ u8 unk_1BC[0x58C];
    /* 0x748 */ f32 shadowZ;
    /* 0x74C */ u8 unk_74C[0x9A];
    /* 0x7E6 */ u8 headPriority;
    /* 0x7E7 */ u8 headType;
    /* 0x7E8 */ u8 unk_7E8[4];
    /* 0x7EC */ xyz_t headPos;
    /* 0x7F8 */ f32 unk_7F8;
    /* 0x7FC */ u8 unk_7FC;
    /* 0x7FD */ u8 unk_7FD[0xF];
    /* 0x80C */ u32 demoFlags;
    /* 0x810 */ u8 unk_810[0x50];
    /* 0x860 */ void* rightHandItem;
    /* 0x864 */ u8 unk_864[0x48];
    /* 0x8AC */ s32 ignoreTimer;
    /* 0x8B0 */ f32 maxSpeed;
    /* 0x8B4 */ f32 acceleration;
    /* 0x8B8 */ f32 deceleration;
    /* 0x8BC */ u8 unk_8BC[0x7C];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 nextAction;
    /* 0x940 */ Npc_Guide2ActionFunc actionFunc;
    /* 0x944 */ u8 unk_944[4];
    /* 0x948 */ s32 unk_948;
    /* 0x94C */ u8 unk_94C[3];
    /* 0x94F */ u8 unk_94F;
    /* 0x950 */ u8 unk_950[0xA];
    /* 0x95A */ s16 cameraTiltGoal;
    /* 0x95C */ s16 cameraTiltStep;
    /* 0x95E */ u8 unk_95E[2];
    /* 0x960 */ s32 answerFlags;
    /* 0x964 */ Actor* trainDoor;
    /* 0x968 */ s32 unk_968;
    /* 0x96C */ UNK_TYPE1 unk_96C[0x970 - 0x96C];
    /* 0x970 */ s32 cameraEyesFlag;
} Npc_Guide2; // size = 0x974

#endif
