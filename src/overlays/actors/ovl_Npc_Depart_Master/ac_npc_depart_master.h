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
    /* 0x174 */ u8 unk_174[0x44];
    /* 0x1B8 */ f32 mainMorphCounter;
    /* 0x1BC */ u8 unk_1BC[0x640];
    /* 0x7FC */ u8 hideFlag;
    /* 0x7FD */ u8 unk_7FD[0xB3];
    /* 0x8B0 */ xyz_t movementTuning;
    /* 0x8BC */ UNK_TYPE1 unk_8BC[0x74];
    /* 0x930 */ s32 melody;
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
    /* 0x954 */ u32 counter;
    /* 0x958 */ u16 offeredItem;
    /* 0x95A */ u8 destinationTileX;
    /* 0x95B */ u8 destinationTileZ;
    /* 0x95C */ u8 isSelling;
    /* 0x95D */ u8 unk_95D;
    /* 0x95E */ u16 orderItem;
    /* 0x960 */ u16 playerCloth;
    /* 0x962 */ u16 changeCloth;
    /* 0x964 */ s32 countdown;
    /* 0x968 */ s32 msgNo;
} Npc_Depart_Master; // size = 0x96C

#endif
