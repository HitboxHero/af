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
    /* 0x8BC */ UNK_TYPE1 unk_8BC[0x74];
    /* 0x930 */ s32 unk_930;
    /* 0x934 */ UNK_TYPE1 unk_934[4];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 nextAction;
    /* 0x940 */ Npc_Depart_MasterActionFunc actionFunc;
    /* 0x944 */ UNK_TYPE1 unk_944[2];
    /* 0x946 */ u8 zone;
    /* 0x947 */ u8 nextZone;
    /* 0x948 */ u8 playerZone;
    /* 0x949 */ u8 unk_949;
    /* 0x94A */ s16 playerAngle;
    /* 0x94C */ UNK_TYPE1 unk_94C[4];
    /* 0x950 */ s32 itemPrice;
    /* 0x954 */ UNK_TYPE1 unk_954[4];
    /* 0x958 */ u16 offeredItem;
    /* 0x95A */ u8 destinationTileX;
    /* 0x95B */ u8 destinationTileZ;
    /* 0x95C */ UNK_TYPE1 unk_95C[2];
    /* 0x95E */ u16 unk_95E;
    /* 0x960 */ UNK_TYPE1 unk_960[4];
    /* 0x964 */ s32 countdown;
    /* 0x968 */ s32 choice;
} Npc_Depart_Master; // size = 0x96C

#endif
