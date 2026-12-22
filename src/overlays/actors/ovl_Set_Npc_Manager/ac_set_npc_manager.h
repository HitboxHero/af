#ifndef AC_SET_NPC_MANAGER_H
#define AC_SET_NPC_MANAGER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct NpcList;

typedef struct NpcPlacementEvent {
    u8* animalIndices;
    s32 type;
    s32 mapIndex;
    s32 count;
} NpcPlacementEvent;
struct Set_Npc_Manager;

typedef void (*Set_Npc_ManagerActionFunc)(struct Set_Npc_Manager*, struct Game_Play*);

typedef struct Set_Npc_Manager {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x50];
    /* 0x1C4 */ struct NpcList* npcList;
    /* 0x1C8 */ u8 unk_1C8[0x158];
    /* 0x320 */ NpcPlacementEvent event;
    /* 0x330 */ u8 unk_330[0x78];
} Set_Npc_Manager; // size = 0x3A8

#endif
