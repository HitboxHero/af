#ifndef AC_NPC_DEPART_MASTER_H
#define AC_NPC_DEPART_MASTER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Depart_Master;

typedef void (*Npc_Depart_MasterActionFunc)(struct Npc_Depart_Master*, struct Game_Play*);

typedef struct Npc_Depart_Master {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x73C];
    /* 0x8B0 */ xyz_t movementTuning;
    /* 0x8BC */ UNK_TYPE1 unk_8BC[0x94];
    /* 0x950 */ s32 itemPrice;
    /* 0x954 */ UNK_TYPE1 unk_954[4];
    /* 0x958 */ u16 offeredItem;
    /* 0x95A */ UNK_TYPE1 unk_95A[0xA];
    /* 0x964 */ s32 countdown;
    /* 0x968 */ s32 choice;
} Npc_Depart_Master; // size = 0x96C

#endif
