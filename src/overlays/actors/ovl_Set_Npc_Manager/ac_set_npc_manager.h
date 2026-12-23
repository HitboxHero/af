#ifndef AC_SET_NPC_MANAGER_H
#define AC_SET_NPC_MANAGER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "m_npc_walk.h"
#include "m_npc_schedule.h"

struct Game_Play;
struct NpcList;

typedef struct NpcPlacementPosition {
    xyz_t pos;
    s32 nextBlockX;
    s32 nextBlockZ;
    s32 blockX;
    s32 blockZ;
    s32 previousBlockX;
    s32 previousBlockZ;
} NpcPlacementPosition;

typedef struct NpcPlacementEntry {
    u16 name;
    u16 actorName;
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;
    s32 index;
} NpcPlacementEntry;

typedef struct NpcPlacementEvent {
    u8* animalIndices;
    s32 type;
    s32 mapIndex;
    s32 count;
    xyz_t positions[NPCW_MAX];
} NpcPlacementEvent;
struct Set_Npc_Manager;

typedef void (*Set_Npc_ManagerActionFunc)(struct Set_Npc_Manager*, struct Game_Play*);

typedef struct Set_Npc_Manager {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s32 setMode;
    /* 0x178 */ NpcPlacementPosition playerPosition;
    /* 0x19C */ f32 scope[2][2];
    /* 0x1AC */ f32 guestScope[2][2];
    /* 0x1BC */ s32 placementEnabled;
    /* 0x1C0 */ Animal_c* animals;
    /* 0x1C4 */ NpcList* npcList;
    /* 0x1C8 */ NpsSchedule* schedule;
    /* 0x1CC */ NpcWalking* walking;
    /* 0x1D0 */ NpcWalkInfo* walkInfo[ANIMAL_NUM_MAX];
    /* 0x20C */ u8 inBlockCounts[0x38];
    /* 0x244 */ u8 toBlock[ANIMAL_NUM_MAX][2];
    /* 0x262 */ u8 unk_262[2];
    /* 0x264 */ s32* arriveStayCounts[ANIMAL_NUM_MAX];
    /* 0x2A0 */ u16 existsMask;
    /* 0x2A2 */ u16 appearMask;
    /* 0x2A4 */ u16 jointEventMask;
    /* 0x2A6 */ u8 unk_2A6[2];
    /* 0x2A8 */ NpcPlacementEntry queue[NPCW_MAX];
    /* 0x320 */ NpcPlacementEvent event;
    /* 0x36C */ u32 timers[ANIMAL_NUM_MAX];
} Set_Npc_Manager; // size = 0x3A8

#endif
