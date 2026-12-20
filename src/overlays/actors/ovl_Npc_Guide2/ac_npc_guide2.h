#ifndef AC_NPC_GUIDE2_H
#define AC_NPC_GUIDE2_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Guide2;

typedef void (*Npc_Guide2ActionFunc)(struct Npc_Guide2*, struct Game_Play*);

typedef struct Npc_Guide2 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x1B8 - 0x174];
    /* 0x1B8 */ f32 morphCounter;
    /* 0x1BC */ UNK_TYPE1 unk_1BC[0x860 - 0x1BC];
    /* 0x860 */ void* rightHandItem;
    /* 0x864 */ UNK_TYPE1 unk_864[0x938 - 0x864];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 nextAction;
    /* 0x940 */ Npc_Guide2ActionFunc actionFunc;
    /* 0x944 */ UNK_TYPE1 unk_944[0x970 - 0x944];
    /* 0x970 */ s32 cameraEyesFlag;
} Npc_Guide2; // size = 0x974

#endif
